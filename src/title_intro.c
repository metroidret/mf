#include "title_intro.h"
#include "new_file_intro.h"
#include "globals.h"

#include "cutscenes/special_cutscene.h"

#include "data/audio.h"
#include "data/generic_data.h"
#include "data/cutscene_data.h"
#include "data/sprite_data.h"

// V-blank callbacks
void unk_93884(void);
void TitleIntroShipAlertAndDraftingVBlank(void);

/**
 * @brief 9209c | 1a0 | Unused intro setup function
 *
 */
void unk_9209c(void)
{
    u16 i;
    u16* tmp1;
    u16* tmp2;

    WRITE_16(REG_IME, FALSE);
    WRITE_16(REG_DISPSTAT, READ_16(REG_DISPSTAT) & ~DSTAT_IF_HBLANK);
    WRITE_16(REG_IE, READ_16(REG_IE) & ~IF_HBLANK);
    WRITE_16(REG_IME, TRUE);

    CallbackSetVBlank(SpecialCutsceneInitVBlank);

    DMA3_FILL_32(0, &gNonGameplayRam, sizeof(gNonGameplayRam));

    for (i = 0; i < ARRAY_SIZE(sIntroSamusSittingBgGfxPointers); i++)
        LZ77UncompVram(sIntroSamusSittingBgGfxPointers[i], VRAM_BASE + 0x8000 + i * 0x1000);

    LZ77UncompVram(sTitleIntroSamusSittingTilemap, VRAM_BASE + 0xE800);
    LZ77UncompVram(sIntroSamusShipFlyingTextTilemap, VRAM_BASE + 0xE000);

    DMA3_COPY_32(sTitleIntroSamusSittingBgPal, PALRAM_BASE, 16 * PAL_ROW_SIZE / sizeof(u32));

    WRITE_16(REG_BG0HOFS, 0);
    WRITE_16(REG_BG0VOFS, 0);
    WRITE_16(REG_BG1HOFS, 0);
    WRITE_16(REG_BG1VOFS, 0);
    WRITE_16(REG_BG2HOFS, 0);
    WRITE_16(REG_BG2VOFS, 0);
    WRITE_16(REG_BG3HOFS, 0);
    WRITE_16(REG_BG3VOFS, 0);

    gBg2XPosition = 8;
    gBg2YPosition = 8;
    gBg3XPosition = 8;
    gBg3YPosition = 8;

    WRITE_16(REG_BG0CNT, CREATE_BGCNT(2, 28, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG1CNT, CREATE_BGCNT(2, 29, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BLDCNT, BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT);
    gWrittenToBldy = BLDY_MAX_VALUE;
    WRITE_16(REG_BLDY, BLDY_MAX_VALUE);

    // Doesn't match
    //gWrittenToBldalpha_Eva = 0;
    //gWrittenToBldalpha_Evb = BLDALPHA_MAX_VALUE;
    tmp1 = &gWrittenToBldalpha_Eva;
    tmp2 = &gWrittenToBldalpha_Evb;
    *tmp1 = 0;
    *tmp2 = BLDALPHA_MAX_VALUE;

    WRITE_16(REG_BLDALPHA, C_16_2_8(gWrittenToBldalpha_Evb, gWrittenToBldalpha_Eva));

    SpecialCutsceneProcessOam();
    SpecialCutsceneDrawAllOam();

    CUTSCENE_DATA.pText = sCutsceneTextNone;

    DMA3_FILL_32(0, VRAM_BASE + 0xD000, (VRAM_SIZE / 6) / sizeof(u32));

    WRITE_16(REG_DISPCNT, DCNT_BG0 | DCNT_BG1 | DCNT_OBJ);

    CallbackSetVBlank(unk_93884);
}

/**
 * @brief 9223c | 294 | Processes the title intro Samus in ship cutscene
 *
 */
boolu32 TitleIntroSamusInShipProcess(void)
{
    boolu32 finished;

    finished = FALSE;

    APPLY_DELTA_TIME_INC(CUTSCENE_DATA.timer);

    switch (CUTSCENE_DATA.subStage)
    {
        case 0:
            if (CUTSCENE_DATA.timer <= 5 * DELTA_TIME)
            {
                LZ77UncompVram(sIntroSamusSittingBgGfxPointers[CUTSCENE_DATA.timer - 1], VRAM_BASE + 0x8000 + (CUTSCENE_DATA.timer - 1) * 0x1000);
            }
            else if (CUTSCENE_DATA.timer == 6 * DELTA_TIME)
            {
                LZ77UncompVram(sTitleIntroSamusSittingTilemap, VRAM_BASE + 0xE800);
                DMA3_COPY_32(sTitleIntroSamusSittingBgPal, PALRAM_BASE, 8 * PAL_ROW_SIZE / sizeof(u32));
                gWrittenToBldalpha_Eva = 0;
                gWrittenToBldalpha_Evb = BLDALPHA_MAX_VALUE;
                WRITE_16(REG_BG1HOFS, 0);
                WRITE_16(REG_BG1VOFS, 0);
                WRITE_16(REG_BG1CNT, CREATE_BGCNT(2, 29, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256));
            }
            else if (CUTSCENE_DATA.timer == 7 * DELTA_TIME)
            {
                WRITE_16(REG_BLDCNT, BLDCNT_BG1_FIRST_TARGET_PIXEL | BLDCNT_ALPHA_BLENDING_EFFECT | BLDCNT_BG3_SECOND_TARGET_PIXEL
                         | BLDCNT_OBJ_SECOND_TARGET_PIXEL | BLDCNT_BACKDROP_SECOND_TARGET_PIXEL);
                WRITE_16(REG_DISPCNT, READ_16(REG_DISPCNT) | DCNT_BG1);
                CUTSCENE_DATA.timer = 0;
                CUTSCENE_DATA.subStage = 1;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 1:
            if (CUTSCENE_DATA.timer == CONVERT_SECONDS(1.f / 60))
            {
                CUTSCENE_DATA.timer = 0;

                if (gWrittenToBldalpha_Evb)
                {
                    if (gWrittenToBldalpha_Evb == BLDALPHA_MAX_VALUE)
                    {
                        ApplyMusicSoundFading(sMusicTrackDataRom[sSoundDataEntries[SOUND_1EC].trackGroupNumber].pTrack, 10);
                        ApplyMusicSoundFading(sMusicTrackDataRom[sSoundDataEntries[SOUND_1ED].trackGroupNumber].pTrack, 10);
                    }

                    gWrittenToBldalpha_Evb -= 2;
                }
                else
                {
                    DMA3_FILL_32(0, &CUTSCENE_DATA.oam, sizeof(CUTSCENE_DATA.oam));
                    CUTSCENE_DATA.subStage = 2;
                }
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 2:
            if (CUTSCENE_DATA.timer == CONVERT_SECONDS(1.f / 60))
            {
                CUTSCENE_DATA.timer = 0;

                if (gWrittenToBldalpha_Eva < BLDALPHA_MAX_VALUE)
                {
                    if (!gWrittenToBldalpha_Eva)
                        PlayFadingSound(SOUND_1EB, 0);

                    gWrittenToBldalpha_Eva++;
                }
                else
                {
                    CUTSCENE_DATA.subStage = 3;
                }
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 3:
            if (CUTSCENE_DATA.timer == TWO_THIRD_SECOND)
            {
                CUTSCENE_DATA.timer = 0;
                CUTSCENE_DATA.subStage = 4;
                gWrittenToBldy = 0;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 4:
            CUTSCENE_DATA.timer = 0;
            CUTSCENE_DATA.subStage = 5;

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 5:
            if (CUTSCENE_DATA.timer == CONVERT_SECONDS(1.f / 60))
            {
                CUTSCENE_DATA.timer = 0;
                WRITE_16(REG_BLDCNT, BLDCNT_BRIGHTNESS_DECREASE_EFFECT | BLDCNT_SCREEN_FIRST_TARGET);
                CUTSCENE_DATA.subStage = 6;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 6:
            if (gWrittenToBldy < BLDY_MAX_VALUE)
            {
                gWrittenToBldy += 2;
            }
            else
            {
                CUTSCENE_DATA.timer = 0;
                CUTSCENE_DATA.subStage = 0;
                finished = TRUE;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;
    }

    IntroProcessText();

    return finished;
}

/**
 * @brief 924d0 | 270 | Setup for the title intro ship collision alert cutscene
 *
 */
void TitleIntroShipAlertInit(void)
{
    u16 i;

    WRITE_16(REG_IME, FALSE);
    WRITE_16(REG_DISPSTAT, READ_16(REG_DISPSTAT) & ~DSTAT_IF_HBLANK);
    WRITE_16(REG_IE, READ_16(REG_IE) & ~IF_HBLANK);
    WRITE_16(REG_IME, TRUE);

    CallbackSetVBlank(SpecialCutsceneInitVBlank);

    DMA3_FILL_32(0, &CUTSCENE_DATA.oam, sizeof(CUTSCENE_DATA.oam));

    for (i = 0; i < ARRAY_SIZE(sTitleIntroCollisionWarningObjGfxPointers); i++)
        LZ77UncompVram(sTitleIntroCollisionWarningObjGfxPointers[i], VRAM_OBJ + i * 0x1000);

    DMA3_COPY_32(sTitleIntroCollisionWarningObjPal, PALRAM_OBJ, 16 * PAL_ROW_SIZE / sizeof(u32));

    for (i = 0; i < ARRAY_SIZE(sTitleIntroCollisionWarningBgGfxPointers); i++)
        LZ77UncompVram(sTitleIntroCollisionWarningBgGfxPointers[i], VRAM_BASE + i * 0x1000);

    LZ77UncompVram(sTitleIntroCollisionWarningBgTilemap, VRAM_BASE + 0xF000);
    LZ77UncompVram(sIntroSamusShipFlyingTextTilemap, VRAM_BASE + 0xE000);

    DMA3_COPY_32(sTitleIntroCollisionWarningBgPal, PALRAM_BASE, 8 * PAL_ROW_SIZE / sizeof(u32));

    WRITE_16(REG_BG0HOFS, 0);
    WRITE_16(REG_BG0VOFS, 0);
    WRITE_16(REG_BG1HOFS, 0);
    WRITE_16(REG_BG1VOFS, 0);
    WRITE_16(REG_BG2HOFS, 0);
    WRITE_16(REG_BG2VOFS, 0);
    WRITE_16(REG_BG3HOFS, 0);
    WRITE_16(REG_BG3VOFS, 0);

    gBg2XPosition = 0;
    gBg2YPosition = 0;
    gBg3XPosition = 0;
    gBg3YPosition = 0;

    WRITE_16(REG_BG0CNT, CREATE_BGCNT(2, 28, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG1CNT, CREATE_BGCNT(0, 30, BGCNT_HIGH_MID_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG2CNT, CREATE_BGCNT(0, 31, BGCNT_LOW_MID_PRIORITY, BGCNT_SIZE_256x256));

    WRITE_16(REG_BLDCNT, BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT);
    gWrittenToBldy = BLDY_MAX_VALUE;
    WRITE_16(REG_BLDY, BLDY_MAX_VALUE);
    gWrittenToBldalpha_Eva = gWrittenToBldalpha_Evb = 0;
    WRITE_16(REG_BLDALPHA, C_16_2_8(gWrittenToBldalpha_Evb, gWrittenToBldalpha_Eva));

    TitleIntroSetupOam(19, 96, 128, FALSE);
    TitleIntroSetupOam(20, 128, 96, FALSE);
    TitleIntroSetupOam(21, 128, 128, FALSE);
    TitleIntroSetupOam(22, 200, 38, FALSE);
    TitleIntroSetupOam(23, 210, 88, FALSE);

    IntroSetupBigNumberOam(24, 210, 88, 210);
    IntroSetupBigNumberOam(25, 67, 151, 200);
    IntroSetupBigNumberOam(26, 44, 152, 200);
    IntroSetupBigNumberOam(27, 37, 152, 200);
    IntroSetupBigNumberOam(28, 69, 125, 200);
    IntroSetupBigNumberOam(29, 62, 125, 200);

    SpecialCutsceneProcessOam();
    SpecialCutsceneDrawAllOam();

    CUTSCENE_DATA.pText = sCutsceneTextNone;

    DMA3_FILL_32(0, VRAM_BASE + 0xD000, (VRAM_SIZE / 6) / sizeof(u32));

    WRITE_16(REG_DISPCNT, DCNT_BG0 | DCNT_BG1 | DCNT_OBJ);

    CallbackSetVBlank(TitleIntroShipAlertAndDraftingVBlank);
}

/**
 * @brief 92740 | f0 | Processes the title intro ship collision alert cutscene
 *
 */
boolu32 TitleIntroShipAlertProcess(void)
{
    boolu32 finished;

    finished = FALSE;

    APPLY_DELTA_TIME_INC(CUTSCENE_DATA.timer);

    switch (CUTSCENE_DATA.subStage)
    {
        case 0:
            TitleIntroShipAlertInit();
            CUTSCENE_DATA.subStage = 1;
            CUTSCENE_DATA.timer = 0;

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 1:
            if (gWrittenToBldy != 0)
            {
                gWrittenToBldy -= 2;
            }
            else
            {
                CUTSCENE_DATA.subStage = 2;
                CUTSCENE_DATA.timer = 0;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 2:
            if (CUTSCENE_DATA.timer == CONVERT_SECONDS(6 + 2.f / 3) - DELTA_TIME)
            {
                gWrittenToBldy = 0;
            }
            else if (CUTSCENE_DATA.timer == CONVERT_SECONDS(6 + 2.f / 3))
            {
                CUTSCENE_DATA.timer = 0;
                WRITE_16(REG_BLDCNT, BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT);
                CUTSCENE_DATA.subStage = 3;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 3:
            if (gWrittenToBldy < BLDY_MAX_VALUE)
            {
                if (gWrittenToBldy == 0)
                    ApplyMusicSoundFading(sMusicTrackDataRom[sSoundDataEntries[SOUND_1EB].trackGroupNumber].pTrack, 10);

                gWrittenToBldy += 2;
            }
            else
            {
                CUTSCENE_DATA.subStage = 0;
                CUTSCENE_DATA.timer = 0;
                finished = TRUE;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;
    }

    IntroProcessText();

    return finished;
}

/**
 * @brief 92830 | 1d0 | Setup for the title intro Samus drifting out cutscene
 *
 */
void TitleIntroSamusDriftingOutInit(void)
{
    WRITE_16(REG_IME, FALSE);
    WRITE_16(REG_DISPSTAT, READ_16(REG_DISPSTAT) & ~DSTAT_IF_HBLANK);
    WRITE_16(REG_IE, READ_16(REG_IE) & ~IF_HBLANK);
    WRITE_16(REG_IME, TRUE);

    CallbackSetVBlank(SpecialCutsceneInitVBlank);

    DMA3_FILL_32(0, &CUTSCENE_DATA.oam, sizeof(CUTSCENE_DATA.oam));

    LZ77UncompVram(sTitleIntroBslObjGfx, VRAM_OBJ);

    DMA3_COPY_32(sIntroSamusDriftingIntoAsteroidsObjPal, PALRAM_OBJ, 16 * PAL_ROW_SIZE / sizeof(u32));

    LZ77UncompVram(sTitleScreenSpaceBackgroundGfx, VRAM_BASE);
    LZ77UncompVram(sTitleScreenSpaceBackgroundTilemap, VRAM_BASE + 0xF800);
    LZ77UncompVram(sIntroSamusShipFlyingTextTilemap, VRAM_BASE + 0xE000);

    DMA3_COPY_32(sIntroSamusDriftingIntoAsteroidsBgPal, PALRAM_BASE, 16 * PAL_ROW_SIZE / sizeof(u32));

    SET_BACKDROP_COLOR(COLOR_BLACK);

    WRITE_16(REG_BG0HOFS, 0);
    WRITE_16(REG_BG0VOFS, 0);
    WRITE_16(REG_BG1HOFS, 0);
    WRITE_16(REG_BG1VOFS, 0);
    WRITE_16(REG_BG2HOFS, 0);
    WRITE_16(REG_BG2VOFS, 0);
    WRITE_16(REG_BG3HOFS, 0);
    WRITE_16(REG_BG3VOFS, 0);

    gBg2XPosition = 0;
    gBg2YPosition = 0;
    gBg3XPosition = 0;
    gBg3YPosition = 0;

    WRITE_16(REG_BG0CNT, CREATE_BGCNT(2, 28, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG3CNT, CREATE_BGCNT(0, 31, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256));

    WRITE_16(REG_BLDCNT, BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT);
    gWrittenToBldy = BLDY_MAX_VALUE;
    WRITE_16(REG_BLDY, BLDY_MAX_VALUE);
    gWrittenToBldalpha_Eva = gWrittenToBldalpha_Evb = 0;
    WRITE_16(REG_BLDALPHA, C_16_2_8(gWrittenToBldalpha_Evb, gWrittenToBldalpha_Eva));

    TitleIntroSetupOam(10, 145, 140, FALSE);
    TitleIntroSetupOam(11, 140, 80, FALSE);

    SpecialCutsceneProcessOam();
    SpecialCutsceneDrawAllOam();

    CUTSCENE_DATA.pText = sCutsceneTextNone;

    DMA3_FILL_32(0, VRAM_BASE + 0xD000, (VRAM_SIZE / 6) / sizeof(u32));

    WRITE_16(REG_DISPCNT, DCNT_BG3 | DCNT_OBJ);

    CallbackSetVBlank(TitleIntroShipAlertAndDraftingVBlank);
}

/**
 * @brief 92a00 | 1f4 | Processes the title intro Samus drifting out cutscene
 *
 */
boolu32 TitleIntroSamusDriftingOutProcess(void)
{
    boolu32 finished;
    s16 x;
    s16 y;

    finished = FALSE;

    APPLY_DELTA_TIME_INC(CUTSCENE_DATA.timer);

    switch (CUTSCENE_DATA.subStage)
    {
        case 0:
            TitleIntroSamusDriftingOutInit();
            CUTSCENE_DATA.subStage = 1;
            CUTSCENE_DATA.timer = 0;

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 1:
            if (gWrittenToBldy != 0)
            {
                if (gWrittenToBldy == BLDY_MAX_VALUE)
                {
                    PlayFadingSound(SOUND_1EC, 0);
                    PlayFadingSound(SOUND_1ED, 0);
                }

                gWrittenToBldy -= 2;
            }
            else
            {
                CUTSCENE_DATA.subStage = 2;
                CUTSCENE_DATA.timer = 0;
            }

            if (SpecialCutsceneGetRandomNumber() < 128 && CUTSCENE_DATA.numberOfProcessedOam < 10)
            {
                x = SpecialCutsceneGetRandomNumber();
                y = SpecialCutsceneGetRandomNumber();
                TitleIntroSetupOam(16, x, y, TRUE);
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 2:
            if (CUTSCENE_DATA.timer == CONVERT_SECONDS(2 + 1.f / 3))
                PlayMusic(MUSIC_PRE_TITLE_END, 15);

            if (SpecialCutsceneGetRandomNumber() < 128 && CUTSCENE_DATA.numberOfProcessedOam < 10)
            {
                x = SpecialCutsceneGetRandomNumber();
                y = SpecialCutsceneGetRandomNumber();
                TitleIntroSetupOam(16, x, y, TRUE);
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 3:
            if (SpecialCutsceneGetRandomNumber() < 128 && CUTSCENE_DATA.numberOfProcessedOam < 10)
            {
                x = SpecialCutsceneGetRandomNumber();
                y = SpecialCutsceneGetRandomNumber();
                TitleIntroSetupOam(16, x, y, TRUE);
            }

            if (CUTSCENE_DATA.timer == DELTA_TIME)
            {
                WRITE_16(REG_BLDCNT, BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_INCREASE_EFFECT);
                CUTSCENE_DATA.timer = 0;
                CUTSCENE_DATA.subStage = 4;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 4:
            if (gWrittenToBldy < BLDY_MAX_VALUE)
            {
                if (CUTSCENE_DATA.timer == CONVERT_SECONDS(1.f / 20))
                {
                    CUTSCENE_DATA.timer = 0;

                    if (gWrittenToBldy == 0)
                        ApplyMusicSoundFading(sMusicTrackDataRom[sSoundDataEntries[SOUND_1EC].trackGroupNumber].pTrack, 30);

                    gWrittenToBldy++;
                }
            }
            else if (CUTSCENE_DATA.timer == CONVERT_SECONDS(2.f / 15))
            {
                CUTSCENE_DATA.timer = 0;
                finished = TRUE;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;
    }

    IntroProcessText();

    return finished;
}

/**
 * @brief 92bf4 | 118 | Main handler for the title intro Samus crashing cutscenes
 *
 */
boolu32 TitleIntroSamusShipCrashing(void)
{
    boolu32 finished;

    finished = FALSE;

    switch (CUTSCENE_DATA.stage)
    {
        case 0:
            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();

            CUTSCENE_DATA.stage = 2;
            break;

        case 1:
            if (gWrittenToBldy != 0)
                gWrittenToBldy--;
            else
                CUTSCENE_DATA.stage = 2;

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 2:
            if (TitleIntroSamusInShipProcess())
            {
                CUTSCENE_DATA.subStage = 0;
                CUTSCENE_DATA.unk_213 = 0;
                CUTSCENE_DATA.stage = 3;
            }
            break;

        case 3:
            if (TitleIntroShipAlertProcess())
            {
                CUTSCENE_DATA.subStage = 0;
                CUTSCENE_DATA.unk_213 = 0;
                CUTSCENE_DATA.stage = 4;
            }
            break;

        case 4:
            if (TitleIntroSamusDriftingOutProcess())
            {
                CUTSCENE_DATA.subStage = 0;
                CUTSCENE_DATA.unk_213 = 0;
                CUTSCENE_DATA.stage = 5;
            }
            break;

        case 5:
            if (gWrittenToBldy < BLDY_MAX_VALUE)
            {
                gWrittenToBldy++;
            }
            else
            {
                CUTSCENE_DATA.stage = 0;
                finished = TRUE;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;
    }

    return finished;
}

/**
 * @brief 92d0c | 148 | Unused, modified variant of NewFileIntroProcessSamusFainting
 *
 */
void unk_92d0c(struct SpecialCutsceneOam* pOam)
{
    u8 rng1;
    u8 rng2;

    rng1 = sRandomNumberTable[MOD_AND(gFrameCounter16Bit, 32)] / 4;
    rng2 = sRandomNumberTable[MOD_AND(gFrameCounter16Bit + 7, 32)] / 4;

    if (!pOam->unk_8)
    {
        pOam->timer++;
        if (pOam->timer)
        {
            pOam->timer = 0;
            if (pOam->yPosition < 16)
            {
                pOam->yPosition += rng2;
                if (pOam->yPosition > 15)
                {
                    pOam->yPosition = 16;
                    pOam->unk_8 = 1;
                }
            }
        }
    }
    else
    {
        pOam->timer++;
        if (pOam->timer)
        {
            pOam->timer = 0;
            if (pOam->yPosition > 0)
            {
                pOam->yPosition -= rng2;
                if (pOam->yPosition <= 0)
                {
                    pOam->yPosition = 0;
                    pOam->unk_8 = 0;
                }
            }
        }
    }

    if (!pOam->unk_4)
    {
        pOam->unk_A++;
        if (pOam->unk_A)
        {
            pOam->unk_A = 0;
            if (pOam->xPosition < 16)
            {
                pOam->xPosition += rng1;
                if (pOam->xPosition > 15)
                {
                    pOam->xPosition = 16;
                    pOam->unk_4 = 1;
                }
            }
        }
    }
    else
    {
        pOam->unk_A++;
        if (pOam->unk_A)
        {
            pOam->unk_A = 0;
            if (pOam->xPosition > 0)
            {
                pOam->xPosition -= rng1;
                if (pOam->xPosition <= 0)
                {
                    pOam->xPosition = 0;
                    pOam->unk_4 = 0;
                }
            }
        }
    }

    gBg2XPosition = pOam->xPosition;
    gBg2YPosition = pOam->yPosition;

    if (CUTSCENE_DATA.subStage == 4)
    {
        pOam->rotation++;
        if (pOam->rotation == Q_8_8(1.f / 128))
        {
            pOam->rotation = 0;

            if (gWrittenToBldalpha_Eva)
                gWrittenToBldalpha_Eva--;

            if (gWrittenToBldalpha_Evb < BLDALPHA_MAX_VALUE)
                gWrittenToBldalpha_Evb++;
        }
    }
}

/**
 * @brief 92e54 | 26c | Processes Samus' ship drifting into asteroids
 *
 */
void TitleIntroProcessDriftingShip(struct SpecialCutsceneOam* pOam)
{
    const struct FrameData* frame;

    pOam->unk_A++;

    if (pOam->stage == 0)
    {
        pOam->unk_A = 0;
        pOam->spawnX = pOam->xPosition;
        pOam->spawnY = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        pOam->yPosition = pOam->spawnY + (SIN(pOam->timer) >> 7);

        if (pOam->timer > CONVERT_SECONDS(13.f / 15))
        {
            pOam->unk_4++;
            if (pOam->unk_4 == 12)
            {
                pOam->rotation--;
                pOam->xPosition--;
                pOam->unk_4 = 0;
            }

            pOam->unk_8++;
            if (pOam->unk_8 == 10)
            {
                pOam->unk_8 = 0;
                pOam->scaling -= Q_8_8(0.005);
            }
        }

        if (pOam->timer >= CONVERT_SECONDS(2 + 2.f / 15))
        {
            pOam->unk_8 = 0;
            pOam->unk_A = 0;
            pOam->unk_4 = 0;
            pOam->timer = 0;
            pOam->spawnX = pOam->xPosition;
            pOam->spawnY = pOam->yPosition;
            pOam->stage = 2;
            SoundPlay(SOUND_1F2);
        }
    }
    else if (pOam->stage == 2)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        pOam->xPosition = pOam->spawnX - (pOam->unk_A >> 2);
        pOam->yPosition = pOam->spawnY - (pOam->unk_A >> 3) + (SIN(pOam->timer) >> 7);

        pOam->unk_4++;
        if (pOam->unk_4 == 12)
        {
            pOam->rotation--;
            pOam->unk_4 = 0;
        }

        pOam->unk_8++;
        if (pOam->unk_8 == 2)
        {
            pOam->unk_8 = 0;
            pOam->scaling -= Q_8_8(0.005);
        }

        if (pOam->timer == 0)
        {
            pOam->unk_8 = 0;
            pOam->unk_A = 0;
            pOam->unk_4 = 0;
            pOam->timer = 0;
            pOam->spawnX = pOam->xPosition;
            pOam->spawnY = pOam->yPosition;
            pOam->stage = 3;
        }
    }
    else if (pOam->stage == 3)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        pOam->xPosition = pOam->spawnX - (pOam->unk_A >> 2);
        pOam->yPosition = pOam->spawnY - (pOam->unk_A >> 3);

        pOam->unk_4++;
        if (pOam->unk_4 == 12)
        {
            pOam->rotation--;
            pOam->unk_4 = 0;
        }

        pOam->unk_8++;
        if (pOam->unk_8 == 1)
        {
            pOam->unk_8 = 0;
            pOam->scaling -= Q_8_8(0.005);
        }

        if (pOam->timer == 0)
        {
            pOam->unk_8 = 0;
            pOam->unk_A = 0;
            pOam->unk_4 = 0;
            pOam->timer = 0;
            pOam->spawnX = pOam->xPosition;
            pOam->spawnY = pOam->yPosition;
            pOam->stage = 4;
        }

        if (pOam->scaling < 3)
        {
            pOam->unk_8 = 0;
            pOam->unk_A = 0;
            pOam->unk_4 = 0;
            pOam->timer = 0;
            pOam->spawnX = pOam->xPosition;
            pOam->spawnY = pOam->yPosition;
            pOam->stage = 5;
        }
    }
    else if (pOam->stage == 4)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        pOam->xPosition = pOam->spawnX - (pOam->unk_A >> 1);
        pOam->yPosition = pOam->spawnY - (pOam->unk_A >> 2);

        pOam->unk_4++;
        if (pOam->unk_4 == 12)
        {
            pOam->rotation--;
            pOam->unk_4 = 0;
        }

        pOam->unk_8++;
        if (pOam->unk_8 == 1)
        {
            pOam->unk_8 = 0;
            pOam->scaling -= Q_8_8(0.005);
        }

        if (pOam->scaling < 3)
        {
            pOam->unk_8 = 0;
            pOam->unk_A = 0;
            pOam->unk_4 = 0;
            pOam->timer = 0;
            pOam->spawnX = pOam->xPosition;
            pOam->spawnY = pOam->yPosition;
            pOam->stage = 5;
        }
    }
    else if (pOam->stage == 5)
    {
        pOam->unk_A = 0;
        pOam->scaling = Q_8_8(1);
        pOam->animationDurationCounter = 0;
        pOam->currentAnimationFrame = 0;
        pOam->affineMode = OAM_AFFINE_MODE_NORMAL;
        pOam->pOam = sOam_60ad48;
        pOam->stage = 6;
        SoundPlay_3b1c(SOUND_1F3);
        CUTSCENE_DATA.timer = 0;
        CUTSCENE_DATA.subStage = 3;
    }
    else if (pOam->stage == 6)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
        {
            pOam->type = 0;
            pOam->isDrawn = FALSE;
        }
    }
}

 /**
 * @brief 930c0 | 64 | To document
 */
NAKED_FUNCTION
void IntroProcessBslShipSpawning(struct SpecialCutsceneOam* pOam)
{
    asm(" \n\
    push {r4, r5, lr} \n\
    add r4, r0, #0 \n\
    ldrb r5, [r4, #0x14] \n\
    cmp r5, #0 \n\
    bne _0809311C \n\
    ldrh r1, [r4, #0xc] \n\
    add r1, #0x7a \n\
    lsl r1, r1, #0x10 \n\
    asr r1, r1, #0x10 \n\
    mov r0, #0xe \n\
    ldrsh r2, [r4, r0] \n\
    mov r0, #0xc \n\
    mov r3, #0 \n\
    bl TitleIntroSetupOam \n\
    ldrh r1, [r4, #0xc] \n\
    add r1, #0x32 \n\
    lsl r1, r1, #0x10 \n\
    asr r1, r1, #0x10 \n\
    ldrh r2, [r4, #0xe] \n\
    add r2, #1 \n\
    lsl r2, r2, #0x10 \n\
    asr r2, r2, #0x10 \n\
    mov r0, #0xd \n\
    mov r3, #0 \n\
    bl TitleIntroSetupOam \n\
    ldrh r1, [r4, #0xc] \n\
    add r1, #0x24 \n\
    lsl r1, r1, #0x10 \n\
    asr r1, r1, #0x10 \n\
    mov r0, #0xe \n\
    ldrsh r2, [r4, r0] \n\
    mov r0, #0xe \n\
    mov r3, #0 \n\
    bl TitleIntroSetupOam \n\
    mov r0, #0xc \n\
    ldrsh r1, [r4, r0] \n\
    mov r0, #0xe \n\
    ldrsh r2, [r4, r0] \n\
    mov r0, #0xf \n\
    mov r3, #0 \n\
    bl TitleIntroSetupOam \n\
    strb r5, [r4, #0x10] \n\
_0809311C: \n\
    pop {r4, r5} \n\
    pop {r0} \n\
    bx r0 \n\
    ");
}

 /**
 * @brief 93124 | d4 | To document
 */
void IntroProcessBslShipBack(struct SpecialCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer == ONE_THIRD_SECOND)
        {
            pOam->spawnX++;
            pOam->timer = 0;

            if (pOam->unk_A == 4)
                pOam->unk_A = 0;

            if (pOam->unk_A < 2)
                pOam->yPosition++;
            else if (pOam->unk_A < 4)
                pOam->yPosition--;

            if (pOam->spawnX == 30)
            {
                pOam->stage = 1;
                pOam->timer = 0;
            }

            pOam->unk_A++;
        }
    }
    else if (pOam->stage == 1)
    {
        pOam->spawnX = pOam->xPosition;
        pOam->spawnY = pOam->yPosition;
        pOam->unk_A = 0;
        pOam->stage = 2;
    }
    else if (pOam->stage == 2)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer == CONVERT_SECONDS(1.f / 30))
        {
            pOam->unk_A++;
            pOam->timer = 0;
        }

        pOam->xPosition = pOam->spawnX + (((900 - pOam->spawnX) * pOam->unk_A) >> 12);
        pOam->yPosition = pOam->spawnY + (((pOam->unk_4 - pOam->spawnY) * pOam->unk_A) >> 11);

        if (pOam->xPosition > 320)
        {
            pOam->unk_A = 0;
            pOam->spawnX = pOam->xPosition;
            pOam->spawnY = pOam->yPosition;
            pOam->stage = 3;
        }
    }
}

 /**
 * @brief 931f8 | c4 | To document
 */
void IntroProcessDepthParticle(struct SpecialCutsceneOam* pOam)
{
    s32 divisor;
    s32 x;
    s32 y;

    pOam->unk_4 = pOam->unk_A;

    if (pOam->stage == 0)
    {
        pOam->spawnX = (pOam->xPosition - SCREEN_X_MIDDLE) * 100;
        pOam->spawnY = (pOam->yPosition - SCREEN_Y_MIDDLE) * 100;
        pOam->stage = 1;
    }
    else
    {
        if (pOam->unk_4 < 100)
        {
            if (pOam->unk_4 == 25)
                pOam->pOam = sOam_60ac18;
            else if (pOam->unk_4 == 50)
                pOam->pOam = sOam_60ac28;
            else if (pOam->unk_4 == 70)
                pOam->pOam = sOam_60ac38;

            divisor = -pOam->unk_4 + 100;
            x = pOam->spawnX / divisor;
            pOam->xPosition = x + SCREEN_X_MIDDLE;
            y = pOam->spawnY / divisor + SCREEN_Y_MIDDLE;
            pOam->yPosition = y;

            if (pOam->xPosition < -8 || pOam->xPosition > SCREEN_SIZE_X + 8 ||
                pOam->yPosition > SCREEN_SIZE_Y + 8 || pOam->yPosition < -8)
            {
                pOam->type = 0;
                pOam->isDrawn = FALSE;
            }
        }
        else
        {
            pOam->type = 0;
            pOam->isDrawn = FALSE;
        }
    }

    pOam->unk_A++;
}

 /**
 * @brief 932bc | 20 | To document
 */
void IntroProcessTimeAndDistanceOam(struct SpecialCutsceneOam* pOam)
{
    if (pOam->stage == 0 && pOam->currentAnimationFrame == 1)
    {
        SoundPlay(SOUND_1EE);
        pOam->stage = 1;
    }
}

 /**
 * @brief 932dc | 24 | To document
 */
void IntroProcessAsteroidsPopUp(struct SpecialCutsceneOam* pOam)
{
    if (pOam->stage == 0 && pOam->currentAnimationFrame == 1)
    {
        SoundPlay(SOUND_1EF);
        pOam->stage = 1;
    }
}

 /**
 * @brief 93300 | 34 | To document
 */
void unk_93300(struct SpecialCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->unk_A++;
        if (pOam->unk_A == pOam->unk_8)
        {
            pOam->isDrawn = TRUE;
            pOam->stage = 1;
            SoundPlay(SOUND_1F1);
        }
    }
}

 /**
 * @brief 93334 | 48 | To document
 */
void unk_93334(struct SpecialCutsceneOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->currentAnimationFrame == 1 && pOam->animationDurationCounter == 1)
        SoundPlay(SOUND_1F0);

    frame = &pOam->pOam[pOam->currentAnimationFrame];
    if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
    {
        pOam->type = 0;
        pOam->isDrawn = FALSE;
    }
}

 /**
 * @brief 9337c | 2c | To document
 */
void IntroOamProcessBigChangingNumber(struct SpecialCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->unk_A++;
        if (pOam->unk_A == pOam->unk_8)
        {
            pOam->isDrawn = TRUE;
            pOam->stage = 1;
        }
    }
}

 /**
 * @brief 933a8 | 4a0 | To document
 */
u8 TitleIntroSetupOam(u8 type, s16 xPosition, s16 yPosition, boolu8 descendingSearch)
{
    s8 slot;

    if (!descendingSearch)
    {
        for (slot = 0; slot < ARRAY_SIZE(CUTSCENE_DATA.oam); slot++)
        {
            if (CUTSCENE_DATA.oam[slot].type == 0)
                break;
        }

        if (slot >= ARRAY_SIZE(CUTSCENE_DATA.oam))
            return ARRAY_SIZE(CUTSCENE_DATA.oam);
    }
    else
    {
        for (slot = ARRAY_SIZE(CUTSCENE_DATA.oam) - 1; slot >= 0; slot--)
        {
            if (CUTSCENE_DATA.oam[slot].type == 0)
                break;
        }

        if (slot < 0)
            return ARRAY_SIZE(CUTSCENE_DATA.oam);
    }

    DMA3_FILL_32(0, &CUTSCENE_DATA.oam[slot], sizeof(struct SpecialCutsceneOam));

    CUTSCENE_DATA.oam[slot].xPosition = xPosition;
    CUTSCENE_DATA.oam[slot].yPosition = yPosition;
    CUTSCENE_DATA.oam[slot].type = type;
    CUTSCENE_DATA.oam[slot].isDrawn = TRUE;

    if (type == 1)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pFunction = unk_92d0c;
    }
    else if (type == 10)
    {
        CUTSCENE_DATA.oam[slot].spawnX = xPosition;
        CUTSCENE_DATA.oam[slot].spawnY = yPosition;
        CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1);
        CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_AFFINE;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60acd0;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessDriftingShip;
    }
    else if (type == 11)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60acd0;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessBslShipSpawning;
    }
    else if (type == 12)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -40;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60ad28;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessBslShipBack;
    }
    else if (type == 13)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -30;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60ad18;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessBslShipBack;
    }
    else if (type == 14)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -20;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60ad08;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessBslShipBack;
    }
    else if (type == 15)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -10;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60acf8;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessBslShipBack;
    }
    else if (type == 16)
    {
        CUTSCENE_DATA.oam[slot].pOam = sOam_60ac08;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessDepthParticle;
    }
    else if (type == 19)
    {
        CUTSCENE_DATA.oam[slot].pOam = sOam_65bb38;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessTimeAndDistanceOam;
    }
    else if (type == 20)
    {
        CUTSCENE_DATA.oam[slot].pOam = sOam_65bd00;
        CUTSCENE_DATA.oam[slot].pFunction = unk_9397c;
    }
    else if (type == 21)
    {
        CUTSCENE_DATA.oam[slot].pOam = sOam_65bd48;
        CUTSCENE_DATA.oam[slot].pFunction = unk_9397c;
    }
    else if (type == 22)
    {
        CUTSCENE_DATA.oam[slot].pOam = sOam_65bd60;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessAsteroidsPopUp;
    }
    else if (type == 23)
    {
        CUTSCENE_DATA.oam[slot].pOam = sOam_65be00;
        CUTSCENE_DATA.oam[slot].pFunction = unk_93334;
    }
    else if (type == 24)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sOam_65bf10;
        CUTSCENE_DATA.oam[slot].pFunction = IntroOamProcessBigChangingNumber;
    }
    else if (type == 25)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sOam_65c0d0;
        CUTSCENE_DATA.oam[slot].pFunction = unk_93300;
    }
    else if (type == 26)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sOam_65c128;
        CUTSCENE_DATA.oam[slot].pFunction = IntroOamProcessBigChangingNumber;
    }
    else if (type == 27)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sOam_65c180;
        CUTSCENE_DATA.oam[slot].pFunction = IntroOamProcessBigChangingNumber;
    }
    else if (type == 28)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sOam_65c1d8;
        CUTSCENE_DATA.oam[slot].pFunction = IntroOamProcessBigChangingNumber;
    }
    else if (type == 29)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sOam_65c230;
        CUTSCENE_DATA.oam[slot].pFunction = IntroOamProcessBigChangingNumber;
    }

    return slot;
}

 /**
 * @brief 93848 | 3c | To document
 */
