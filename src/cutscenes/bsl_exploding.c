#include "cutscenes/bsl_exploding.h"

#include "globals.h"

#include "constants/audio.h"

#include "cutscenes/cutscene_util.h"

#include "data/cutscenes/restricted_lab_detaching_data.h"

/**
 * @brief 9c1c8 | 8c | Main handler for the BSL exploding cutscene
 */
boolu32 CutsceneBslExploding(void)
{
    boolu32 finished;

    finished = FALSE;

    switch (MISC_CUTSCENE_DATA.stage)
    {
        case 0:
            MISC_CUTSCENE_DATA.stage = 1;
            CutsceneBslExplodingInit();
            break;

        case 1:
            if (gWrittenToBldy == BLDY_MAX_VALUE)
                SoundPlay_3b1c(SOUND_247);

            CutsceneFadeIn();

            if (gWrittenToBldy == 0)
                MISC_CUTSCENE_DATA.stage++;
            break;

        case 2:
            if (CutsceneBslExplodingProcess())
            {
                MISC_CUTSCENE_DATA.stage = 3;
                WRITE_16(REG_BLDCNT, BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_INCREASE_EFFECT);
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
 * @brief 9c254 | 190 | Setup for the BSL exploding cutscene
 */
void CutsceneBslExplodingInit(void)
{
    WRITE_16(REG_IME, FALSE);
    WRITE_16(REG_DISPSTAT, READ_16(REG_DISPSTAT) & ~DSTAT_IF_HBLANK);
    WRITE_16(REG_IE, READ_16(REG_IE) & ~IF_HBLANK);
    WRITE_16(REG_IME, TRUE);

    CallbackSetVBlank(CutsceneBslExplodingInitVBlank);

    WRITE_16(REG_DISPCNT, 0);

    LZ77UncompVram(sRestrictedLabDetachingObjGfx, VRAM_OBJ);

    DMA3_COPY_32(sRestrictedLabDetachingObjPal, PALRAM_OBJ, PAL_SIZE / sizeof(u32));

    LZ77UncompVram(sRestrictedLabDetachingBgGfx, VRAM_BASE);
    LZ77UncompVram(sRestrictedLabDetachingExplosionFlashTilemap, VRAM_BASE + 0xE000);
    LZ77UncompVram(sRestrictedLabDetachingSpaceTilemap, VRAM_BASE + 0xE800);
    LZ77UncompVram(sBslExplodingLightBeamsThroughCracksTilemap, VRAM_BASE + 0xF000);
    LZ77UncompVram(sBslExplodingBslCloseUpSpaceTilemap, VRAM_BASE + 0xF800);

    DMA3_COPY_32(sRestrictedLabDetachingBgPal, PALRAM_BASE, PAL_SIZE / sizeof(u32));

    SET_BACKDROP_COLOR(COLOR_BLACK);

    WRITE_16(REG_BG0CNT, CREATE_BGCNT(0, 28, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG1CNT, CREATE_BGCNT(0, 29, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG2CNT, CREATE_BGCNT(0, 30, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG3CNT, CREATE_BGCNT(0, 31, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256));

    WRITE_16(REG_DISPCNT, DCNT_BG3 | DCNT_OBJ);

    gWrittenToBldy = BLDY_MAX_VALUE;
    gWrittenToBldalpha_Eva = 8;
    gWrittenToBldalpha_Evb = BLDALPHA_MAX_VALUE;

    CutsceneBslExplodingSetupOam(BSL_EXPLODING_OAM_TYPE_SCROLLER, 0, 0, FALSE);
    CutsceneBslExplodingSetupOam(BSL_EXPLODING_OAM_TYPE_BSL_CLOSE_UP, 112, 88, FALSE);

    MISC_CUTSCENE_DATA.palTransferFlag = 0;
    MISC_CUTSCENE_DATA.palIndex = 0;

    DMA3_COPY_32(&sRestrictedLabDetachingExplosionFlashPal[MISC_CUTSCENE_DATA.palIndex * PAL_ROW], PALRAM_BASE + 9 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));

    CutsceneDrawAllOam();

    CallbackSetVBlank(CutsceneBslExplodingVBlank);
}

/**
 * @brief 9c3e4 | 214 | Processes the BSL exploding cutscene
 */
boolu32 CutsceneBslExplodingProcess(void)
{
    boolu32 finished;

    finished = FALSE;

    APPLY_DELTA_TIME_INC(MISC_CUTSCENE_DATA.timer);

    switch (MISC_CUTSCENE_DATA.subStage)
    {
        case 0:
            MISC_CUTSCENE_DATA.timer = 0;
            MISC_CUTSCENE_DATA.subStage = 1;
            break;

        case 1:
            if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(.25f))
            {
                WRITE_16(REG_BLDCNT, BLDCNT_BG2_FIRST_TARGET_PIXEL | BLDCNT_ALPHA_BLENDING_EFFECT | BLDCNT_BG2_SECOND_TARGET_PIXEL
                         | BLDCNT_BG3_SECOND_TARGET_PIXEL | BLDCNT_OBJ_SECOND_TARGET_PIXEL);
                WRITE_16(REG_DISPCNT, READ_16(REG_DISPCNT) | DCNT_BG2);
                MISC_CUTSCENE_DATA.timer = 0;
                MISC_CUTSCENE_DATA.subStage = 2;
            }
            break;

        case 2:
            if (gWrittenToBldalpha_Eva < BLDALPHA_MAX_VALUE)
            {
                if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(1.f / 60))
                {
                    MISC_CUTSCENE_DATA.timer = 0;
                    gWrittenToBldalpha_Eva += 2;
                }
                gWrittenToBldy = BLDY_MAX_VALUE;
            }
            else if (MISC_CUTSCENE_DATA.timer == TWO_THIRD_SECOND)
            {
                WRITE_16(REG_BLDCNT, BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT);
                WRITE_16(REG_DISPCNT, DCNT_BG1 | DCNT_OBJ);
                CutsceneDestroyOamOfType(BSL_EXPLODING_OAM_TYPE_SCROLLER);
                CutsceneDestroyOamOfType(BSL_EXPLODING_OAM_TYPE_BSL_CLOSE_UP);
                CutsceneBslExplodingSetupOam(BSL_EXPLODING_OAM_TYPE_BSL_FAR, SCREEN_X_MIDDLE, 90, TRUE);
                MISC_CUTSCENE_DATA.timer = 0;
                MISC_CUTSCENE_DATA.subStage = 3;
            }
            break;

        case 3:
            if (MISC_CUTSCENE_DATA.timer == DELTA_TIME)
            {
                gWrittenToBldy = 0;
                gWrittenToBldalpha_Eva = 10;
                gWrittenToBldalpha_Evb = 10;
                MISC_CUTSCENE_DATA.timer = 0;
                MISC_CUTSCENE_DATA.subStage = 4;
            }
            break;

        case 4:
            if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(1))
            {
                WRITE_16(REG_BLDCNT, BLDCNT_BG0_FIRST_TARGET_PIXEL | BLDCNT_ALPHA_BLENDING_EFFECT | BLDCNT_BG1_SECOND_TARGET_PIXEL
                         | BLDCNT_BG2_SECOND_TARGET_PIXEL | BLDCNT_BG3_SECOND_TARGET_PIXEL | BLDCNT_OBJ_SECOND_TARGET_PIXEL);
                WRITE_16(REG_DISPCNT, READ_16(REG_DISPCNT) | DCNT_BG0);
                MISC_CUTSCENE_DATA.timer = 0;
                MISC_CUTSCENE_DATA.subStage = 5;
            }
            break;

        case 5:
            if (MISC_CUTSCENE_DATA.palIndex < ARRAY_SIZE(sRestrictedLabDetachingExplosionFlashPal) / PAL_ROW - 1)
            {
                if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(1.f / 15))
                {
                    MISC_CUTSCENE_DATA.timer = 0;
                    MISC_CUTSCENE_DATA.palTransferFlag = TRUE;
                    MISC_CUTSCENE_DATA.palIndex++;
                    if (MISC_CUTSCENE_DATA.palIndex == 1)
                    {
                        CutsceneBslExplodingSetupOam(BSL_EXPLODING_OAM_TYPE_EXPLOSIONS, SCREEN_X_MIDDLE, 96, FALSE);
                        CutsceneBslExplodingSetupOam(BSL_EXPLODING_OAM_TYPE_EXPLOSIONS, 95, 80, FALSE);
                        CutsceneBslExplodingSetupOam(BSL_EXPLODING_OAM_TYPE_EXPLOSIONS, 140, 105, FALSE);
                    }
                    else if (MISC_CUTSCENE_DATA.palIndex == 2)
                    {
                        CutsceneBslExplodingSetupOam(BSL_EXPLODING_OAM_TYPE_EXPLOSIONS, SCREEN_X_MIDDLE, 84, FALSE);
                        CutsceneBslExplodingSetupOam(BSL_EXPLODING_OAM_TYPE_EXPLOSIONS, 145, 85, FALSE);
                    }
                    else if (MISC_CUTSCENE_DATA.palIndex == 3)
                    {
                        CutsceneBslExplodingSetupOam(BSL_EXPLODING_OAM_TYPE_EXPLOSIONS, 96, 106, FALSE);
                    }
                }
            }
            else if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(.25f))
            {
                MISC_CUTSCENE_DATA.timer = 0;
                gWrittenToBldy = BLDY_MAX_VALUE;
                MISC_CUTSCENE_DATA.subStage = 6;
            }
            break;

        case 6:
            if (gWrittenToBldalpha_Eva < BLDALPHA_MAX_VALUE)
            {
                if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(.1f))
                {
                    MISC_CUTSCENE_DATA.timer = 0;
                    gWrittenToBldalpha_Eva++;
                }
            }
            else
            {
                WRITE_16(REG_BLDCNT, BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_INCREASE_EFFECT);
                if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(4.f / 15))
                {
                    MISC_CUTSCENE_DATA.timer = 0;
                    finished = 1;
                }
            }
            break;
    }

    CutsceneProcessOam();
    CutsceneDrawAllOam();

    return finished;
}

