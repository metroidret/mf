#include "title_intro.h"
#include "new_file_intro.h"
#include "globals.h"

#include "constants/title_intro.h"

#include "cutscenes/special_cutscene.h"

#include "data/audio.h"
#include "data/generic_data.h"
#include "data/cutscene_data.h"
#include "data/sprite_data.h"

/**
 * @brief 9209c | 1a0 | Unused intro setup function
 *
 */
void TitleIntroInit_Unused(void)
{
    u16 i;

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

    DMA3_COPY_32(sTitleIntroSamusSittingBgPal, PALRAM_BASE, PAL_SIZE / sizeof(u32));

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

    gWrittenToBldalpha_Eva = gWrittenToBldalpha_Evb = 0;
    gWrittenToBldalpha_Evb = BLDALPHA_MAX_VALUE;

    WRITE_16(REG_BLDALPHA, C_16_2_8(gWrittenToBldalpha_Evb, gWrittenToBldalpha_Eva));

    SpecialCutsceneProcessOam();
    SpecialCutsceneDrawAllOam();

    CUTSCENE_DATA.pText = sCutsceneTextNone;

    DMA3_FILL_32(0, VRAM_BASE + 0xD000, (VRAM_SIZE / 6) / sizeof(u32));

    WRITE_16(REG_DISPCNT, DCNT_BG0 | DCNT_BG1 | DCNT_OBJ);

    CallbackSetVBlank(TitleIntroVBlank_Unused);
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

    DMA3_COPY_32(sTitleIntroCollisionWarningObjPal, PALRAM_OBJ, PAL_SIZE / sizeof(u32));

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

    TitleIntroSetupOam(TITLE_INTRO_OAM_TYPE_TIME_AND_DISTANCE, 96, 128, FALSE);
    TitleIntroSetupOam(TITLE_INTRO_OAM_TYPE_MOVING_GRID_LINES, 128, 96, FALSE);
    TitleIntroSetupOam(TITLE_INTRO_OAM_TYPE_BSL_SAMUS_SHIPS_AND_WARNING_TEXT, 128, 128, FALSE);
    TitleIntroSetupOam(TITLE_INTRO_OAM_TYPE_ASTERIODS_POP_UP, 200, 38, FALSE);
    TitleIntroSetupOam(TITLE_INTRO_OAM_TYPE_SCROLLING_TEXT_STARTING, 210, 88, FALSE);

    TitleIntroSetupDigitsOrScrollingTextOam(TITLE_INTRO_OAM_TYPE_SCROLLING_TEXT_RUNNING, 210, 88, 210);
    TitleIntroSetupDigitsOrScrollingTextOam(TITLE_INTRO_OAM_TYPE_DISTANCE_DIGITS_ONES_AND_FRACTIONALS, 67, 151, 200);
    TitleIntroSetupDigitsOrScrollingTextOam(TITLE_INTRO_OAM_TYPE_DISTANCE_DIGITS_TENS, 44, 152, 200);
    TitleIntroSetupDigitsOrScrollingTextOam(TITLE_INTRO_OAM_TYPE_DISTANCE_DIGITS_HUNDREDS, 37, 152, 200);
    TitleIntroSetupDigitsOrScrollingTextOam(TITLE_INTRO_OAM_TYPE_TIMER_DIGITS_ONES, 69, 125, 200);
    TitleIntroSetupDigitsOrScrollingTextOam(TITLE_INTRO_OAM_TYPE_TIMER_DIGITS_TENS, 62, 125, 200);

    SpecialCutsceneProcessOam();
    SpecialCutsceneDrawAllOam();

    CUTSCENE_DATA.pText = sCutsceneTextNone;

    DMA3_FILL_32(0, VRAM_BASE + 0xD000, (VRAM_SIZE / 6) / sizeof(u32));

    WRITE_16(REG_DISPCNT, DCNT_BG0 | DCNT_BG1 | DCNT_OBJ);

    CallbackSetVBlank(TitleIntroShipAlertAndDriftingVBlank);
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

    DMA3_COPY_32(sIntroSamusDriftingIntoAsteroidsObjPal, PALRAM_OBJ, PAL_SIZE / sizeof(u32));

    LZ77UncompVram(sTitleScreenSpaceBackgroundGfx, VRAM_BASE);
    LZ77UncompVram(sTitleScreenSpaceBackgroundTilemap, VRAM_BASE + 0xF800);
    LZ77UncompVram(sIntroSamusShipFlyingTextTilemap, VRAM_BASE + 0xE000);

    DMA3_COPY_32(sIntroSamusDriftingIntoAsteroidsBgPal, PALRAM_BASE, PAL_SIZE / sizeof(u32));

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

    TitleIntroSetupOam(TITLE_INTRO_OAM_TYPE_SAMUS_SHIP_BACK, 145, 140, FALSE);
    TitleIntroSetupOam(TITLE_INTRO_OAM_TYPE_BSL_SHIP_BACK_SPAWNER, 140, 80, FALSE);

    SpecialCutsceneProcessOam();
    SpecialCutsceneDrawAllOam();

    CUTSCENE_DATA.pText = sCutsceneTextNone;

    DMA3_FILL_32(0, VRAM_BASE + 0xD000, (VRAM_SIZE / 6) / sizeof(u32));

    WRITE_16(REG_DISPCNT, DCNT_BG3 | DCNT_OBJ);

    CallbackSetVBlank(TitleIntroShipAlertAndDriftingVBlank);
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
                TitleIntroSetupOam(TITLE_INTRO_OAM_TYPE_DEPTH_PARTICLE, x, y, TRUE);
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
                TitleIntroSetupOam(TITLE_INTRO_OAM_TYPE_DEPTH_PARTICLE, x, y, TRUE);
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 3:
            if (SpecialCutsceneGetRandomNumber() < 128 && CUTSCENE_DATA.numberOfProcessedOam < 10)
            {
                x = SpecialCutsceneGetRandomNumber();
                y = SpecialCutsceneGetRandomNumber();
                TitleIntroSetupOam(TITLE_INTRO_OAM_TYPE_DEPTH_PARTICLE, x, y, TRUE);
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
void TitleIntroProcessScreenShake_Unused(struct SpecialCutsceneOam* pOam)
{
    u8 rng1;
    u8 rng2;

    rng1 = sRandomNumberTable[MOD_AND(gFrameCounter16Bit, 32)] / 4;
    rng2 = sRandomNumberTable[MOD_AND(gFrameCounter16Bit + 7, 32)] / 4;

    if (pOam->unk_8 == 0)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer != 0)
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
        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer != 0)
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

    if (pOam->unk_4 == 0)
    {
        pOam->unk_A++;
        if (pOam->unk_A != 0)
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
        if (pOam->unk_A != 0)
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

            if (gWrittenToBldalpha_Eva != 0)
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

        if (pOam->scaling < Q_8_8(3.f / 256))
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
        pOam->pOam = sTitleIntroSamusShipExplosionOam;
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
            pOam->type = TITLE_INTRO_OAM_TYPE_NONE;
            pOam->isDrawn = FALSE;
        }
    }
}

 /**
 * @brief 930c0 | 64 | Handles spawning the BSL ship OAMs in the title intro
 */