void IntroSetupBigNumberOam(u8 type, s16 xPosition, s16 yPosition, s16 arg3)
{
    u8 slot;

    slot = TitleIntroSetupOam(type, xPosition, yPosition, FALSE);
    CUTSCENE_DATA.oam[slot].unk_8 = arg3;
}

 /**
 * @brief 93884 | 7c | To document
 */
void unk_93884(void)
{
    DMA3_COPY_32(gOamData, OAM_BASE, OAM_SIZE / sizeof(u32));

    WRITE_16(REG_BLDALPHA, C_16_2_8(gWrittenToBldalpha_Evb, gWrittenToBldalpha_Eva));
    WRITE_16(REG_BLDY, gWrittenToBldy);

    WRITE_16(REG_BG2HOFS, gBg2XPosition);
    WRITE_16(REG_BG2VOFS, gBg2YPosition);
    WRITE_16(REG_BG3HOFS, gBg3XPosition);
    WRITE_16(REG_BG3VOFS, gBg3YPosition);
}

 /**
 * @brief 93900 | 7c | To document
 */
void TitleIntroShipAlertAndDraftingVBlank(void)
{
    DMA3_COPY_32(gOamData, OAM_BASE, OAM_SIZE / sizeof(u32));

    WRITE_16(REG_BLDALPHA, C_16_2_8(gWrittenToBldalpha_Evb, gWrittenToBldalpha_Eva));
    WRITE_16(REG_BLDY, gWrittenToBldy);

    WRITE_16(REG_BG2HOFS, gBg2XPosition);
    WRITE_16(REG_BG2VOFS, gBg2YPosition);
    WRITE_16(REG_BG3HOFS, gBg3XPosition);
    WRITE_16(REG_BG3VOFS, gBg3YPosition);
}

 /**
 * @brief 9397c | 4 | To document
 */
