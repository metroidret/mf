#include "cutscenes/restricted_lab_detaching.h"
#include "globals.h"

#include "constants/audio.h"

#include "data/cutscenes/restricted_lab_detaching_data.h"
#include "data/sprite_data.h"

/**
 * @brief 9ae18 | 8c | Main handler for the restricted lab detaching cutscene
 *
 */
boolu32 CutsceneRestrictedLabDetaching(void)
{
    boolu32 finished;

    finished = FALSE;

    switch (MISC_CUTSCENE_DATA.stage)
    {
        case 0:
            MISC_CUTSCENE_DATA.stage = 1;
            CutsceneRestrictedLabDetachingInit();
            break;

        case 1:
            if (gWrittenToBldy == BLDY_MAX_VALUE)
                SoundPlay_3b1c(SOUND_248);

            CutsceneFadeIn();

            if (gWrittenToBldy == 0)
                MISC_CUTSCENE_DATA.stage++;
            break;

        case 2:
            if (CutsceneRestrictedLabDetachingProcess())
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
 * @brief 9aea4 | 15c | Setup for the restricted lab detaching cutscene
 *
 */
void CutsceneRestrictedLabDetachingInit(void)
{
    WRITE_16(REG_IME, FALSE);
    WRITE_16(REG_DISPSTAT, READ_16(REG_DISPSTAT) & ~DSTAT_IF_HBLANK);
    WRITE_16(REG_IE, READ_16(REG_IE) & ~IF_HBLANK);
    WRITE_16(REG_IME, TRUE);

    CallbackSetVBlank(CutsceneRestrictedLabDetachingInitVBlank);

    unk_36c4();

    WRITE_16(REG_DISPCNT, 0);

    LZ77UncompVram(sRestrictedLabDetachingObjGfx, VRAM_OBJ);

    DMA3_COPY_32(sRestrictedLabDetachingObjPal, PALRAM_OBJ, 16 * PAL_ROW_SIZE / sizeof(u32));

    LZ77UncompVram(sRestrictedLabDetachingBgGfx, VRAM_BASE);
    LZ77UncompVram(sRestrictedLabDetachingSpaceTilemap, VRAM_BASE + 0xE000);
    LZ77UncompVram(sRestrictedLabDetachingExplosionFlashTilemap, VRAM_BASE + 0xE800);

    DMA3_COPY_32(sRestrictedLabDetachingBgPal, PALRAM_BASE, 16 * PAL_ROW_SIZE / sizeof(u32));

    SET_BACKDROP_COLOR(COLOR_BLACK);

    WRITE_16(REG_BG1CNT, CREATE_BGCNT(0, 29, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG3CNT, CREATE_BGCNT(0, 28, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256));

    WRITE_16(REG_DISPCNT, DCNT_BG3 | DCNT_OBJ);

    gWrittenToBldy = BLDY_MAX_VALUE;

    CutsceneRestrictedLabDetachingSetupOam(RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_SIDE_1, 150, 90);
    CutsceneRestrictedLabDetachingSetupOam(RESTRICTED_LAB_DETACHING_OAM_TYPE_LAB_DETACHING, 150, 90);
    CutsceneRestrictedLabDetachingSetupOam(RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_SIDE_2, 150, 90);
    CutsceneRestrictedLabDetachingSetupOam(RESTRICTED_LAB_DETACHING_OAM_TYPE_SCROLLER, SCREEN_X_MIDDLE, 0);

    CutsceneProcessOam();
    CutsceneDrawAllOam();

    MISC_CUTSCENE_DATA.palTransferFlag = FALSE;
    MISC_CUTSCENE_DATA.palIndex = 0;

    DMA3_COPY_32(&sRestrictedLabDetachingExplosionFlashPal[MISC_CUTSCENE_DATA.palIndex * PAL_ROW],
        PALRAM_BASE + 9 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));

    CallbackSetVBlank(CutsceneRestrictedLabDetachingVBlank);
}

/**
 * @brief 9b000 | 370 | Processes the restricted lab detaching cutscene
 *
 */
boolu32 CutsceneRestrictedLabDetachingProcess(void)
{
    boolu32 finished;
    s16 x;
    s16 y;

    finished = FALSE;

    switch (MISC_CUTSCENE_DATA.subStage)
    {
        case 0:
            APPLY_DELTA_TIME_INC(MISC_CUTSCENE_DATA.timer);
            if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(1.f / 60))
            {
                MISC_CUTSCENE_DATA.timer = 0;
                MISC_CUTSCENE_DATA.subStage = 1;
            }
            break;

        case 1:
            APPLY_DELTA_TIME_INC(MISC_CUTSCENE_DATA.timer);
            if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(1.f / 60))
            {
                CutsceneRestrictedLabDetachingGetPositionOfOamByType(RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_SIDE_2, &x, &y);

                CutsceneRestrictedLabDetachingSetupOamWithArgs(RESTRICTED_LAB_DETACHING_OAM_TYPE_SMOKE_PARTICLE, x - 20, y - 20, -2, 6);
                CutsceneRestrictedLabDetachingSetupOamWithArgs(RESTRICTED_LAB_DETACHING_OAM_TYPE_SMOKE_PARTICLE, x - 70, y - 26, -1, 4);
            }
            else if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(4.f / 15))
            {
                CutsceneRestrictedLabDetachingGetPositionOfOamByType(RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_SIDE_2, &x, &y);

                CutsceneRestrictedLabDetachingSetupOamWithArgs(RESTRICTED_LAB_DETACHING_OAM_TYPE_SMOKE_PARTICLE, x - 30, y - 30, -2, 8);
                CutsceneRestrictedLabDetachingSetupOamWithArgs(RESTRICTED_LAB_DETACHING_OAM_TYPE_SMOKE_PARTICLE, x - 50, y - 8, -1, 8);
            }
            else if (MISC_CUTSCENE_DATA.timer == ONE_THIRD_SECOND)
            {
                CutsceneRestrictedLabDetachingGetPositionOfOamByType(RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_SIDE_2, &x, &y);

                CutsceneRestrictedLabDetachingSetupOamWithArgs(RESTRICTED_LAB_DETACHING_OAM_TYPE_SMOKE_PARTICLE, x - 80, y - 14, -3, 6);
                CutsceneRestrictedLabDetachingSetupOamWithArgs(RESTRICTED_LAB_DETACHING_OAM_TYPE_SMOKE_PARTICLE, x - 10, y - 18, -2, 2);
            }
            else if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(2 + 5.f / 6))
            {
                MISC_CUTSCENE_DATA.timer = 0;
                MISC_CUTSCENE_DATA.subStage = 2;
                gWrittenToBldy = 0;
            }
            break;

        case 2:
            if (gWrittenToBldy >= BLDY_MAX_VALUE)
            {
                gWrittenToBldy = BLDY_MAX_VALUE;

                DMA3_FILL_32(0, &MISC_CUTSCENE_DATA.oam, sizeof(MISC_CUTSCENE_DATA.oam));

                MISC_CUTSCENE_DATA.subStage = 5;
            }
            else
            {
                gWrittenToBldy += 2;
            }
            break;

        case 5:
            if (gWrittenToBldy < BLDY_MAX_VALUE)
            {
                gWrittenToBldy += 2;
            }
            else
            {
                DMA3_FILL_32(0, &MISC_CUTSCENE_DATA.oam, sizeof(MISC_CUTSCENE_DATA.oam));

                MISC_CUTSCENE_DATA.timer = 0;

                CutsceneRestrictedLabDetachingSetupOam(RESTRICTED_LAB_DETACHING_OAM_TYPE_SCROLLER, 0, 0);
                CutsceneRestrictedLabDetachingSetupOam(RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_ABOVE, 205, 10);
                CutsceneRestrictedLabDetachingSetupOam(RESTRICTED_LAB_DETACHING_OAM_TYPE_LAB_FALLING_ABOVE, 140, SCREEN_Y_MIDDLE);

                WRITE_16(REG_BG2HOFS, 0);
                WRITE_16(REG_BG2VOFS, 0);

                MISC_CUTSCENE_DATA.subStage = 6;
            }
            break;

        case 6:
            if (gWrittenToBldy != 0)
            {
                gWrittenToBldy -= 2;
            }
            else
            {
                gWrittenToBldy = 0;
                MISC_CUTSCENE_DATA.timer = 0;
                MISC_CUTSCENE_DATA.subStage = 7;
            }
            break;

        case 7:
            APPLY_DELTA_TIME_INC(MISC_CUTSCENE_DATA.timer);
            if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(2.5f) - DELTA_TIME)
            {
                gWrittenToBldalpha_Eva = 10;
                gWrittenToBldalpha_Evb = 10;
            }
            else if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(2.5f))
            {
                MISC_CUTSCENE_DATA.timer = 0;
                MISC_CUTSCENE_DATA.subStage = 8;
            }
            break;

        case 8:
            APPLY_DELTA_TIME_INC(MISC_CUTSCENE_DATA.timer);
            if (MISC_CUTSCENE_DATA.timer == DELTA_TIME)
            {
                WRITE_16(REG_BLDCNT, BLDCNT_BG1_FIRST_TARGET_PIXEL | BLDCNT_ALPHA_BLENDING_EFFECT | BLDCNT_BG2_SECOND_TARGET_PIXEL
                         | BLDCNT_BG3_SECOND_TARGET_PIXEL | BLDCNT_OBJ_SECOND_TARGET_PIXEL);
                WRITE_16(REG_DISPCNT, READ_16(REG_DISPCNT) | DCNT_BG1);

                CutsceneRestrictedLabDetachingGetPositionOfOamByType(RESTRICTED_LAB_DETACHING_OAM_TYPE_LAB_FALLING_ABOVE, &x, &y);
                CutsceneDestroyOamOfType(RESTRICTED_LAB_DETACHING_OAM_TYPE_LAB_FALLING_ABOVE);
                CutsceneRestrictedLabDetachingSetupOamWithArgs(RESTRICTED_LAB_DETACHING_OAM_TYPE_EXPLOSION_PARTICLE, x, y, 0, 0);

                MISC_CUTSCENE_DATA.timer = 0;
                MISC_CUTSCENE_DATA.subStage = 9;
            }
            break;

        case 9:
            APPLY_DELTA_TIME_INC(MISC_CUTSCENE_DATA.timer);

            if (MISC_CUTSCENE_DATA.palIndex < ARRAY_SIZE(sRestrictedLabDetachingExplosionFlashPal) / PAL_ROW - 1)
            {
                if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(1.f / 15))
                {
                    MISC_CUTSCENE_DATA.timer = 0;
                    MISC_CUTSCENE_DATA.palTransferFlag = TRUE;
                    MISC_CUTSCENE_DATA.palIndex++;
                }
            }
            else
            {
                if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(.25f))
                {
                    MISC_CUTSCENE_DATA.timer = 0;
                    gWrittenToBldy = BLDY_MAX_VALUE;
                    MISC_CUTSCENE_DATA.subStage = 10;
                }
            }
            break;

        case 10:
            APPLY_DELTA_TIME_INC(MISC_CUTSCENE_DATA.timer);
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

                    DMA3_FILL_32(0, &MISC_CUTSCENE_DATA.oam, sizeof(MISC_CUTSCENE_DATA.oam));

                    finished = TRUE;
                }
            }
            break;
    }

    CutsceneProcessOam();
    CutsceneDrawAllOam();

    return finished;
}