void TitleIntroProcessBslShipSpawning(struct SpecialCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        TitleIntroSetupOam(TITLE_INTRO_OAM_TYPE_BSL_SHIP_BACK_PART_0, pOam->xPosition + 122, pOam->yPosition, FALSE);
        TitleIntroSetupOam(TITLE_INTRO_OAM_TYPE_BSL_SHIP_BACK_PART_1, pOam->xPosition + 50, pOam->yPosition + 1, FALSE);
        TitleIntroSetupOam(TITLE_INTRO_OAM_TYPE_BSL_SHIP_BACK_PART_2, pOam->xPosition + 36, pOam->yPosition, FALSE);
        TitleIntroSetupOam(TITLE_INTRO_OAM_TYPE_BSL_SHIP_BACK_PART_3, pOam->xPosition, pOam->yPosition, FALSE);

        pOam->type = TITLE_INTRO_OAM_TYPE_NONE;
    }
}

 /**
 * @brief 93124 | d4 | Processes the BSL ship viewed from behind in the title intro
 */
void TitleIntroProcessBslShipBack(struct SpecialCutsceneOam* pOam)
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
 * @brief 931f8 | c4 | Processes a depth particle in the title intro
 */
void TitleIntroProcessDepthParticle(struct SpecialCutsceneOam* pOam)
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
                pOam->pOam = sTitleIntroDepthParticleOam_1;
            else if (pOam->unk_4 == 50)
                pOam->pOam = sTitleIntroDepthParticleOam_2;
            else if (pOam->unk_4 == 70)
                pOam->pOam = sTitleIntroDepthParticleOam_3;

            divisor = -pOam->unk_4 + 100;
            x = pOam->spawnX / divisor;
            pOam->xPosition = x + SCREEN_X_MIDDLE;
            y = pOam->spawnY / divisor + SCREEN_Y_MIDDLE;
            pOam->yPosition = y;

            if (pOam->xPosition < -8 || pOam->xPosition > SCREEN_SIZE_X + 8 ||
                pOam->yPosition > SCREEN_SIZE_Y + 8 || pOam->yPosition < -8)
            {
                pOam->type = TITLE_INTRO_OAM_TYPE_NONE;
                pOam->isDrawn = FALSE;
            }
        }
        else
        {
            pOam->type = TITLE_INTRO_OAM_TYPE_NONE;
            pOam->isDrawn = FALSE;
        }
    }

    pOam->unk_A++;
}

 /**
 * @brief 932bc | 20 | Processes the time and distance display in the title intro
 */
