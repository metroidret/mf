#include "cutscenes/federation_dispatch.h"

#include "globals.h"
#include "audio.h"

#include "cutscenes/cutscene_util.h"

#include "data/cutscenes/federation_dispatch_data.h"

/**
 * @brief 9a9a8 | 84 | Main handler for the federation dispatch cutscene
 *
 */
boolu32 CutsceneFederationDispatch(void)
{
    boolu32 finished;

    finished = FALSE;

    switch (MISC_CUTSCENE_DATA.stage)
    {
        case 0:
            MISC_CUTSCENE_DATA.stage = 1;
            CutsceneFederationDispatchInit();
            break;

        case 1:
            if (gWrittenToBldy != 0)
                gWrittenToBldy--;
            else
                MISC_CUTSCENE_DATA.stage = 2;
            break;

        case 2:
            if (CutsceneFederationDispatchProcess())
            {
                MISC_CUTSCENE_DATA.stage = 3;
                WRITE_16(REG_DISPCNT, DCNT_BG1 | DCNT_BG2 | DCNT_OBJ);
                WRITE_16(REG_BLDCNT, BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT);
            }
            break;

        case 3:
            CutsceneFadeOut();
            if (gWrittenToBldy == BLDY_MAX_VALUE)
                finished = TRUE;
            break;
    }

    return finished;
}

/**
 * @brief 9aa2c | 138 | Setup for the federation dispatch cutscene
 *
 */
void CutsceneFederationDispatchInit(void)
{
    WRITE_16(REG_IME, FALSE);
    WRITE_16(REG_DISPSTAT, READ_16(REG_DISPSTAT) & ~DSTAT_IF_HBLANK);
    WRITE_16(REG_IE, READ_16(REG_IE) & ~IF_HBLANK);
    WRITE_16(REG_IME, TRUE);

    CallbackSetVBlank(CutsceneFederationDispatchInitVBlank);

    WRITE_16(REG_DISPCNT, 0);

    LZ77UncompVram(sFederationDispatchObjGfx, VRAM_OBJ + 0x4000);

    DMA3_COPY_32(sFederationDispatchObjPal, PALRAM_OBJ + 8 * PAL_ROW_SIZE, 2 * PAL_ROW_SIZE / sizeof(u32));

    LZ77UncompVram(sFederationDispatchBgGfx, VRAM_BASE + 0x800);
    LZ77UncompVram(sFederationDispatchTilemap_Foreground, VRAM_BASE + 0xC000);
    LZ77UncompVram(sFederationDispatchTilemap_Background, VRAM_BASE + 0xC800);

    DMA3_COPY_32(sFederationDispatchBgPal, PALRAM_BASE, 5 * PAL_ROW_SIZE / sizeof(u32));
    DMA3_COPY_32(sFederationDispatchAnimatedBgPal, PALRAM_BASE + 15 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));

    CutsceneFederationDispatchSetupOam(FEDERATION_DISPATCH_OAM_TYPE_NAVIGATION_PAD, SCREEN_X_MIDDLE, 128);
    CutsceneFederationDispatchSetupOam(FEDERATION_DISPATCH_OAM_TYPE_NAVIGATION_PANEL_GLOW, SCREEN_X_MIDDLE, 128);
    CutsceneFederationDispatchSetupOam(FEDERATION_DISPATCH_OAM_TYPE_NAVIGATION_PANEL, SCREEN_X_MIDDLE, 128);

    WRITE_16(REG_BG1CNT, CREATE_BGCNT(0, 24, BGCNT_LOW_MID_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG2CNT, CREATE_BGCNT(0, 25, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256));

    WRITE_16(REG_DISPCNT, DCNT_BG1 | DCNT_BG2 | DCNT_OBJ);

    gWrittenToBldy--;

    CutsceneDrawAllOam();

    CallbackSetVBlank(CutsceneFederationDispatchVBlank);
}

/**
 * @brief 9ab64 | 64 | Processes the federation dispatch cutscene
 *
 */
boolu32 CutsceneFederationDispatchProcess(void)
{
    boolu32 finished;

    finished = FALSE;

    switch (MISC_CUTSCENE_DATA.subStage)
    {
        case 0:
            APPLY_DELTA_TIME_INC(MISC_CUTSCENE_DATA.timer);
            if (MISC_CUTSCENE_DATA.timer >= CONVERT_SECONDS(.5f))
            {
                MISC_CUTSCENE_DATA.subStage = 1;
                MISC_CUTSCENE_DATA.timer = 0;
                CutsceneFederationDispatchSetupOam(FEDERATION_DISPATCH_OAM_TYPE_NAVIGATION_SCREEN, SCREEN_X_MIDDLE, 68);
                CutsceneProcessOam();
            }
            CutsceneDrawAllOam();
            break;

        case 1:
            CutsceneProcessOam();
            CutsceneDrawAllOam();
            break;

        case 2:
            CutsceneProcessOam();
            CutsceneDrawAllOam();
            finished = TRUE;
            break;
    }

    return finished;
}