/**
 * @brief 9b370 | cc | Processes the falling lab in the restricted lab detaching cutscene
 *
 */
void CutsceneRestrictedLabDetachingProcessBslAbove(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->workX = pOam->xPosition;
        pOam->workY = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->work2++;
        pOam->xPosition = (pOam->work2 >> 1) + pOam->workX;
        pOam->yPosition = pOam->workY - (pOam->work2 >> 2);
    }

    APPLY_DELTA_TIME_INC(pOam->timer);
    if (pOam->timer == CONVERT_SECONDS(1.f / 6))
    {
        pOam->timer = 0;
        if (pOam->work2 < 220)
        {
            pOam->scaling += Q_8_8(1.f / 128);
        }
        else if (pOam->work2 < 440)
        {
            pOam->scaling += Q_8_8(2.f / 128);
        }
        else
        {
            pOam->scaling += Q_8_8(3.f / 128);
        }

        if (pOam->scaling >= Q_8_8(2))
            pOam->scaling = Q_8_8(2);
    }

    pOam->work0++;
    if (pOam->work0 == 6)
    {
        pOam->work0 = 0;
        pOam->work1++;
        if (pOam->work1 > 15)
            pOam->work1 = 0;
    }

    if ((u16)(pOam->xPosition + 16) > 306 || pOam->yPosition < -50 || pOam->yPosition > 176)
    {
        pOam->type = RESTRICTED_LAB_DETACHING_OAM_TYPE_NONE;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9b43c | 470 | Spawns an OAM for the restricted lab detaching cutscene
 *
 */
u8 CutsceneRestrictedLabDetachingSetupOam(RestrictedLabDetachingOamType type, s16 xPosition, s16 yPosition)
{
    u8 slot;

    for (slot = 0; slot < ARRAY_SIZE(MISC_CUTSCENE_DATA.oam); slot++)
    {
        if (MISC_CUTSCENE_DATA.oam[slot].type == RESTRICTED_LAB_DETACHING_OAM_TYPE_NONE)
            break;
    }

    if (slot >= ARRAY_SIZE(MISC_CUTSCENE_DATA.oam))
        return ARRAY_SIZE(MISC_CUTSCENE_DATA.oam);

    DMA3_FILL_32(0, &MISC_CUTSCENE_DATA.oam[slot], sizeof(struct MiscCutsceneOam));

    MISC_CUTSCENE_DATA.oam[slot].xPosition = xPosition;
    MISC_CUTSCENE_DATA.oam[slot].yPosition = yPosition;
    MISC_CUTSCENE_DATA.oam[slot].type = type;
    MISC_CUTSCENE_DATA.oam[slot].isDrawn = TRUE;

    if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_SIDE_1)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1.5f);
        MISC_CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_DOUBLE_SIZED;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sRestrictedLabDetachingBslOam_Side1;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessBslPart;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_SIDE_2)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1.5f);
        MISC_CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_DOUBLE_SIZED;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sRestrictedLabDetachingBslOam_Side2;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessBslPart;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_LAB_DETACHING)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1.5f);
        MISC_CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_DOUBLE_SIZED;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sRestrictedLabDetachingLabOam_Detaching;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessBslPart;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_SCROLLER)
    {
        MISC_CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessScrolling;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_DEBRIS_1_UNUSED)
    {
        MISC_CUTSCENE_DATA.oam[slot].pOam = sRestrictedLabDetachingDebrisOam_2;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessDebris;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_DEBRIS_2_UNUSED)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sRestrictedLabDetachingDebrisOam_3;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessDebris;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_FAR_UNUSED)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sRestrictedLabDetachingBslOam_FarFlashing;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessBslFar;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_LAB_FALLING_BELOW_UNUSED)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sRestrictedLabDetachingLabOam_FallingBelow;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessLabFallingBelow;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_BELOW_UNUSED)
    {
        MISC_CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1);
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_AFFINE;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sRestrictedLabDetachingBslOam_Below;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessBslBelow;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_UNK_1_UNUSED)
    {
        MISC_CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9bcdc;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_LIGHT_UNUSED)
    {
        MISC_CUTSCENE_DATA.oam[slot].pOam = sRestrictedLabDetachingBslLightOam;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessBslFar;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_LAB_FALLING_ABOVE)
    {
        MISC_CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1);
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_AFFINE;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sRestrictedLabDetachingLabOam_FallingAbove;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessLabFallingAbove;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_FLAMES_UNUSED)
    {
        MISC_CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1);
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_AFFINE;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sRestrictedLabDetachingFlamesOam;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessFlames;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_UNK_2_UNUSED)
    {
        MISC_CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9be8c;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_UNK_3_UNUSED)
    {
        MISC_CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9bf54;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_EXPLOSION_PARTICLE)
    {
        MISC_CUTSCENE_DATA.oam[slot].unk_16_3 = 1;
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sRestrictedLabDetachingExplosionParticleOam;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessParticle;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_SMOKE_PARTICLE)
    {
        MISC_CUTSCENE_DATA.oam[slot].pOam = sRestrictedLabDetachingSmokeParticleOam;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessParticle;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_UNK_4_UNUSED)
    {
        MISC_CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9c04c;
    }
    else if (type == RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_ABOVE)
    {
        MISC_CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1 + 5.f / 8);
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_DOUBLE_SIZED;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sRestrictedLabDetachingBslOam_Above;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessBslAbove;
    }

    return slot;
}