void TitleIntroProcessTimeAndDistance(struct SpecialCutsceneOam* pOam)
{
    if (pOam->stage == 0 && pOam->currentAnimationFrame == 1)
    {
        SoundPlay(SOUND_1EE);
        pOam->stage = 1;
    }
}

 /**
 * @brief 932dc | 24 | Processes the asteroids pop-up in the title intro
 */
void TitleIntroProcessAsteroidsPopUp(struct SpecialCutsceneOam* pOam)
{
    if (pOam->stage == 0 && pOam->currentAnimationFrame == 1)
    {
        SoundPlay(SOUND_1EF);
        pOam->stage = 1;
    }
}

 /**
 * @brief 93300 | 34 | Processes the ones and fractionals digits of the distance counter in the title intro
 */
void TitleIntroProcessDistanceDigitsOnesAndFranctionals(struct SpecialCutsceneOam* pOam)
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
 * @brief 93334 | 48 | Processes the start of the scrolling text in the title intro
 */
void TitleIntroProcessScrollingTextStarting(struct SpecialCutsceneOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->currentAnimationFrame == 1 && pOam->animationDurationCounter == 1)
        SoundPlay(SOUND_1F0);

    frame = &pOam->pOam[pOam->currentAnimationFrame];
    if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
    {
        pOam->type = TITLE_INTRO_OAM_TYPE_NONE;
        pOam->isDrawn = FALSE;
    }
}

 /**
 * @brief 9337c | 2c | Processes timer and distance digits, and the scrolling text in the title intro
 */
void TitleIntroProcessDigitsAndScrollingText(struct SpecialCutsceneOam* pOam)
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
 * @brief 933a8 | 4a0 | Spawns an OAM for the title intro
 */