/**
 * @brief 9abc8 | 10c | Spawns an OAM for the federation dispatch cutscene
 *
 */
u8 CutsceneFederationDispatchSetupOam(FederationDispatchOamType type, s16 xPosition, s16 yPosition)
{
    u8 slot;

    for (slot = 0; slot < ARRAY_SIZE(MISC_CUTSCENE_DATA.oam); slot++)
    {
        if (MISC_CUTSCENE_DATA.oam[slot].type == FEDERATION_DISPATCH_OAM_TYPE_NONE)
            break;
    }

    if (slot >= ARRAY_SIZE(MISC_CUTSCENE_DATA.oam))
        return ARRAY_SIZE(MISC_CUTSCENE_DATA.oam);

    DMA3_FILL_32(0, &MISC_CUTSCENE_DATA.oam[slot], sizeof(struct MiscCutsceneOam));

    MISC_CUTSCENE_DATA.oam[slot].xPosition = xPosition;
    MISC_CUTSCENE_DATA.oam[slot].yPosition = yPosition;
    MISC_CUTSCENE_DATA.oam[slot].type = type;
    MISC_CUTSCENE_DATA.oam[slot].isDrawn = TRUE;

    if (type == FEDERATION_DISPATCH_OAM_TYPE_NAVIGATION_PAD)
    {
        MISC_CUTSCENE_DATA.oam[slot].pOam = sFederationDispatchNavigationPadOam;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneProcessOam_Empty;
    }
    else if (type == FEDERATION_DISPATCH_OAM_TYPE_NAVIGATION_PANEL_GLOW)
    {
        MISC_CUTSCENE_DATA.oam[slot].pOam = sFederationDispatchNavigationPanelOam_BlueGlow;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneFederationDispatchProcessNavigationPanel;
    }
    else if (type == FEDERATION_DISPATCH_OAM_TYPE_NAVIGATION_PANEL)
    {
        MISC_CUTSCENE_DATA.oam[slot].pOam = sFederationDispatchNavigationPanelOam;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneProcessOam_Empty;
    }
    else if (type == FEDERATION_DISPATCH_OAM_TYPE_NAVIGATION_SCREEN)
    {
        MISC_CUTSCENE_DATA.oam[slot].pOam = sFederationDispatchNavigationScreenOam_Activating;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneFederationDispatchProcessIncomingDispatch;
    }

    return slot;
}

/**
 * @brief 9acd4 | 20 | Processes the navigation panel in the federation dispatch cutscene
 *
 */
void CutsceneFederationDispatchProcessNavigationPanel(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->stage = 1;
        pOam->animationDurationCounter = 0;
        pOam->currentAnimationFrame = 0;
        pOam->pOam = sFederationDispatchNavigationPanelOam_GreenGlow;
    }
}

/**
 * @brief 9acf4 | 70 | Processes the incoming dispatch in the federation dispatch cutscene
 *
 */
void CutsceneFederationDispatchProcessIncomingDispatch(struct MiscCutsceneOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];

        if (pOam->timer == 0)
        {
            SoundPlay(SOUND_22F);
            pOam->timer = 1;
        }

        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
        {
            pOam->stage = 1;
            pOam->timer = 0;
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->pOam = sFederationDispatchNavigationScreenOam_DisplayingText;
        }
    }
    else if (pOam->stage == 1)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer == CONVERT_SECONDS(3))
        {
            pOam->stage = 2;
            pOam->timer = 0;
            MISC_CUTSCENE_DATA.subStage = 2;
        }
    }
}

/**
 * @brief 9ad64 | a8 | V-blank for the federation dispatch cutscene
 *
 */
void CutsceneFederationDispatchVBlank(void)
{
    DMA3_COPY_32(gOamData, OAM_BASE, OAM_SIZE / sizeof(u32));

    WRITE_16(REG_BLDY, gWrittenToBldy);

    MISC_CUTSCENE_DATA.palTimer++;
    switch (MISC_CUTSCENE_DATA.palTimer)
    {
        case 7:
            DMA3_COPY_32(&sFederationDispatchAnimatedBgPal[1 * PAL_ROW], PALRAM_BASE + 15 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
            break;

        case 14:
            DMA3_COPY_32(&sFederationDispatchAnimatedBgPal[2 * PAL_ROW], PALRAM_BASE + 15 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
            break;

        case 21:
            DMA3_COPY_32(&sFederationDispatchAnimatedBgPal[3 * PAL_ROW], PALRAM_BASE + 15 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
            break;

        case 28:
            DMA3_COPY_32(sFederationDispatchAnimatedBgPal, PALRAM_BASE + 15 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
            MISC_CUTSCENE_DATA.palTimer = 0;
            break;
    }
}

/**
 * @brief 9ae0c | c | V-blank for the federation dispatch cutscene setup
 *
 */
void CutsceneFederationDispatchInitVBlank(void)
{
    UpdateAudio();
}