/**
 * @brief 9b8ac | 178 | Processes the BSL part in the restricted lab detaching cutscene
 *
 */
void CutsceneRestrictedLabDetachingProcessBslPart(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer == CONVERT_SECONDS(3.f / 20))
        {
            pOam->timer = 0;
            pOam->xPosition--;
        }

        pOam->work2++;

        switch (pOam->workX)
        {
            case 0:
                if (pOam->work2 == 4)
                {
                    pOam->work2 = 0;
                    pOam->scaling += Q_8_8(1.f / 128);
                    if (pOam->scaling >= Q_8_8(1.5f))
                        pOam->workX = 1;
                }
                break;

            case 1:
                if (pOam->work2 == 5)
                {
                    pOam->work2 = 0;
                    pOam->scaling += Q_8_8(1.f / 128);
                    if (pOam->scaling >= Q_8_8(1 + 5.f / 8))
                        pOam->workX = 2;
                }
                break;

            case 2:
                if (pOam->work2 == 6)
                {
                    pOam->work2 = 0;
                    pOam->scaling += Q_8_8(1.f / 128);
                    if (pOam->scaling >= Q_8_8(1.75f))
                        pOam->workX = 3;
                }
                break;

            default:
                if (pOam->work2 == 7)
                {
                    pOam->work2 = 0;
                    pOam->scaling += Q_8_8(1.f / 128);
                }
                break;
        }

        if (pOam->scaling > Q_8_8(2))
            pOam->scaling = Q_8_8(2);

        if (MISC_CUTSCENE_DATA.subStage == 1)
        {
            pOam->stage = 1;
            pOam->timer = 0;
            pOam->workX = 0;
            pOam->work2 = 0;
        }
    }
    else if (pOam->stage == 1)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer == CONVERT_SECONDS(3.f / 20))
        {
            pOam->timer = 0;
            pOam->xPosition--;
        }

        if (pOam->type == RESTRICTED_LAB_DETACHING_OAM_TYPE_LAB_DETACHING)
        {
            pOam->yPosition += 6;
            pOam->workY = pOam->yPosition;
        }

        pOam->work2 = 0;
        pOam->work0 = 0;
        pOam->stage = 2;
    }
    else if (pOam->stage == 2)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer == CONVERT_SECONDS(3.f / 20))
        {
            pOam->timer = 0;
            pOam->xPosition--;
        }

        pOam->work0++;
        if (pOam->work0 == 7)
        {
            pOam->work0 = 0;
            pOam->scaling += Q_8_8(1.f / 128);

            if (pOam->scaling > Q_8_8(2))
                pOam->scaling = Q_8_8(2);
        }

        pOam->work2++;

        if (pOam->type == RESTRICTED_LAB_DETACHING_OAM_TYPE_LAB_DETACHING)
            pOam->yPosition = ((pOam->work2 * pOam->work2) >> 10) + pOam->workY;
    }
}