u8 TitleIntroSetupOam(TitleIntroOamType type, s16 xPosition, s16 yPosition, boolu8 descendingSearch)
{
    s8 slot;

    if (!descendingSearch)
    {
        for (slot = 0; slot < ARRAY_SIZE(CUTSCENE_DATA.oam); slot++)
        {
            if (CUTSCENE_DATA.oam[slot].type == TITLE_INTRO_OAM_TYPE_NONE)
                break;
        }

        if (slot >= ARRAY_SIZE(CUTSCENE_DATA.oam))
            return ARRAY_SIZE(CUTSCENE_DATA.oam);
    }
    else
    {
        for (slot = ARRAY_SIZE(CUTSCENE_DATA.oam) - 1; slot >= 0; slot--)
        {
            if (CUTSCENE_DATA.oam[slot].type == TITLE_INTRO_OAM_TYPE_NONE)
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

    if (type == TITLE_INTRO_OAM_TYPE_SCREEN_SHAKE_UNUSED)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessScreenShake_Unused;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_SAMUS_SHIP_BACK)
    {
        CUTSCENE_DATA.oam[slot].spawnX = xPosition;
        CUTSCENE_DATA.oam[slot].spawnY = yPosition;
        CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1);
        CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_AFFINE;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroSamusShipOam_Back;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessDriftingShip;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_BSL_SHIP_BACK_SPAWNER)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroSamusShipOam_Back;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessBslShipSpawning;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_BSL_SHIP_BACK_PART_0)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -40;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroBslShipOam_BackPart0;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessBslShipBack;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_BSL_SHIP_BACK_PART_1)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -30;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroBslShipOam_BackPart1;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessBslShipBack;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_BSL_SHIP_BACK_PART_2)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -20;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroBslShipOam_BackPart2;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessBslShipBack;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_BSL_SHIP_BACK_PART_3)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -10;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroBslShipOam_BackPart3;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessBslShipBack;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_DEPTH_PARTICLE)
    {
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroDepthParticleOam_0;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessDepthParticle;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_TIME_AND_DISTANCE)
    {
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroTimeAndDistanceOam;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessTimeAndDistance;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_MOVING_GRID_LINES)
    {
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroMovingGridLinesOam;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessOam_Empty;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_BSL_SAMUS_SHIPS_AND_WARNING_TEXT)
    {
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroBslSamusShipsAndWarningTextOam;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessOam_Empty;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_ASTERIODS_POP_UP)
    {
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroAsteroidsPopUpOam;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessAsteroidsPopUp;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_SCROLLING_TEXT_STARTING)
    {
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroScrollingTextOam_Starting;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessScrollingTextStarting;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_SCROLLING_TEXT_RUNNING)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroScrollingTextOam_Running;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessDigitsAndScrollingText;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_DISTANCE_DIGITS_ONES_AND_FRACTIONALS)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroDistanceDigitsOam_OnesAndFractionals;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessDistanceDigitsOnesAndFranctionals;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_DISTANCE_DIGITS_TENS)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroDistanceDigitsOam_Tens;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessDigitsAndScrollingText;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_DISTANCE_DIGITS_HUNDREDS)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroDistanceDigitsOam_Hundreds;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessDigitsAndScrollingText;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_TIMER_DIGITS_ONES)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroTimerDigitOam_Ones;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessDigitsAndScrollingText;
    }
    else if (type == TITLE_INTRO_OAM_TYPE_TIMER_DIGITS_TENS)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroTimerDigitOam_Tens;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessDigitsAndScrollingText;
    }

    return slot;
}

 /**
 * @brief 93848 | 3c | Spawns an OAM for the title intro with a customizable delay before it is drawn
 */
void TitleIntroSetupDigitsOrScrollingTextOam(TitleIntroOamType type, s16 xPosition, s16 yPosition, s16 drawDelay)
{
    u8 slot;

    slot = TitleIntroSetupOam(type, xPosition, yPosition, FALSE);
    CUTSCENE_DATA.oam[slot].unk_8 = drawDelay;
}

 /**
 * @brief 93884 | 7c | Unused V-blank for the title intro
 */
void TitleIntroVBlank_Unused(void)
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
 * @brief 93900 | 7c | V-blank for the ship alert and ship drifting out cutscenes in the title intro
 */
void TitleIntroShipAlertAndDriftingVBlank(void)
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
 * @brief 9397c | 4 | Empty OAM handler for the title intro
 */
void TitleIntroProcessOam_Empty(struct SpecialCutsceneOam* pOam)
{
    return;
}

 /**
 * @brief 93980 | 240 | Setup for the title intro space view cutscene
 */