void unk_9397c(struct SpecialCutsceneOam* pOam)
{
    return;
}

 /**
 * @brief 93980 | 240 | To document
 */
void IntroSpaceViewInit(void)
{
    u16 i;

    WRITE_16(REG_IME, FALSE);
    WRITE_16(REG_DISPSTAT, READ_16(REG_DISPSTAT) & ~DSTAT_IF_HBLANK);
    WRITE_16(REG_IE, READ_16(REG_IE) & ~IF_HBLANK);
    WRITE_16(REG_IME, TRUE);

    CallbackSetVBlank(SpecialCutsceneInitVBlank);

    DoSoundAction(SOUND_ACTION_DISABLE_STEREO);
    StopAllMusicAndSounds();

    DMA3_FILL_32(0, &gNonGameplayRam, sizeof(gNonGameplayRam));

    LZ77UncompVram(sTitleIntroBslObjGfx, VRAM_OBJ);

    DMA3_COPY_32(sIntroSamusDriftingIntoAsteroidsObjPal, PALRAM_OBJ, 16 * PAL_ROW_SIZE / sizeof(u32));

    LZ77UncompVram(sIntroBslSpaceBgGfx, VRAM_BASE);
    LZ77UncompWram(sIntroBslTilemap, EWRAM_BASE + 0x10000);

    DMA3_COPY_32(EWRAM_BASE + 0x10000, VRAM_BASE + 0xE800, 0x800 / sizeof(u32));
    DMA3_FILL_16(0x1FF, VRAM_BASE + 0xF000, 0x800);

    LZ77UncompVram(sIntroSpaceTilemap, VRAM_BASE + 0xF800);

    DMA3_COPY_32(sIntroBslSpaceBgPal, PALRAM_BASE + 0x100, 8 * PAL_ROW_SIZE / sizeof(u32));

    SET_BACKDROP_COLOR(COLOR_BLACK);

    LZ77UncompVram(sIntroSamusShipFlyingTextTilemap, VRAM_BASE + 0xE000);

    WRITE_16(REG_BG0HOFS, 0);
    WRITE_16(REG_BG0VOFS, 0);
    WRITE_16(REG_BG1HOFS, 0);
    WRITE_16(REG_BG1VOFS, 0);
    WRITE_16(REG_BG2HOFS, 0);
    WRITE_16(REG_BG2VOFS, 0);
    WRITE_16(REG_BG3HOFS, 0);
    WRITE_16(REG_BG3VOFS, 0);

    gBg1XPosition = 0;
    gBg1YPosition = 0;
    gBg2XPosition = 0;
    gBg2YPosition = 0;
    gBg3XPosition = 0;
    gBg3YPosition = 0;

    WRITE_16(REG_BG0CNT, CREATE_BGCNT(2, 28, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG2CNT, CREATE_BGCNT(0, 29, BGCNT_LOW_MID_PRIORITY, BGCNT_SIZE_512x256));
    WRITE_16(REG_BG3CNT, CREATE_BGCNT(0, 31, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256));

    IntroSpaceViewSetupOam(1, 0, 0, TRUE);
    IntroSpaceViewSetupOam(2, -240, -110, TRUE);

    for (i = 0; i < 10; i++)
        IntroSpaceViewSetupOam(5, SpecialCutsceneGetRandomNumber(), SpecialCutsceneGetRandomNumber(), TRUE);

    SpecialCutsceneProcessOam();
    SpecialCutsceneDrawAllOam();

    CUTSCENE_DATA.pText = sCutsceneTextNone;

    DMA3_FILL_32(0, VRAM_BASE + 0xD000, (VRAM_SIZE / 6) / sizeof(u32));

    WRITE_16(REG_DISPCNT, DCNT_BG2 | DCNT_BG3 | DCNT_OBJ);

    CallbackSetVBlank(IntroSpaceViewVBlank);

    PlayMusic(MUSIC_60, 15);
}

 /**
 * @brief 93bc0 | 38c | To document
 */
boolu32 IntroSpaceViewPartProcess(void)
{
    boolu32 finished;
    s16 x;
    s16 y;

    finished = FALSE;

    APPLY_DELTA_TIME_INC(CUTSCENE_DATA.timer);

    switch (CUTSCENE_DATA.subStage)
    {
        case 0:
            if (gWrittenToBldy)
            {
                gWrittenToBldy--;
            }
            else
            {
                CUTSCENE_DATA.timer = 0;
                CUTSCENE_DATA.subStage = 1;
            }

            if (SpecialCutsceneGetRandomNumber() < 64 && CUTSCENE_DATA.numberOfProcessedOam < 14)
            {
                x = SpecialCutsceneGetRandomNumber();
                y = SpecialCutsceneGetRandomNumber();
                IntroSpaceViewSetupOam(5, x, y, TRUE);
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 1:
            if (CUTSCENE_DATA.timer == CONVERT_SECONDS(.5f))
            {
                CUTSCENE_DATA.timer = 0;
                IntroSpaceViewSetupOam(4, SCREEN_X_MIDDLE, 74, FALSE);
                CUTSCENE_DATA.subStage = 2;
            }

            if (SpecialCutsceneGetRandomNumber() < 128 && CUTSCENE_DATA.numberOfProcessedOam < 12)
            {
                y = SpecialCutsceneGetRandomNumber();
                IntroSpaceViewSetupOam(5, 0, y, TRUE);
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 2:
            if (CUTSCENE_DATA.timer == CONVERT_SECONDS(8))
            {
                CUTSCENE_DATA.timer = 0;
                CUTSCENE_DATA.subStage = 3;
            }

            if (SpecialCutsceneGetRandomNumber() < 128 && CUTSCENE_DATA.numberOfProcessedOam < 12)
            {
                y = SpecialCutsceneGetRandomNumber();
                IntroSpaceViewSetupOam(5, 0, y, TRUE);
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 3:
            if (CUTSCENE_DATA.timer == CONVERT_SECONDS(.5f))
            {
                SoundPlay(SOUND_1E9);
            }
            else if (CUTSCENE_DATA.timer == CONVERT_SECONDS(17.5f))
            {
                CUTSCENE_DATA.timer = 0;
                CUTSCENE_DATA.subStage = 5;
            }

            if (SpecialCutsceneGetRandomNumber() < 128 && CUTSCENE_DATA.numberOfProcessedOam < 12)
            {
                y = SpecialCutsceneGetRandomNumber();
                IntroSpaceViewSetupOam(5, 0, y, TRUE);
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 4:
            if (gWrittenToBldy < BLDY_MAX_VALUE)
            {
                if (!gWrittenToBldy)
                    ApplyMusicSoundFading(sMusicTrackDataRom[sSoundDataEntries[SOUND_1EB].trackGroupNumber].pTrack, 10);

                gWrittenToBldy += 2;
            }
            else
            {
                finished = TRUE;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 5:
            if (CUTSCENE_DATA.timer <= 5 * DELTA_TIME)
            {
                LZ77UncompVram(sIntroSamusSittingBgGfxPointers[CUTSCENE_DATA.timer - 1], VRAM_BASE + 0x8000 + (CUTSCENE_DATA.timer - 1) * 0x1000);
            }
            else if (CUTSCENE_DATA.timer == 6 * DELTA_TIME)
            {
                LZ77UncompVram(sTitleIntroSamusSittingTilemap, VRAM_BASE + 0xE000);
                DMA3_COPY_32(sTitleIntroSamusSittingBgPal, PALRAM_BASE, 8 * PAL_ROW_SIZE / sizeof(u32));
                gWrittenToBldalpha_Eva = 0;
                gWrittenToBldalpha_Evb = BLDALPHA_MAX_VALUE;
                WRITE_16(REG_BG1HOFS, 0);
                WRITE_16(REG_BG1VOFS, 0);
                WRITE_16(REG_BG1CNT, CREATE_BGCNT(2, 28, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256));
            }
            else if (CUTSCENE_DATA.timer == 7 * DELTA_TIME)
            {
                WRITE_16(REG_BLDCNT, BLDCNT_BG1_FIRST_TARGET_PIXEL | BLDCNT_ALPHA_BLENDING_EFFECT | BLDCNT_BG2_SECOND_TARGET_PIXEL
                         | BLDCNT_BG3_SECOND_TARGET_PIXEL | BLDCNT_OBJ_SECOND_TARGET_PIXEL | BLDCNT_BACKDROP_SECOND_TARGET_PIXEL);
                WRITE_16(REG_DISPCNT, READ_16(REG_DISPCNT) | DCNT_BG1);
                CUTSCENE_DATA.timer = 0;
                CUTSCENE_DATA.subStage = 6;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 6:
            if (CUTSCENE_DATA.timer == CONVERT_SECONDS(1.f / 15))
            {
                CUTSCENE_DATA.timer = 0;

                if (gWrittenToBldalpha_Eva < BLDALPHA_MAX_VALUE)
                {
                    if (!gWrittenToBldalpha_Eva)
                    {
                        ApplyMusicSoundFading(sMusicTrackDataRom[sSoundDataEntries[SOUND_1E9].trackGroupNumber].pTrack, 60);
                        ApplyMusicSoundFading(sMusicTrackDataRom[sSoundDataEntries[SOUND_1EA].trackGroupNumber].pTrack, 60);
                        PlayFadingSound(SOUND_1EB, 60);
                    }

                    gWrittenToBldalpha_Eva++;
                    gWrittenToBldalpha_Evb--;
                }
                else
                {
                    DMA3_FILL_32(0, &CUTSCENE_DATA.oam, sizeof(CUTSCENE_DATA.oam));
                    CUTSCENE_DATA.subStage = 7;
                    gWrittenToBldy = 0;
                }
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 7:
            if (CUTSCENE_DATA.timer == CONVERT_SECONDS(2.5f))
            {
                CUTSCENE_DATA.timer = 0;
                CUTSCENE_DATA.subStage = 4;
                WRITE_16(REG_BLDCNT, BLDCNT_BRIGHTNESS_DECREASE_EFFECT | BLDCNT_SCREEN_FIRST_TARGET);
            }
            break;
    }

    IntroProcessText();

    return finished;
}

 /**
 * @brief 93F4C | 1c8 | To document
 */
void IntroFlyingViewInit(void)
{
    WRITE_16(REG_IME, FALSE);
    WRITE_16(REG_DISPSTAT, READ_16(REG_DISPSTAT) & ~DSTAT_IF_HBLANK);
    WRITE_16(REG_IE, READ_16(REG_IE) & ~IF_HBLANK);
    WRITE_16(REG_IME, TRUE);

    CallbackSetVBlank(SpecialCutsceneInitVBlank);

    DMA3_FILL_32(0, &CUTSCENE_DATA.oam, sizeof(CUTSCENE_DATA.oam));

    LZ77UncompVram(sTitleIntroBslObjGfx, VRAM_OBJ);

    DMA3_COPY_32(sIntroSamusDriftingIntoAsteroidsObjPal, PALRAM_OBJ, 16 * PAL_ROW_SIZE / sizeof(u32));

    LZ77UncompVram(sTitleScreenSpaceBackgroundGfx, VRAM_BASE);
    LZ77UncompVram(sTitleScreenSpaceBackgroundTilemap, VRAM_BASE + 0xF800);
    LZ77UncompVram(sIntroSamusShipFlyingTextTilemap, VRAM_BASE + 0xE000);

    DMA3_COPY_32(sIntroSamusDriftingIntoAsteroidsBgPal, PALRAM_BASE, 16 * PAL_ROW_SIZE / sizeof(u32));
    DMA3_COPY_32(sPal_598a8c, PALRAM_BASE + 15 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));

    SET_BACKDROP_COLOR(COLOR_BLACK);

    WRITE_16(REG_BG0HOFS, 0);
    WRITE_16(REG_BG0VOFS, 0);
    WRITE_16(REG_BG1HOFS, 0);
    WRITE_16(REG_BG1VOFS, 0);
    WRITE_16(REG_BG2HOFS, 0);
    WRITE_16(REG_BG2VOFS, 0);
    WRITE_16(REG_BG3HOFS, 0);
    WRITE_16(REG_BG3VOFS, 0);

    gBg1XPosition = 0;
    gBg1YPosition = 0;
    gBg2XPosition = 0;
    gBg2YPosition = 0;
    gBg3XPosition = 0;
    gBg3YPosition = 0;

    WRITE_16(REG_BG0CNT, CREATE_BGCNT(2, 28, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG3CNT, CREATE_BGCNT(0, 31, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256));

    IntroSpaceViewSetupOam(10, 145, 140, 0);
    IntroSpaceViewSetupOam(11, 140, 80, 0);

    SpecialCutsceneProcessOam();
    SpecialCutsceneDrawAllOam();

    CUTSCENE_DATA.pText = sCutsceneTextNone;

    DMA3_FILL_32(0, VRAM_BASE + 0xD000, (VRAM_SIZE / 6) / sizeof(u32));

    WRITE_16(REG_DISPCNT, DCNT_BG0 | DCNT_BG3 | DCNT_OBJ);

    CallbackSetVBlank(IntroSpaceViewVBlank);
}

 /**
 * @brief 94114 | f0 | To document
 */
boolu32 IntroFlyingViewProcess(void)
{
    boolu32 finished;

    finished = FALSE;

    APPLY_DELTA_TIME_INC(CUTSCENE_DATA.timer);

    switch (CUTSCENE_DATA.subStage)
    {
        case 0:
            if (gWrittenToBldy)
            {
                if (gWrittenToBldy == BLDY_MAX_VALUE)
                {
                    PlayFadingSound(SOUND_1EC, 0);
                    PlayFadingSound(SOUND_1ED, 0);
                }

                gWrittenToBldy -= 2;
            }
            else
            {
                CUTSCENE_DATA.timer = 0;
                CUTSCENE_DATA.subStage = 1;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 1:
            if (SpecialCutsceneGetRandomNumber() < 128 && CUTSCENE_DATA.numberOfProcessedOam < 10)
                IntroSpaceViewSetupOam(16, SpecialCutsceneGetRandomNumber(), SpecialCutsceneGetRandomNumber(), 0);

            if (CUTSCENE_DATA.timer == CONVERT_SECONDS(5))
            {
                CUTSCENE_DATA.timer = 0;
                finished = TRUE;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 2:
            if (gWrittenToBldy < BLDY_MAX_VALUE)
                gWrittenToBldy++;
            else
                finished = TRUE;

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;
    }

    IntroProcessText();

    return finished;
}

 /**
 * @brief 94204 | 124 | To document
 */
boolu32 IntroSpaceView(void)
{
    boolu32 finished;

    finished = FALSE;

    switch (CUTSCENE_DATA.stage)
    {
        case 0:
            IntroSpaceViewInit();
            CUTSCENE_DATA.stage = 1;
            break;

        case 1:
            SpecialCutsceneFadeIn();
            if (!gWrittenToBldy)
                CUTSCENE_DATA.stage = 2;

            break;

        case 2:
            if (IntroSpaceViewPartProcess())
            {
                CUTSCENE_DATA.subStage = 0;
                CUTSCENE_DATA.unk_213 = 0;
                CUTSCENE_DATA.stage = 3;
            }
            break;

        case 3:
            if (gWrittenToBldy < BLDY_MAX_VALUE)
                gWrittenToBldy++;
            else
                CUTSCENE_DATA.stage = 4;

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            /* fallthrough */
        case 4:
            IntroFlyingViewInit();
            CUTSCENE_DATA.stage = 6;
            break;

        case 5:
            CUTSCENE_DATA.stage = 6;
            break;

        case 6:
            if (IntroFlyingViewProcess())
            {
                CUTSCENE_DATA.subStage = 0;
                CUTSCENE_DATA.unk_213 = 0;
                CUTSCENE_DATA.stage = 0;
                finished = TRUE;
            }
            break;

        case 7:
            if (gWrittenToBldy < BLDY_MAX_VALUE)
            {
                gWrittenToBldy++;
            }
            else
            {
                CUTSCENE_DATA.stage = 0;
                finished = TRUE;
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;
    }

    return finished;
}

 /**
 * @brief 94328 | 28 | To document
 */
void IntroProcessSpaceViewScrolling(struct SpecialCutsceneOam* pOam)
{
    APPLY_DELTA_TIME_INC(pOam->animationDurationCounter);
    if (pOam->animationDurationCounter == CONVERT_SECONDS(.5f))
    {
        pOam->animationDurationCounter = 0;
        gBg3XPosition--;
    }
}

 /**
 * @brief 94350 | 23c | To document
 */
void IntroProcessBslShipSideways(struct SpecialCutsceneOam* pOam)
{
    s32 cos;
    s32 sin;

    s32 tmp;
    s32 tmp2;

    pOam->unk_4 = pOam->xPosition;

    if (pOam->stage == 0)
    {
        pOam->spawnX = pOam->xPosition;
        pOam->spawnY = pOam->yPosition;

        if (CUTSCENE_DATA.subStage == 3)
            pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->unk_A++;
        if (pOam->unk_A == 780)
            IntroSpaceViewSetupOam(3, 260, 110, FALSE);

        pOam->xPosition = (((60 - pOam->spawnX) * 2 * pOam->unk_A) >> 11) + pOam->spawnX;
        pOam->yPosition = (((10 - pOam->spawnY) * 2 * pOam->unk_A) >> 11) + pOam->spawnY;

        if (pOam->xPosition > 29)
        {
            pOam->unk_A = 0;
            pOam->spawnX = pOam->xPosition;
            pOam->spawnY = pOam->yPosition;
            pOam->stage = 2;
        }
    }
    else if (pOam->stage == 2)
    {
        pOam->unk_A++;
        if (pOam->unk_A == 1)
        {
            pOam->unk_A = 0;
            pOam->spawnY = 4;
            pOam->unk_4 = pOam->xPosition;
            pOam->unk_8 = pOam->yPosition;
            pOam->timer = 0;
            pOam->stage = 3;
        }
    }
    else if (pOam->stage == 3)
    {
        cos = pOam->spawnX * COS(pOam->timer);
        sin = pOam->spawnY * SIN(pOam->timer);
        tmp = cos * SIN(0) + sin * COS(0);
        tmp2 = 2; // Needed for matching asm
        pOam->xPosition = (pOam->unk_A >> tmp2) + pOam->spawnX;
        pOam->yPosition = (tmp >> 16) + pOam->unk_8;

        APPLY_DELTA_TIME_INC(pOam->timer);

        pOam->unk_A++;
        if (pOam->unk_A != 60)
        {
            if (pOam->unk_A == 30000)
            {
                pOam->unk_A = 0;
                pOam->stage = 4;
            }
        }
    }
    else if (pOam->stage == 4)
    {
        pOam->stage = 5;
        pOam->spawnX = pOam->xPosition;
        pOam->spawnY = pOam->yPosition;
    }
    else if (pOam->stage == 5)
    {
        pOam->unk_A++;
        pOam->xPosition = (((520 - pOam->spawnX) * pOam->unk_A) >> 10) + pOam->spawnX;
        pOam->yPosition = (((100 - pOam->spawnY) * pOam->unk_A) >> 10) + pOam->spawnY;

        if (pOam->xPosition >= 520)
        {
            pOam->unk_A = 0;
            pOam->spawnX = pOam->xPosition;
            pOam->spawnY = pOam->yPosition;
            pOam->stage = 6;
        }
    }

    gBg2XPosition = pOam->xPosition;
    gBg2YPosition = pOam->yPosition;

    if (pOam->xPosition >= -SCREEN_X_MIDDLE)
    {
        pOam->currentAnimationFrame += pOam->xPosition - pOam->unk_4;

        if (pOam->palette == 0)
        {
            if (pOam->currentAnimationFrame > 7)
            {
                pOam->currentAnimationFrame -= 8;
                tmp2 = pOam->animationDurationCounter * 2;
                Dma3Transfer16_Unused(EWRAM_BASE + 0x10800 + tmp2, VRAM_BASE + 0xF000 + tmp2, 1, 20);

                pOam->animationDurationCounter++;
                if (pOam->animationDurationCounter == 32)
                {
                    pOam->animationDurationCounter = 0;
                    pOam->palette = 1;
                }
            }
        }
        else if (pOam->palette == 1 && pOam->currentAnimationFrame > 7)
        {
            pOam->currentAnimationFrame -= 8;
            pOam->animationDurationCounter++;
            if (pOam->animationDurationCounter == 32)
            {
                pOam->animationDurationCounter = 0;
                pOam->palette = 10;
            }
        }
    }
}

 /**
 * @brief 9458c | 14c | To document
 */
void IntroProcessSamusShipEntering(struct SpecialCutsceneOam* pOam)
{
    s32 rotation;
    s32 cos;
    s32 sin;
    s32 x;
    s32 y;

    rotation = 0;

    if (pOam->stage == 0)
    {
        pOam->spawnX = 100;
        pOam->spawnY = 30;
        pOam->unk_4 = pOam->xPosition;
        pOam->unk_8 = pOam->yPosition - 30;
        pOam->timer = CONVERT_SECONDS(1.07f);
        pOam->stage = 1;
        SoundPlay(SOUND_1EA);
    }
    else if (pOam->stage == 1)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        pOam->scaling -= Q_8_8(1.f / 128);
        if (pOam->timer == CONVERT_SECONDS(2.14f))
        {
            pOam->stage = 2;
            pOam->scaling = Q_8_8(1);
        }
    }
    else if (pOam->stage == 2)
    {
        pOam->spawnX = 0;
        pOam->spawnY = 8;
        pOam->unk_4 = pOam->xPosition;
        pOam->unk_8 = pOam->yPosition;
        pOam->timer = CONVERT_SECONDS(2.14f);
        pOam->stage = 3;
    }
    else if (pOam->stage == 3)
    {
        pOam->timer += 2 * DELTA_TIME;
        if (pOam->timer == CONVERT_SECONDS(3.21f))
            pOam->stage = 4;
    }
    else if (pOam->stage == 4)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        pOam->unk_A++;
        if (pOam->unk_A == 8)
        {
            pOam->unk_A = 0;
            pOam->unk_4 -= 1;
        }
    }
    else if (pOam->stage == 5)
    {
        pOam->spawnX = 280 - pOam->xPosition;
        pOam->spawnY = 60;
        pOam->unk_4 = pOam->xPosition + pOam->spawnX;
        pOam->unk_8 = pOam->yPosition;
        pOam->timer = CONVERT_SECONDS(2.14f);
        pOam->stage = 6;
    }
    else if (pOam->stage == 6)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer == 0)
        {
            pOam->type = 0;
            pOam->isDrawn = FALSE;
        }
    }

    cos = pOam->spawnX * COS(pOam->timer);
    sin = pOam->spawnY * SIN(pOam->timer);

    x = cos * COS(rotation) - sin * SIN(0);
    y = cos * SIN(0) + sin * COS(rotation);

    pOam->xPosition = (x >> 16) + pOam->unk_4;
    pOam->yPosition = (y >> 16) + pOam->unk_8;
}

 /**
 * @brief 946d8 | 2c | To document
 */
void IntroProcessSplashText(struct SpecialCutsceneOam* pOam)
{
    const struct FrameData* frame;

    frame = &pOam->pOam[pOam->currentAnimationFrame];
    if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
    {
        pOam->type = 0;
        pOam->isDrawn = 0;
    }
}

 /**
 * @brief 94704 | b4 | To document
 */
void IntroProcessSpaceViewParticle(struct SpecialCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->unk_8 = MOD_AND(SpecialCutsceneGetRandomNumber(), 8) + 1;
        pOam->unk_4 = MOD_AND(SpecialCutsceneGetRandomNumber(), 4);
        pOam->pOam = sArray_79c394[pOam->unk_4];
        pOam->spawnX = pOam->xPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->unk_A++;
        pOam->xPosition = ((pOam->unk_8 * pOam->unk_A) >> 4) + pOam->spawnX;

        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer == 8)
        {
            pOam->timer = 0;

            if (pOam->unk_4 < 5)
                pOam->unk_4++;
            else
                pOam->unk_4 = 0;

            pOam->pOam = sArray_79c394[pOam->unk_4];
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
        }
    }

    if (pOam->xPosition >= SCREEN_SIZE_X || pOam->yPosition >= SCREEN_SIZE_Y)
    {
        pOam->type = 0;
        pOam->isDrawn = FALSE;
    }
}

 /**
 * @brief 947b8 | 40 | To document
 */
void IntroProcessIdleShipBackview(struct SpecialCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->unk_A = 0;
        pOam->spawnX = pOam->xPosition;
        pOam->spawnY = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        pOam->yPosition = (SIN(pOam->timer) >> 5) + pOam->spawnY;
    }
}

 /**
 * @brief 947f8 | 64 | To document
 */
void IntroProcessBslShipSpawning_2(struct SpecialCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        IntroSpaceViewSetupOam(12, pOam->xPosition + 122, pOam->yPosition, FALSE);
        IntroSpaceViewSetupOam(13, pOam->xPosition + 50, pOam->yPosition + 1, FALSE);
        IntroSpaceViewSetupOam(14, pOam->xPosition + 36, pOam->yPosition, FALSE);
        IntroSpaceViewSetupOam(15, pOam->xPosition, pOam->yPosition, FALSE);

        pOam->type = 0;
    }
}

 /**
 * @brief 9485c | d8 | To document
 */
void IntroProcessBslShipBackview(struct SpecialCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer == ONE_THIRD_SECOND)
        {
            pOam->spawnX++;
            pOam->timer = 0;

            if (pOam->unk_A == 4)
                pOam->unk_A = 0;

            if (pOam->unk_A < 2)
                pOam->yPosition++;
            else if (pOam->unk_A < 4)
                pOam->yPosition--;

            if (pOam->spawnX == 300)
            {
                pOam->stage = 1;
                pOam->timer = 0;
            }

            pOam->unk_A++;
        }
    }
    else if (pOam->stage == 1)
    {
        pOam->spawnX = pOam->xPosition;
        pOam->spawnY = pOam->yPosition;
        pOam->unk_A = 0;
        pOam->stage = 2;
    }
    else if (pOam->stage == 2)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer == CONVERT_SECONDS(1.f / 30))
        {
            pOam->unk_A++;
            pOam->timer = 0;
        }

        pOam->xPosition = pOam->spawnX + (((900 - pOam->spawnX) * pOam->unk_A) >> 12);
        pOam->yPosition = pOam->spawnY + (((pOam->unk_4 - pOam->spawnY) * pOam->unk_A) >> 11);

        if (pOam->xPosition > 320)
        {
            pOam->unk_A = 0;
            pOam->spawnX = pOam->xPosition;
            pOam->spawnY = pOam->yPosition;
            pOam->stage = 3;
        }
    }
}

 /**
 * @brief 94934 | c4 | To document
 */