/**
 * @brief 9ba24 | 2c | Processes the scrolling in the restricted lab detaching cutscene
 *
 */
void CutsceneRestrictedLabDetachingProcessScrolling(struct MiscCutsceneOam* pOam)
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
 * @brief 9ba50 | 70 | Unused OAM handler of the restricted lab detaching cutscene
 *
 */
void CutsceneRestrictedLabDetachingProcessDebris(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->workX = pOam->xPosition;
        pOam->workY = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->work2++;
        pOam->xPosition = ((pOam->work1 * pOam->work2) >> 6) + pOam->workX;
        pOam->yPosition = ((pOam->work0 * pOam->work2) >> 6) + pOam->workY;
    }

    if ((u16)(pOam->xPosition + 16) > 272 || pOam->yPosition < -16 || pOam->yPosition > 176)
    {
        pOam->type = RESTRICTED_LAB_DETACHING_OAM_TYPE_NONE;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9bac0 | 70 | Unused OAM handler of the restricted lab detaching cutscene
 *
 */
void CutsceneRestrictedLabDetachingProcessBslFar(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->workX = pOam->xPosition;
        pOam->workY = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->work2++;
        pOam->xPosition = ((pOam->work1 * pOam->work2) >> 6) + pOam->workX;
        pOam->yPosition = ((pOam->work0 * pOam->work2) >> 6) + pOam->workY;
    }

    if ((u16)(pOam->xPosition + 16) > 272 || pOam->yPosition < -16 || pOam->yPosition > 176)
    {
        pOam->type = RESTRICTED_LAB_DETACHING_OAM_TYPE_NONE;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9bb30 | d4 | Unused OAM handler of the restricted lab detaching cutscene
 *
 */
void CutsceneRestrictedLabDetachingProcessLabFallingBelow(struct MiscCutsceneOam* pOam)
{
    u32 tmp;

    if (pOam->stage == 0)
    {
        pOam->workX = pOam->xPosition;
        pOam->workY = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->work2++;
        pOam->xPosition = pOam->workX - (((u32)pOam->work2 * 3) >> 4);
        tmp = 3;
        pOam->yPosition = (pOam->work2 >> tmp) + pOam->workY;
    }

    APPLY_DELTA_TIME_INC(pOam->timer);
    if (pOam->timer == CONVERT_SECONDS(.2f))
    {
        pOam->timer = 0;
        pOam->scaling -= Q_8_8(1.f / 128);
        if (pOam->scaling <= Q_8_8(0))
            pOam->scaling = Q_8_8(1.f / 128);
    }

    pOam->work0++;
    if (pOam->work0 == 16)
    {
        pOam->work0 = 0;
        pOam->work1++;
        if (pOam->work1 > 3)
            pOam->work1 = 0;

        DMA3_COPY_32(&sRestrictedLabDetachingBslLightsPal_2[pOam->work1 * PAL_ROW], PALRAM_OBJ + PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
    }

    if ((u16)(pOam->xPosition + 16) > 272 || pOam->yPosition < -16 || pOam->yPosition > 176)
    {
        pOam->type = RESTRICTED_LAB_DETACHING_OAM_TYPE_NONE;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9bc04 | d8 | Unused OAM handler of the restricted lab detaching cutscene
 *
 */
void CutsceneRestrictedLabDetachingProcessBslBelow(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->workX = pOam->xPosition;
        pOam->workY = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->work2++;
        pOam->xPosition = pOam->workX + ((pOam->work2 * 11) >> 6);
        pOam->yPosition = pOam->workY - ((s32)((pOam->work2) * 9) >> 6);
    }

    APPLY_DELTA_TIME_INC(pOam->timer);
    if (pOam->timer == CONVERT_SECONDS(.2f))
    {
        pOam->timer = 0;
        pOam->scaling -= Q_8_8(1.f / 128);
        if (pOam->scaling <= Q_8_8(0))
            pOam->scaling = Q_8_8(1.f / 128);
    }

    pOam->work0++;
    if (pOam->work0 == 6)
    {
        pOam->work0 = 0;
        pOam->work1++;
        if (pOam->work1 > 3)
            pOam->work1 = 0;

        DMA3_COPY_32(&sRestrictedLabDetachingBslLightsPal_1[pOam->work1 * PAL_ROW], PALRAM_OBJ, PAL_ROW_SIZE / sizeof(u32));
    }

    if ((u16)(pOam->xPosition + 16) > 272 || pOam->yPosition < -16 || pOam->yPosition > 176)
    {
        pOam->type = RESTRICTED_LAB_DETACHING_OAM_TYPE_NONE;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9bcdc | 48 | Unused OAM handler of the restricted lab detaching cutscene
 *
 */
void unk_9bcdc(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        WRITE_16(REG_BG2HOFS, pOam->xPosition);
        pOam->workX = pOam->xPosition;
        pOam->workY = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->work2++;
        WRITE_16(REG_BG2HOFS, ((pOam->work1 * pOam->work2) >> 7) + pOam->xPosition);
    }
}

/**
 * @brief 9bd24 | d4 | Processes the falling lab (above view) in the restricted lab detaching cutscene
 *
 */
void CutsceneRestrictedLabDetachingProcessLabFallingAbove(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->workX = pOam->xPosition;
        pOam->workY = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->work2++;
        pOam->xPosition = pOam->workX - pOam->work2 / 8;
        pOam->yPosition = pOam->work2 / 16 + pOam->workY;
    }

    APPLY_DELTA_TIME_INC(pOam->timer);
    if (pOam->timer == CONVERT_SECONDS(.05f))
    {
        pOam->timer = 0;
        pOam->scaling -= Q_8_8(1.f / 64);
        if (pOam->scaling <= Q_8_8(1.f / 128))
            pOam->scaling = Q_8_8(1.f / 128);
    }

    pOam->work0++;
    if (pOam->work0 == 15)
    {
        pOam->work0 = 0;
        pOam->work1++;
        if (pOam->work1 > 3)
            pOam->work1 = 0;

        DMA3_COPY_32(&sRestrictedLabDetachingBslLightsPal_3[pOam->work1 * PAL_ROW], PALRAM_OBJ + 3 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
    }

    if ((u16)(pOam->xPosition + 16) > 272 || pOam->yPosition < -16 || pOam->yPosition > 176)
    {
        pOam->type = RESTRICTED_LAB_DETACHING_OAM_TYPE_NONE;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9bdf8 | 94 | Unused OAM handler of the restricted lab detaching cutscene
 *
 */
void CutsceneRestrictedLabDetachingProcessFlames(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->workX = pOam->xPosition;
        pOam->workY = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->work2++;
        pOam->xPosition = ((pOam->work1 * pOam->work2) >> 6) + pOam->workX;
        pOam->yPosition = ((pOam->work0 * pOam->work2) >> 6) + pOam->workY;
    }

    APPLY_DELTA_TIME_INC(pOam->timer);
    if (pOam->timer == CONVERT_SECONDS(1.f / 12))
    {
        pOam->timer = 0;
        pOam->scaling -= Q_8_8(1.f / 64);
        if (pOam->scaling <= Q_8_8(1.f / 128))
            pOam->scaling = Q_8_8(1.f / 128);
    }

    if ((u16)(pOam->xPosition + 16) > 272 || pOam->yPosition < -16 || pOam->yPosition > 176)
    {
        pOam->type = RESTRICTED_LAB_DETACHING_OAM_TYPE_NONE;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9be8c | c8 | Unused OAM handler of the restricted lab detaching cutscene
 *
 */
void unk_9be8c(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        DMA3_COPY_32(sRestrictedLabDetachingExplosionFlashPal, PALRAM_BASE + 9 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer == CONVERT_SECONDS(2.f / 15))
        {
            pOam->timer = 0;
            pOam->work1++;
            if (pOam->work1 > 14)
            {
                pOam->work1 = 15;
                pOam->stage = 2;
            }
            DMA3_COPY_32(&sRestrictedLabDetachingExplosionFlashPal[pOam->work1 * PAL_ROW], PALRAM_BASE + 9 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
        }
    }
    else if (pOam->stage == 2)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer == CONVERT_SECONDS(.1f))
        {
            pOam->timer = 0;
            if (gWrittenToBldalpha_Eva < BLDALPHA_MAX_VALUE)
            {
                gWrittenToBldalpha_Eva++;
                if (gWrittenToBldalpha_Eva < BLDALPHA_MAX_VALUE)
                    gWrittenToBldalpha_Evb++;
            }
        }
    }
}

/**
 * @brief 9bf54 | 64 | Unused OAM handler of the restricted lab detaching cutscene
 *
 */
void unk_9bf54(struct MiscCutsceneOam* pOam)
{
    APPLY_DELTA_TIME_INC(pOam->timer);
    if (pOam->timer == 1)
    {
        pOam->timer = 0;
        MISC_CUTSCENE_DATA.palTransferFlag += 2;
        if (MISC_CUTSCENE_DATA.palTransferFlag > 160)
            MISC_CUTSCENE_DATA.palTransferFlag = 160;
    }

    pOam->animationDurationCounter++;
    if (pOam->animationDurationCounter == 32)
        pOam->animationDurationCounter = 0;

    WRITE_16(REG_BG1HOFS, sRandomNumberTable[pOam->animationDurationCounter]);
    WRITE_16(REG_BG1VOFS, sRandomNumberTable[pOam->animationDurationCounter]);
}

/**
 * @brief 9bfb8 | 94 | Processes a particle in the restricted lab detaching cutscene
 *
 */
void CutsceneRestrictedLabDetachingProcessParticle(struct MiscCutsceneOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        pOam->workX = pOam->xPosition;
        pOam->workY = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->work2++;
        pOam->xPosition = ((pOam->work1 * pOam->work2) >> 6) + pOam->workX;
        pOam->yPosition = ((pOam->work0 * pOam->work2) >> 6) + pOam->workY;
    }

    if ((u16)(pOam->xPosition + 16) > 272 || pOam->yPosition < -16 || pOam->yPosition > 176)
    {
        pOam->type = RESTRICTED_LAB_DETACHING_OAM_TYPE_NONE;
        pOam->isDrawn = FALSE;
    }

    frame = &pOam->pOam[pOam->currentAnimationFrame];
    if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
    {
        pOam->type = RESTRICTED_LAB_DETACHING_OAM_TYPE_NONE;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9c04c | 34 | Unused OAM handler of the restricted lab detaching cutscene
 *
 */
void unk_9c04c(struct MiscCutsceneOam* pOam)
{
    APPLY_DELTA_TIME_INC(pOam->timer);
    if (pOam->timer == TWO_THIRD_SECOND)
    {
        pOam->timer = 0;

        if (pOam->xPosition > 0)
            pOam->xPosition--;
    }

    WRITE_16(REG_BG2HOFS, pOam->xPosition);
}

/**
 * @brief 9c080 | 34 | Spawns an OAM for the restricted lab detaching cutscene with an extra argument
 *
 */
u8 CutsceneRestrictedLabDetachingSetupOamWithArg(RestrictedLabDetachingOamType type, s16 xPosition, s16 yPosition, s16 work1)
{
    u8 slot;

    slot = CutsceneRestrictedLabDetachingSetupOam(type, xPosition, yPosition);
    MISC_CUTSCENE_DATA.oam[slot].work1 = work1;

    return slot;
}

/**
 * @brief 9c0b4 | 3c | Spawns an OAM for the restricted lab detaching cutscene with two extra arguments
 *
 */
u8 CutsceneRestrictedLabDetachingSetupOamWithArgs(RestrictedLabDetachingOamType type, s16 xPosition, s16 yPosition, s16 work1, s16 work0)
{
    u8 slot;

    slot = CutsceneRestrictedLabDetachingSetupOam(type, xPosition, yPosition);
    MISC_CUTSCENE_DATA.oam[slot].work0 = work0;
    MISC_CUTSCENE_DATA.oam[slot].work1 = work1;

    return slot;
}

/**
 * @brief 9c0f0 | 48 | Returns X and Y position of a restricted lab detaching cutscene OAM
 *
 */
void CutsceneRestrictedLabDetachingGetPositionOfOamByType(RestrictedLabDetachingOamType type, s16* pXPosition, s16* pYPosition)
{
    u8 slot;

    for (slot = 0; slot < ARRAY_SIZE(MISC_CUTSCENE_DATA.oam); slot++)
    {
        if (MISC_CUTSCENE_DATA.oam[slot].type == type)
        {
            *pXPosition = MISC_CUTSCENE_DATA.oam[slot].xPosition;
            *pYPosition = MISC_CUTSCENE_DATA.oam[slot].yPosition;

            return;
        }
    }

    // Default values if not found
    *pXPosition = 300;
    *pYPosition = 200;
}

/**
 * @brief 9c138 | 84 | V-blank for the restricted lab detaching cutscene
 *
 */
void CutsceneRestrictedLabDetachingVBlank(void)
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
 * @brief 9c1bc | c | V-blank for the restricted lab detaching cutscene setup
 *
 */
void CutsceneRestrictedLabDetachingInitVBlank(void)
{
    UpdateAudio();
}