/**
 * @brief 9c5f8 | 2c | Processes the scrolling in the BSL exploding cutscene
 */
void CutsceneBslExplodingProcessScrolling(struct MiscCutsceneOam* pOam)
{
    APPLY_DELTA_TIME_INC(pOam->timer);
    if (pOam->timer == CONVERT_SECONDS(.5f))
    {
        pOam->timer = 0;
        pOam->xPosition--;
    }
    WRITE_16(REG_BG3HOFS, pOam->xPosition);
}

/**
 * @brief 9c624 | 5c | Processes the far view in the BSL exploding cutscene
 */
void CutsceneBslExplodingProcessBslFar(struct MiscCutsceneOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        if (MISC_CUTSCENE_DATA.subStage == 5 && MISC_CUTSCENE_DATA.palIndex == 5)
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->pOam = sBslExplodingExplosionOam;
            pOam->stage = 1;
        }
    }
    else if (pOam->stage == 1)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
        {
            pOam->type = BSL_EXPLODING_OAM_TYPE_NONE;
            pOam->isDrawn = FALSE;
        }
    }
}

/**
 * @brief 9c680 | 2c | Processes the explosions in the BSL exploding cutscene
 */
void CutsceneBslExplodingProcessExplosions(struct MiscCutsceneOam* pOam)
{
    const struct FrameData* frame;

    frame = &pOam->pOam[pOam->currentAnimationFrame];
    if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
    {
        pOam->type = BSL_EXPLODING_OAM_TYPE_NONE;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9c6ac | 1a4 | Spawns an OAM for the BSL exploding cutscene
 */
u8 CutsceneBslExplodingSetupOam(BslExplodingOamType type, s16 xPosition, s16 yPosition, boolu8 descendingSearch)
{
    s8 slot;

    if (!descendingSearch)
    {
        for (slot = 0; slot < ARRAY_SIZE(MISC_CUTSCENE_DATA.oam); slot++)
        {
            if (MISC_CUTSCENE_DATA.oam[slot].type == BSL_EXPLODING_OAM_TYPE_NONE)
                break;
        }

        if (slot >= ARRAY_SIZE(MISC_CUTSCENE_DATA.oam))
            return ARRAY_SIZE(MISC_CUTSCENE_DATA.oam);
    }
    else
    {
        for (slot = ARRAY_SIZE(MISC_CUTSCENE_DATA.oam) - 1; slot >= 0; slot--)
        {
            if (MISC_CUTSCENE_DATA.oam[slot].type == BSL_EXPLODING_OAM_TYPE_NONE)
                break;
        }

        if (slot < 0)
            return ARRAY_SIZE(MISC_CUTSCENE_DATA.oam);
    }

    DMA3_FILL_32(0, &MISC_CUTSCENE_DATA.oam[slot], sizeof(struct MiscCutsceneOam));

    MISC_CUTSCENE_DATA.oam[slot].xPosition = xPosition;
    MISC_CUTSCENE_DATA.oam[slot].yPosition = yPosition;
    MISC_CUTSCENE_DATA.oam[slot].type = type;
    MISC_CUTSCENE_DATA.oam[slot].isDrawn = TRUE;

    if (type == BSL_EXPLODING_OAM_TYPE_SCROLLER)
    {
        MISC_CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneBslExplodingProcessScrolling;
    }
    else if (type == BSL_EXPLODING_OAM_TYPE_BSL_CLOSE_UP)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 2;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sBslExplodingBslOam_CloseUp;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneProcessOam_Empty;
    }
    else if (type == BSL_EXPLODING_OAM_TYPE_BSL_FAR)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 2;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sBslExplodingBslOam_Far;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneBslExplodingProcessBslFar;
    }
    else if (type == BSL_EXPLODING_OAM_TYPE_EXPLOSIONS)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 2;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sBslExplodingExplosionOam;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneBslExplodingProcessExplosions;
    }

    return slot;
}