void IntroProcessIdleDepthParticle(struct SpecialCutsceneOam* pOam)
{
    s32 divisor;
    s32 x;
    s32 y;

    pOam->unk_4 = pOam->unk_A;

    if (pOam->stage == 0)
    {
        pOam->spawnX = (pOam->xPosition - SCREEN_X_MIDDLE) * 100;
        pOam->spawnY = (pOam->yPosition - SCREEN_Y_MIDDLE) * 100;
        pOam->stage = 1;
    }
    else
    {
        if (pOam->unk_4 < 100)
        {
            if (pOam->unk_4 == 25)
                pOam->pOam = sOam_60ac18;
            else if (pOam->unk_4 == 50)
                pOam->pOam = sOam_60ac28;
            else if (pOam->unk_4 == 70)
                pOam->pOam = sOam_60ac38;

            divisor = -pOam->unk_4 + 100;
            x = pOam->spawnX / divisor;
            pOam->xPosition = x + SCREEN_X_MIDDLE;
            y = pOam->spawnY / divisor + SCREEN_Y_MIDDLE;
            pOam->yPosition = y;

            if (pOam->xPosition < -8 || pOam->xPosition > SCREEN_SIZE_X + 8 ||
                pOam->yPosition > SCREEN_SIZE_Y + 8 || pOam->yPosition < -8)
            {
                pOam->type = 0;
                pOam->isDrawn = FALSE;
            }
        }
        else
        {
            pOam->type = 0;
            pOam->isDrawn = FALSE;
        }
    }

    pOam->unk_A++;
}

 /**
 * @brief 949f8 | 3f4 | To document
 */