void TitleIntroSpaceViewInit(void)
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

    DMA3_COPY_32(sIntroSamusDriftingIntoAsteroidsObjPal, PALRAM_OBJ, PAL_SIZE / sizeof(u32));

    LZ77UncompVram(sIntroBslSpaceBgGfx, VRAM_BASE);
    LZ77UncompWram(sIntroBslTilemap, EWRAM_BASE + 0x10000);

    DMA3_COPY_32(EWRAM_BASE + 0x10000, VRAM_BASE + 0xE800, 0x800 / sizeof(u32));
    DMA3_FILL_16(0x1FF, VRAM_BASE + 0xF000, 0x800);

    LZ77UncompVram(sIntroSpaceTilemap, VRAM_BASE + 0xF800);

    DMA3_COPY_32(sIntroBslSpaceBgPal, PALRAM_BASE + 8 * PAL_ROW_SIZE, 8 * PAL_ROW_SIZE / sizeof(u32));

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

    TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_SCROLLER, 0, 0, TRUE);
    TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_BSL_SHIP_SIDE, -240, -110, TRUE);

    for (i = 0; i < 10; i++)
        TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_PARTICLE, SpecialCutsceneGetRandomNumber(), SpecialCutsceneGetRandomNumber(), TRUE);

    SpecialCutsceneProcessOam();
    SpecialCutsceneDrawAllOam();

    CUTSCENE_DATA.pText = sCutsceneTextNone;

    DMA3_FILL_32(0, VRAM_BASE + 0xD000, (VRAM_SIZE / 6) / sizeof(u32));

    WRITE_16(REG_DISPCNT, DCNT_BG2 | DCNT_BG3 | DCNT_OBJ);

    CallbackSetVBlank(TitleIntroSpaceViewVBlank);

    PlayMusic(MUSIC_60, 15);
}

 /**
 * @brief 93bc0 | 38c | Processes the first part of the title intro space view cutscene
 */
boolu32 TitleIntroSpaceViewPartProcess(void)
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
                TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_PARTICLE, x, y, TRUE);
            }

            SpecialCutsceneProcessOam();
            SpecialCutsceneDrawAllOam();
            break;

        case 1:
            if (CUTSCENE_DATA.timer == CONVERT_SECONDS(.5f))
            {
                CUTSCENE_DATA.timer = 0;
                TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_SPLASH_TEXT, SCREEN_X_MIDDLE, 74, FALSE);
                CUTSCENE_DATA.subStage = 2;
            }

            if (SpecialCutsceneGetRandomNumber() < 128 && CUTSCENE_DATA.numberOfProcessedOam < 12)
            {
                y = SpecialCutsceneGetRandomNumber();
                TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_PARTICLE, 0, y, TRUE);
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
                TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_PARTICLE, 0, y, TRUE);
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
                TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_PARTICLE, 0, y, TRUE);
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
 * @brief 93F4C | 1c8 | Setup for the ships flying view cutscene in the title intro
 */