/**
 * @brief 9c850 | 58 | Returns position and scaling of a BSL exploding cutscene OAM (unused)
 */
u8 CutsceneBslExplodingGetOamInfoByType(BslExplodingOamType type, s16* pXPosition, s16* pYPosition, s16* pScaling)
{
    u8 slot;

    for (slot = 0; slot < ARRAY_SIZE(MISC_CUTSCENE_DATA.oam); slot++)
    {
        if (MISC_CUTSCENE_DATA.oam[slot].type == type)
        {
            *pXPosition = MISC_CUTSCENE_DATA.oam[slot].xPosition;
            *pYPosition = MISC_CUTSCENE_DATA.oam[slot].yPosition;
            *pScaling = MISC_CUTSCENE_DATA.oam[slot].scaling;

            return slot;
        }
    }

    // Default values if not found
    *pXPosition = 300;
    *pYPosition = 200;
    *pScaling = Q_8_8(1);

    return 0;
}

/**
 * @brief 9c8a8 | 84 | VBlank for the BSL exploding cutscene
 */
void CutsceneBslExplodingVBlank(void)
{
    DMA3_COPY_32(gOamData, OAM_BASE, OAM_SIZE / sizeof(u32));

    WRITE_16(REG_BLDALPHA, C_16_2_8(gWrittenToBldalpha_Evb, gWrittenToBldalpha_Eva));
    WRITE_16(REG_BLDY, gWrittenToBldy);

    if (MISC_CUTSCENE_DATA.palTransferFlag == TRUE)
    {
        MISC_CUTSCENE_DATA.palTransferFlag = FALSE;
        DMA3_COPY_32(&sRestrictedLabDetachingExplosionFlashPal[MISC_CUTSCENE_DATA.palIndex * PAL_ROW], PALRAM_BASE + 9 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
    }
}

/**
 * @brief 9c92c | c | VBlank for the BSL exploding cutscene setup
 */
void CutsceneBslExplodingInitVBlank(void)
{
    UpdateAudio();
}