u8 IntroSpaceViewSetupOam(u8 type, s16 xPosition, s16 yPosition, boolu8 descendingSearch)
{
    s8 slot;

    if (!descendingSearch)
    {
        for (slot = 0; slot < ARRAY_SIZE(CUTSCENE_DATA.oam); slot++)
        {
            if (CUTSCENE_DATA.oam[slot].type == 0)
                break;
        }

        if (slot >= ARRAY_SIZE(CUTSCENE_DATA.oam))
            return ARRAY_SIZE(CUTSCENE_DATA.oam);
    }
    else
    {
        for (slot = ARRAY_SIZE(CUTSCENE_DATA.oam) - 1; slot >= 0; slot--)
        {
            if (CUTSCENE_DATA.oam[slot].type == 0)
                break;
        }

        if (slot < 0)
            return ARRAY_SIZE(CUTSCENE_DATA.oam);
    }

    DMA3_FILL_32(0, &CUTSCENE_DATA.oam[slot], sizeof(struct SpecialCutsceneOam));

    CUTSCENE_DATA.oam[slot].xPosition = xPosition;
    CUTSCENE_DATA.oam[slot].yPosition = yPosition;
    CUTSCENE_DATA.oam[slot].type = type;
    CUTSCENE_DATA.oam[slot].isDrawn = TRUE;

    if (type == 1)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessSpaceViewScrolling;
    }
    else if (type == 2)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessBslShipSideways;
    }
    else if (type == 3)
    {
        CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1.5f);
        CUTSCENE_DATA.oam[slot].priority = 1;
        CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_DOUBLE_SIZED;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60ac98;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessSamusShipEntering;
    }
    else if (type == 4)
    {
        CUTSCENE_DATA.oam[slot].pOam = sOam_60af10;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessSplashText;
    }
    else if (type == 5)
    {
        CUTSCENE_DATA.oam[slot].priority = 3;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60ac38;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessSpaceViewParticle;
    }
    else if (type == 10)
    {
        CUTSCENE_DATA.oam[slot].spawnX = xPosition;
        CUTSCENE_DATA.oam[slot].spawnY = yPosition;
        CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1);
        CUTSCENE_DATA.oam[slot].priority = 1;
        CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_AFFINE;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60acd0;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessIdleShipBackview;
    }
    else if (type == 11)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60acd0;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessBslShipSpawning_2;
    }
    else if (type == 12)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -40;
        CUTSCENE_DATA.oam[slot].priority = 1;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60ad28;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessBslShipBackview;
    }
    else if (type == 13)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -30;
        CUTSCENE_DATA.oam[slot].priority = 1;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60ad18;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessBslShipBackview;
    }
    else if (type == 14)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -20;
        CUTSCENE_DATA.oam[slot].priority = 1;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60ad08;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessBslShipBackview;
    }
    else if (type == 15)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -10;
        CUTSCENE_DATA.oam[slot].priority = 1;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60acf8;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessBslShipBackview;
    }
    else if (type == 16)
    {
        CUTSCENE_DATA.oam[slot].priority = 2;
        CUTSCENE_DATA.oam[slot].pOam = sOam_60ac08;
        CUTSCENE_DATA.oam[slot].pFunction = IntroProcessIdleDepthParticle;
    }

    return slot;
}

 /**
 * @brief 94dec | 94 | To document
 */
void IntroSpaceViewVBlank(void)
{
    DMA3_COPY_32(gOamData, OAM_BASE, OAM_SIZE / sizeof(u32));

    WRITE_16(REG_BLDALPHA, C_16_2_8(gWrittenToBldalpha_Evb, gWrittenToBldalpha_Eva));
    WRITE_16(REG_BLDY, gWrittenToBldy);

    WRITE_16(REG_BG1HOFS, gBg1XPosition);
    WRITE_16(REG_BG1VOFS, gBg1YPosition);
    WRITE_16(REG_BG2HOFS, gBg2XPosition);
    WRITE_16(REG_BG2VOFS, gBg2YPosition);
    WRITE_16(REG_BG3HOFS, gBg3XPosition);
    WRITE_16(REG_BG3VOFS, gBg3YPosition);
}

 /**
 * @brief 94e80 | 4 | To document
 */
void unk_94e80(void)
{
    return;
}