void TitleIntroFlyingViewInit(void)
{
    WRITE_16(REG_IME, FALSE);
    WRITE_16(REG_DISPSTAT, READ_16(REG_DISPSTAT) & ~DSTAT_IF_HBLANK);
    WRITE_16(REG_IE, READ_16(REG_IE) & ~IF_HBLANK);
    WRITE_16(REG_IME, TRUE);

    CallbackSetVBlank(SpecialCutsceneInitVBlank);

    DMA3_FILL_32(0, &CUTSCENE_DATA.oam, sizeof(CUTSCENE_DATA.oam));

    LZ77UncompVram(sTitleIntroBslObjGfx, VRAM_OBJ);

    DMA3_COPY_32(sIntroSamusDriftingIntoAsteroidsObjPal, PALRAM_OBJ, PAL_SIZE / sizeof(u32));

    LZ77UncompVram(sTitleScreenSpaceBackgroundGfx, VRAM_BASE);
    LZ77UncompVram(sTitleScreenSpaceBackgroundTilemap, VRAM_BASE + 0xF800);
    LZ77UncompVram(sIntroSamusShipFlyingTextTilemap, VRAM_BASE + 0xE000);

    DMA3_COPY_32(sIntroSamusDriftingIntoAsteroidsBgPal, PALRAM_BASE, PAL_SIZE / sizeof(u32));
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

    TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_SAMUS_SHIP_BACK, 145, 140, FALSE);
    TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_BSL_SHIP_SPAWNER, 140, 80, FALSE);

    SpecialCutsceneProcessOam();
    SpecialCutsceneDrawAllOam();

    CUTSCENE_DATA.pText = sCutsceneTextNone;

    DMA3_FILL_32(0, VRAM_BASE + 0xD000, (VRAM_SIZE / 6) / sizeof(u32));

    WRITE_16(REG_DISPCNT, DCNT_BG0 | DCNT_BG3 | DCNT_OBJ);

    CallbackSetVBlank(TitleIntroSpaceViewVBlank);
}

 /**
 * @brief 94114 | f0 | Processes the ships flying view cutscene in the title intro
 */
boolu32 TitleIntroFlyingViewProcess(void)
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
                TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_DEPTH_PARTICLE, SpecialCutsceneGetRandomNumber(),
                    SpecialCutsceneGetRandomNumber(), FALSE);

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
 * @brief 94204 | 124 | Handler for the title intro space view cutscene
 */
boolu32 TitleIntroSpaceView(void)
{
    boolu32 finished;

    finished = FALSE;

    switch (CUTSCENE_DATA.stage)
    {
        case 0:
            TitleIntroSpaceViewInit();
            CUTSCENE_DATA.stage = 1;
            break;

        case 1:
            SpecialCutsceneFadeIn();
            if (!gWrittenToBldy)
                CUTSCENE_DATA.stage = 2;

            break;

        case 2:
            if (TitleIntroSpaceViewPartProcess())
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
            TitleIntroFlyingViewInit();
            CUTSCENE_DATA.stage = 6;
            break;

        case 5:
            CUTSCENE_DATA.stage = 6;
            break;

        case 6:
            if (TitleIntroFlyingViewProcess())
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
 * @brief 94328 | 28 | Processes the scrolling in the title intro space view cutscene
 */
void TitleIntroProcessSpaceViewScrolling(struct SpecialCutsceneOam* pOam)
{
    APPLY_DELTA_TIME_INC(pOam->animationDurationCounter);
    if (pOam->animationDurationCounter == CONVERT_SECONDS(.5f))
    {
        pOam->animationDurationCounter = 0;
        gBg3XPosition--;
    }
}

 /**
 * @brief 94350 | 23c | Processes the sideways BSL ship in the title intro
 */
void TitleIntroProcessBslShipSideways(struct SpecialCutsceneOam* pOam)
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
            TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_SAMUS_SHIP_ENTERING, 260, 110, FALSE);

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
                TitleIntroSidewaysBslShipCopyTilemapSlice(EWRAM_BASE + 0x10800 + tmp2, VRAM_BASE + 0xF000 + tmp2, 1, 20);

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
 * @brief 9458c | 14c | Processes the sideways Samus ship entering the screen in the title intro
 */
void TitleIntroProcessSamusShipEntering(struct SpecialCutsceneOam* pOam)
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
            pOam->type = INTRO_SPACE_VIEW_OAM_TYPE_NONE;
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
 * @brief 946d8 | 2c | Processes the splash text in the title intro
 */
void TitleIntroProcessSplashText(struct SpecialCutsceneOam* pOam)
{
    const struct FrameData* frame;

    frame = &pOam->pOam[pOam->currentAnimationFrame];
    if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
    {
        pOam->type = INTRO_SPACE_VIEW_OAM_TYPE_NONE;
        pOam->isDrawn = FALSE;
    }
}

 /**
 * @brief 94704 | b4 | Processes a particle in the title intro space view cutscene
 */
void TitleIntroProcessSpaceViewParticle(struct SpecialCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->unk_8 = MOD_AND(SpecialCutsceneGetRandomNumber(), 8) + 1;
        pOam->unk_4 = MOD_AND(SpecialCutsceneGetRandomNumber(), 4);
        pOam->pOam = sTitleIntroDepthParticleOamPointers[pOam->unk_4];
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

            pOam->pOam = sTitleIntroDepthParticleOamPointers[pOam->unk_4];
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
        }
    }

    if (pOam->xPosition >= SCREEN_SIZE_X || pOam->yPosition >= SCREEN_SIZE_Y)
    {
        pOam->type = INTRO_SPACE_VIEW_OAM_TYPE_NONE;
        pOam->isDrawn = FALSE;
    }
}

 /**
 * @brief 947b8 | 40 | Processes Samus' idle ship viewed from the back in the title intro
 */
void TitleIntroProcessIdleShipBackView(struct SpecialCutsceneOam* pOam)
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
 * @brief 947f8 | 64 | Handles spawning the BSL ship OAMs in the title intro
 */
void TitleIntroProcessBslShipSpawning_2(struct SpecialCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_BSL_SHIP_BACK_PART_0, pOam->xPosition + 122, pOam->yPosition, FALSE);
        TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_BSL_SHIP_BACK_PART_1, pOam->xPosition + 50, pOam->yPosition + 1, FALSE);
        TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_BSL_SHIP_BACK_PART_2, pOam->xPosition + 36, pOam->yPosition, FALSE);
        TitleIntroSpaceViewSetupOam(INTRO_SPACE_VIEW_OAM_TYPE_BSL_SHIP_BACK_PART_3, pOam->xPosition, pOam->yPosition, FALSE);

        pOam->type = INTRO_SPACE_VIEW_OAM_TYPE_NONE;
    }
}

 /**
 * @brief 9485c | d8 | Processes the BSL ship viewed from the back in the title intro
 */
void TitleIntroProcessBslShipBackView(struct SpecialCutsceneOam* pOam)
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
 * @brief 94934 | c4 | Processes an idle depth particle in the title intro
 */
void TitleIntroProcessIdleDepthParticle(struct SpecialCutsceneOam* pOam)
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
                pOam->pOam = sTitleIntroDepthParticleOam_1;
            else if (pOam->unk_4 == 50)
                pOam->pOam = sTitleIntroDepthParticleOam_2;
            else if (pOam->unk_4 == 70)
                pOam->pOam = sTitleIntroDepthParticleOam_3;

            divisor = -pOam->unk_4 + 100;
            x = pOam->spawnX / divisor;
            pOam->xPosition = x + SCREEN_X_MIDDLE;
            y = pOam->spawnY / divisor + SCREEN_Y_MIDDLE;
            pOam->yPosition = y;

            if (pOam->xPosition < -8 || pOam->xPosition > SCREEN_SIZE_X + 8 ||
                pOam->yPosition > SCREEN_SIZE_Y + 8 || pOam->yPosition < -8)
            {
                pOam->type = INTRO_SPACE_VIEW_OAM_TYPE_NONE;
                pOam->isDrawn = FALSE;
            }
        }
        else
        {
            pOam->type = INTRO_SPACE_VIEW_OAM_TYPE_NONE;
            pOam->isDrawn = FALSE;
        }
    }

    pOam->unk_A++;
}

 /**
 * @brief 949f8 | 3f4 | Spawns an OAM for the title intro space view cutscene
 */
u8 TitleIntroSpaceViewSetupOam(IntroSpaceViewOamType type, s16 xPosition, s16 yPosition, boolu8 descendingSearch)
{
    s8 slot;

    if (!descendingSearch)
    {
        for (slot = 0; slot < ARRAY_SIZE(CUTSCENE_DATA.oam); slot++)
        {
            if (CUTSCENE_DATA.oam[slot].type == INTRO_SPACE_VIEW_OAM_TYPE_NONE)
                break;
        }

        if (slot >= ARRAY_SIZE(CUTSCENE_DATA.oam))
            return ARRAY_SIZE(CUTSCENE_DATA.oam);
    }
    else
    {
        for (slot = ARRAY_SIZE(CUTSCENE_DATA.oam) - 1; slot >= 0; slot--)
        {
            if (CUTSCENE_DATA.oam[slot].type == INTRO_SPACE_VIEW_OAM_TYPE_NONE)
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

    if (type == INTRO_SPACE_VIEW_OAM_TYPE_SCROLLER)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessSpaceViewScrolling;
    }
    else if (type == INTRO_SPACE_VIEW_OAM_TYPE_BSL_SHIP_SIDE)
    {
        // This OAM is not drawn because the actual BSL ship side graphics are on BG2
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessBslShipSideways;
    }
    else if (type == INTRO_SPACE_VIEW_OAM_TYPE_SAMUS_SHIP_ENTERING)
    {
        CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1.5f);
        CUTSCENE_DATA.oam[slot].priority = 1;
        CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_DOUBLE_SIZED;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroSamusShipOam_Side;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessSamusShipEntering;
    }
    else if (type == INTRO_SPACE_VIEW_OAM_TYPE_SPLASH_TEXT)
    {
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroSplashTextOam_Metroid4;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessSplashText;
    }
    else if (type == INTRO_SPACE_VIEW_OAM_TYPE_PARTICLE)
    {
        CUTSCENE_DATA.oam[slot].priority = 3;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroDepthParticleOam_3;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessSpaceViewParticle;
    }
    else if (type == INTRO_SPACE_VIEW_OAM_TYPE_SAMUS_SHIP_BACK)
    {
        CUTSCENE_DATA.oam[slot].spawnX = xPosition;
        CUTSCENE_DATA.oam[slot].spawnY = yPosition;
        CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1);
        CUTSCENE_DATA.oam[slot].priority = 1;
        CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_AFFINE;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroSamusShipOam_Back;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessIdleShipBackView;
    }
    else if (type == INTRO_SPACE_VIEW_OAM_TYPE_BSL_SHIP_SPAWNER)
    {
        CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroSamusShipOam_Back;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessBslShipSpawning_2;
    }
    else if (type == INTRO_SPACE_VIEW_OAM_TYPE_BSL_SHIP_BACK_PART_0)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -40;
        CUTSCENE_DATA.oam[slot].priority = 1;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroBslShipOam_BackPart0;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessBslShipBackView;
    }
    else if (type == INTRO_SPACE_VIEW_OAM_TYPE_BSL_SHIP_BACK_PART_1)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -30;
        CUTSCENE_DATA.oam[slot].priority = 1;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroBslShipOam_BackPart1;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessBslShipBackView;
    }
    else if (type == INTRO_SPACE_VIEW_OAM_TYPE_BSL_SHIP_BACK_PART_2)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -20;
        CUTSCENE_DATA.oam[slot].priority = 1;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroBslShipOam_BackPart2;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessBslShipBackView;
    }
    else if (type == INTRO_SPACE_VIEW_OAM_TYPE_BSL_SHIP_BACK_PART_3)
    {
        CUTSCENE_DATA.oam[slot].unk_4 = -10;
        CUTSCENE_DATA.oam[slot].priority = 1;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroBslShipOam_BackPart3;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessBslShipBackView;
    }
    else if (type == INTRO_SPACE_VIEW_OAM_TYPE_DEPTH_PARTICLE)
    {
        CUTSCENE_DATA.oam[slot].priority = 2;
        CUTSCENE_DATA.oam[slot].pOam = sTitleIntroDepthParticleOam_0;
        CUTSCENE_DATA.oam[slot].pFunction = TitleIntroProcessIdleDepthParticle;
    }

    return slot;
}

 /**
 * @brief 94dec | 94 | V-blank for the title intro space view cutscene
 */
void TitleIntroSpaceViewVBlank(void)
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
 * @brief 94e80 | 4 | Empty function, unused
 */
void TitleIntroEmpty_Unused(void)
{
    return;
}
