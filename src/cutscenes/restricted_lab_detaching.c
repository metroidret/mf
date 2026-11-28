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
    
    CallbackSetVBlank(unk_9c1bc);

    unk_36c4();

    WRITE_16(REG_DISPCNT, 0);

    LZ77UncompVram(sRestrictedLabDetachingGfx_67d7cc, VRAM_OBJ);
    
    DMA3_COPY_32(sRestrictedLabDetachingPal_68121c, PALRAM_OBJ, 16 * PAL_ROW_SIZE / sizeof(u32));
    
    LZ77UncompVram(sRestrictedLabDetachingGfx_679420, VRAM_BASE);
    LZ77UncompVram(sRestrictedLabDetachingTilemap_6820a4, VRAM_BASE + 0xE000);
    LZ77UncompVram(sRestrictedLabDetachingTilemap_681a1c, VRAM_BASE + 0xE800);

    DMA3_COPY_32(sRestrictedLabDetachingPal_68259c, PALRAM_BASE, 16 * PAL_ROW_SIZE / sizeof(u32));
     
    SET_BACKDROP_COLOR(COLOR_BLACK);

    WRITE_16(REG_BG1CNT, CREATE_BGCNT(0, 29, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG3CNT, CREATE_BGCNT(0, 28, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256));

    WRITE_16(REG_DISPCNT, DCNT_BG3 | DCNT_OBJ);

    gWrittenToBldy = BLDY_MAX_VALUE;

    CutsceneRestrictedLabDetachingSetupOam(1, 150, 90);
    CutsceneRestrictedLabDetachingSetupOam(3, 150, 90);
    CutsceneRestrictedLabDetachingSetupOam(2, 150, 90);
    CutsceneRestrictedLabDetachingSetupOam(4, SCREEN_X_MIDDLE, 0);
     
    CutsceneProcessOam();
    CutsceneDrawAllOam();
     
    MISC_CUTSCENE_DATA.unk_A = 0;
    MISC_CUTSCENE_DATA.unk_C = 0;

    DMA3_COPY_32(&sRestrictedLabDetachingPal_68101c[MISC_CUTSCENE_DATA.unk_C * PAL_ROW], PALRAM_BASE + 9 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
     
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
                CutsceneRestrictedLabDetachingGetPositionOfOamByType(2, &x, &y);
                
                unk_9c0b4(17, x - 20, y - 20, -2, 6);
                unk_9c0b4(17, x - 70, y - 26, -1, 4);
            }
            else if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(4.f / 15))
            {
                CutsceneRestrictedLabDetachingGetPositionOfOamByType(2, &x, &y);

                unk_9c0b4(17, x - 30, y - 30, -2, 8);
                unk_9c0b4(17, x - 50, y - 8, -1, 8);
            }
            else if (MISC_CUTSCENE_DATA.timer == ONE_THIRD_SECOND)
            {
                CutsceneRestrictedLabDetachingGetPositionOfOamByType(2, &x, &y);
                
                unk_9c0b4(17, x - 80, y - 14, -3, 6);
                unk_9c0b4(17, x - 10, y - 18, -2, 2);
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

                CutsceneRestrictedLabDetachingSetupOam(4, 0, 0);
                CutsceneRestrictedLabDetachingSetupOam(30, 205, 10);
                CutsceneRestrictedLabDetachingSetupOam(12, 140, SCREEN_Y_MIDDLE);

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

                CutsceneRestrictedLabDetachingGetPositionOfOamByType(12, &x, &y);
                CutsceneDestroyOamOfType(12);

                unk_9c0b4(16, x, y, 0, 0);

                MISC_CUTSCENE_DATA.timer = 0;
                MISC_CUTSCENE_DATA.subStage = 9;
            }
            break;

        case 9:
            APPLY_DELTA_TIME_INC(MISC_CUTSCENE_DATA.timer);

            if (MISC_CUTSCENE_DATA.unk_C < 15)
            {
                if (MISC_CUTSCENE_DATA.timer == CONVERT_SECONDS(1.f / 15))
                {
                    MISC_CUTSCENE_DATA.timer = 0;
                    MISC_CUTSCENE_DATA.unk_A = 1;
                    MISC_CUTSCENE_DATA.unk_C++;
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
void CutsceneRestrictedLabDetachingProcessFallingLab(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->unk_6 = pOam->xPosition;
        pOam->unk_8 = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->unk_E++;
        pOam->xPosition = (pOam->unk_E >> 1) + pOam->unk_6;
        pOam->yPosition = pOam->unk_8 - (pOam->unk_E >> 2);
    }

    APPLY_DELTA_TIME_INC(pOam->timer);
    if (pOam->timer == CONVERT_SECONDS(1.f / 6))
    {
        pOam->timer = 0;
        if (pOam->unk_E < 220)
        {
            pOam->scaling += Q_8_8(1.f / 128);
        }
        else if (pOam->unk_E < 440)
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

    pOam->unk_A++;
    if (pOam->unk_A == 6)
    {
        pOam->unk_A = 0;
        pOam->unk_C++;
        if (pOam->unk_C > 15)
            pOam->unk_C = 0;
    }

    if ((u16)(pOam->xPosition + 16) > 306 || pOam->yPosition < -50 || pOam->yPosition > 176)
    {
        pOam->type = 0;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9b43c | 470 | Spawns an OAM for the restricted lab detaching cutscene
 * 
 */
u8 CutsceneRestrictedLabDetachingSetupOam(u8 type, s16 xPosition, s16 yPosition)
{
    u8 slot;

    for (slot = 0; slot < ARRAY_SIZE(MISC_CUTSCENE_DATA.oam); slot++)
    {
        if (MISC_CUTSCENE_DATA.oam[slot].type == 0)
            break;
    }

    if (slot >= ARRAY_SIZE(MISC_CUTSCENE_DATA.oam))
        return ARRAY_SIZE(MISC_CUTSCENE_DATA.oam);
    
    DMA3_FILL_32(0, &MISC_CUTSCENE_DATA.oam[slot], sizeof(struct MiscCutsceneOam));
    
    MISC_CUTSCENE_DATA.oam[slot].xPosition = xPosition;
    MISC_CUTSCENE_DATA.oam[slot].yPosition = yPosition;
    MISC_CUTSCENE_DATA.oam[slot].type = type;
    MISC_CUTSCENE_DATA.oam[slot].isDrawn = TRUE;

    if (type == 1)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1.5f);
        MISC_CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_DOUBLE_SIZED;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sOam_680d54;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessBslPart;
    }
    else if (type == 2)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1.5f);
        MISC_CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_DOUBLE_SIZED;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sOam_680d64;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessBslPart;
    }
    else if (type == 3)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1.5f);
        MISC_CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_DOUBLE_SIZED;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sOam_680d74;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessBslPart;
    }
    else if (type == 4)
    {
        MISC_CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessScrolling;
    }
    else if (type == 5)
    {
        MISC_CUTSCENE_DATA.oam[slot].pOam = sOam_680e2c;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9ba50;
    }
    else if (type == 6)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sOam_680e3c;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9ba50;
    }
    else if (type == 7)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sOam_680da4;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9bac0;
    }
    else if (type == 8)
    {
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sOam_680d94;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9bb30;
    }
    else if (type == 9)
    {
        MISC_CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1);
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_AFFINE;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sOam_680d84;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9bc04;
    }
    else if (type == 10)
    {
        MISC_CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9bcdc;
    }
    else if (type == 11)
    {
        MISC_CUTSCENE_DATA.oam[slot].pOam = sOam_680dcc;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9bac0;
    }
    else if (type == 12)
    {
        MISC_CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1);
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_AFFINE;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sOam_680fec;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9bd24;
    }
    else if (type == 13)
    {
        MISC_CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1);
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_AFFINE;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sOam_680fc4;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9bdf8;
    }
    else if (type == 14)
    {
        MISC_CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9be8c;
    }
    else if (type == 15)
    {
        MISC_CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9bf54;
    }
    else if (type == 16)
    {
        MISC_CUTSCENE_DATA.oam[slot].unk_16_3 = 1;
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sOam_680f9c;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9bfb8;
    }
    else if (type == 17)
    {
        MISC_CUTSCENE_DATA.oam[slot].pOam = sOam_680f74;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9bfb8;
    }
    else if (type == 18)
    {
        MISC_CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = unk_9c04c;
    }
    else if (type == 30)
    {
        MISC_CUTSCENE_DATA.oam[slot].scaling = Q_8_8(1 + 5.f / 8);
        MISC_CUTSCENE_DATA.oam[slot].priority = 1;
        MISC_CUTSCENE_DATA.oam[slot].affineMode = OAM_AFFINE_MODE_DOUBLE_SIZED;
        MISC_CUTSCENE_DATA.oam[slot].pOam = sOam_680f2c;
        MISC_CUTSCENE_DATA.oam[slot].pFunction = CutsceneRestrictedLabDetachingProcessFallingLab;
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
        
        pOam->unk_E++;

        switch (pOam->unk_6)
        {
            case 0:
                if (pOam->unk_E == 4)
                {
                    pOam->unk_E = 0;
                    pOam->scaling += Q_8_8(1.f / 128);
                    if (pOam->scaling >= Q_8_8(1.5f))
                        pOam->unk_6 = 1;
                }
                break;
            
            case 1:
                if (pOam->unk_E == 5)
                {
                    pOam->unk_E = 0;
                    pOam->scaling += Q_8_8(1.f / 128);
                    if (pOam->scaling >= Q_8_8(1 + 5.f / 8))
                        pOam->unk_6 = 2;
                }
                break;
            
            case 2:
                if (pOam->unk_E == 6)
                {
                    pOam->unk_E = 0;
                    pOam->scaling += Q_8_8(1.f / 128);
                    if (pOam->scaling >= Q_8_8(1.75f))
                        pOam->unk_6 = 3;
                }
                break;
            
            default:
                if (pOam->unk_E == 7)
                {
                    pOam->unk_E = 0;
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
            pOam->unk_6 = 0;
            pOam->unk_E = 0;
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
        
        if (pOam->type == 3)
        {
            pOam->yPosition += 6;
            pOam->unk_8 = pOam->yPosition;
        }
        
        pOam->unk_E = 0;
        pOam->unk_A = 0;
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
        
        pOam->unk_A++;
        if (pOam->unk_A == 7)
        {
            pOam->unk_A = 0;
            pOam->scaling += Q_8_8(1.f / 128);
            
            if (pOam->scaling > Q_8_8(2))
                pOam->scaling = Q_8_8(2);
        }
        
        pOam->unk_E++;

        if (pOam->type == 3)
            pOam->yPosition = ((pOam->unk_E * pOam->unk_E) >> 10) + pOam->unk_8;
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
 * @brief 9ba50 | 70 | To document
 * 
 */
void unk_9ba50(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->unk_6 = pOam->xPosition;
        pOam->unk_8 = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->unk_E++;
        pOam->xPosition = ((pOam -> unk_C * pOam->unk_E) >> 6) + pOam->unk_6;
        pOam->yPosition = ((pOam -> unk_A * pOam->unk_E) >> 6) + pOam->unk_8;
    }

    if ((u16)(pOam->xPosition + 16) > 272 || pOam->yPosition < -16 || pOam->yPosition > 176)
    {
        pOam->type = 0;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9bac0 | 70 | To document
 * 
 */
void unk_9bac0(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->unk_6 = pOam->xPosition;
        pOam->unk_8 = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->unk_E++;
        pOam->xPosition = ((pOam -> unk_C * pOam->unk_E) >> 6) + pOam->unk_6;
        pOam->yPosition = ((pOam -> unk_A * pOam->unk_E) >> 6) + pOam->unk_8;
    }

    if ((u16)(pOam->xPosition + 16) > 272 || pOam->yPosition < -16 || pOam->yPosition > 176)
    {
        pOam->type = 0;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9bb30 | d4 | To document
 * 
 */
void unk_9bb30(struct MiscCutsceneOam* pOam)
{
    u32 tmp;

    if (pOam->stage == 0)
    {
        pOam->unk_6 = pOam->xPosition;
        pOam->unk_8 = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->unk_E++;
        pOam->xPosition = pOam->unk_6 - (((u32)pOam->unk_E * 3) >> 4);
        tmp = 3;
        pOam->yPosition = (pOam->unk_E >> tmp) + pOam->unk_8;
    }

    APPLY_DELTA_TIME_INC(pOam->timer);
    if (pOam->timer == CONVERT_SECONDS(.2f))
    {
        pOam->timer = 0;
        pOam->scaling -= Q_8_8(1.f / 128);
        if (pOam->scaling <= Q_8_8(0))
            pOam->scaling = Q_8_8(1.f / 128);
    }
    
    pOam->unk_A++;
    if (pOam->unk_A == 16)
    {
        pOam->unk_A = 0;
        pOam->unk_C++;
        if (pOam->unk_C > 3)
            pOam->unk_C = 0;
        
        DMA3_COPY_32(&sRestrictedLabDetachingPal_68161c[pOam->unk_C * PAL_ROW], PALRAM_OBJ + PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
    }
    
    if ((u16)(pOam->xPosition + 16) > 272 || pOam->yPosition < -16 || pOam->yPosition > 176)
    {
        pOam->type = 0;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9bc04 | d8 | To document
 * 
 */
void unk_9bc04(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->unk_6 = pOam->xPosition;
        pOam->unk_8 = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->unk_E++;
        pOam->xPosition = pOam->unk_6 + ((pOam->unk_E * 11) >> 6);
        pOam->yPosition = pOam->unk_8 - ((s32)((pOam->unk_E) * 9) >> 6);
    }

    APPLY_DELTA_TIME_INC(pOam->timer);
    if (pOam->timer == CONVERT_SECONDS(.2f))
    {
        pOam->timer = 0;
        pOam->scaling -= Q_8_8(1.f / 128);
        if (pOam->scaling <= Q_8_8(0))
            pOam->scaling = Q_8_8(1.f / 128);
    }
    
    pOam->unk_A++;
    if (pOam->unk_A == 6)
    {
        pOam->unk_A = 0;
        pOam->unk_C++;
        if (pOam->unk_C > 3)
            pOam->unk_C = 0;
        
        DMA3_COPY_32(&sRestrictedLabDetachingPal_68141c[pOam->unk_C * PAL_ROW], PALRAM_OBJ, PAL_ROW_SIZE / sizeof(u32));
    }
    
    if ((u16)(pOam->xPosition + 16) > 272 || pOam->yPosition < -16 || pOam->yPosition > 176)
    {
        pOam->type = 0;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9bcdc | 48 | To document
 * 
 */
void unk_9bcdc(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        WRITE_16(REG_BG2HOFS, pOam->xPosition);
        pOam->unk_6 = pOam->xPosition;
        pOam->unk_8 = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->unk_E++;
        WRITE_16(REG_BG2HOFS, ((pOam->unk_C * pOam->unk_E) >> 7) + pOam->xPosition);
    }
}

/**
 * @brief 9bd24 | d4 | To document
 * 
 */
void unk_9bd24(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->unk_6 = pOam->xPosition;
        pOam->unk_8 = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->unk_E++;
        pOam->xPosition = pOam->unk_6 - pOam->unk_E / 8;
        pOam->yPosition = pOam->unk_E / 16 + pOam->unk_8;
    }

    APPLY_DELTA_TIME_INC(pOam->timer);
    if (pOam->timer == CONVERT_SECONDS(.05f))
    {
        pOam->timer = 0;
        pOam->scaling -= Q_8_8(1.f / 64);
        if (pOam->scaling <= Q_8_8(1.f / 128))
            pOam->scaling = Q_8_8(1.f / 128);
    }

    pOam->unk_A++;
    if (pOam->unk_A == 15)
    {
        pOam->unk_A = 0;
        pOam->unk_C++;
        if (pOam->unk_C > 3)
            pOam->unk_C = 0;
        
        DMA3_COPY_32(&sRestrictedLabDetachingPal_68181c[pOam->unk_C * PAL_ROW], PALRAM_OBJ + 3 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
    }

    if ((u16)(pOam->xPosition + 16) > 272 || pOam->yPosition < -16 || pOam->yPosition > 176)
    {
        pOam->type = 0;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9bdf8 | 94 | To document
 * 
 */
void unk_9bdf8(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        pOam->unk_6 = pOam->xPosition;
        pOam->unk_8 = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->unk_E++;
        pOam->xPosition = ((pOam -> unk_C * pOam->unk_E) >> 6) + pOam->unk_6;
        pOam->yPosition = ((pOam -> unk_A * pOam->unk_E) >> 6) + pOam->unk_8;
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
        pOam->type = 0;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9be8c | c8 | To document
 * 
 */
void unk_9be8c(struct MiscCutsceneOam* pOam)
{
    if (pOam->stage == 0)
    {
        DMA3_COPY_32(sRestrictedLabDetachingPal_68101c, PALRAM_BASE + 9 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        APPLY_DELTA_TIME_INC(pOam->timer);
        if (pOam->timer == CONVERT_SECONDS(2.f / 15))
        {
            pOam->timer = 0;
            pOam->unk_C++;
            if (pOam->unk_C > 14)
            {
                pOam->unk_C = 15;
                pOam->stage = 2;
            }
            DMA3_COPY_32(&sRestrictedLabDetachingPal_68101c[pOam->unk_C * PAL_ROW], PALRAM_BASE + 9 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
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
 * @brief 9bf54 | 64 | To document
 * 
 */
void unk_9bf54(struct MiscCutsceneOam* pOam)
{
    APPLY_DELTA_TIME_INC(pOam->timer);
    if (pOam->timer == 1)
    {
        pOam->timer = 0;
        MISC_CUTSCENE_DATA.unk_A += 2;
        if (MISC_CUTSCENE_DATA.unk_A > 160)
            MISC_CUTSCENE_DATA.unk_A = 160;
    }
    
    pOam->animationDurationCounter++;
    if (pOam->animationDurationCounter == 32)
        pOam->animationDurationCounter = 0;
    
    WRITE_16(REG_BG1HOFS, sRandomNumberTable[pOam->animationDurationCounter]);
    WRITE_16(REG_BG1VOFS, sRandomNumberTable[pOam->animationDurationCounter]);
}

/**
 * @brief 9bfb8 | 94 | To document
 * 
 */
void unk_9bfb8(struct MiscCutsceneOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        pOam->unk_6 = pOam->xPosition;
        pOam->unk_8 = pOam->yPosition;
        pOam->stage = 1;
    }
    else if (pOam->stage == 1)
    {
        pOam->unk_E++;
        pOam->xPosition = ((pOam -> unk_C * pOam->unk_E) >> 6) + pOam->unk_6;
        pOam->yPosition = ((pOam -> unk_A * pOam->unk_E) >> 6) + pOam->unk_8;
    }
    
    if ((u16)(pOam->xPosition + 16) > 272 || pOam->yPosition < -16 || pOam->yPosition > 176)
    {
        pOam->type = 0;
        pOam->isDrawn = FALSE;
    }
    
    frame = &pOam->pOam[pOam->currentAnimationFrame];
    if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
    {
        pOam->type = 0;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief 9c04c | 34 | To document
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
 * @brief 9c080 | 34 | To document
 * 
 */
u8 unk_9c080(u8 type, s16 xPosition, s16 yPosition, s16 arg3)
{
    u8 slot;

    slot = CutsceneRestrictedLabDetachingSetupOam(type, xPosition, yPosition);
    MISC_CUTSCENE_DATA.oam[slot].unk_C = arg3;
    
    return slot;
}

/**
 * @brief 9c0b4 | 3c | To document
 * 
 */
u8 unk_9c0b4(u8 type, s16 xPosition, s16 yPosition, s16 arg3, s16 arg4)
{
    u8 slot;

    slot = CutsceneRestrictedLabDetachingSetupOam(type, xPosition, yPosition);
    MISC_CUTSCENE_DATA.oam[slot].unk_A = arg4;
    MISC_CUTSCENE_DATA.oam[slot].unk_C = arg3;
    
    return slot;
}

/**
 * @brief 9c0f0 | 48 | Returns X and Y position of a restricted lab detaching cutscene OAM
 * 
 */
void CutsceneRestrictedLabDetachingGetPositionOfOamByType(u8 type, s16* pXPosition, s16* pYPosition)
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
    
    if (MISC_CUTSCENE_DATA.unk_A == 1)
    {
        MISC_CUTSCENE_DATA.unk_A = 0;
        
        DMA3_COPY_32(&sRestrictedLabDetachingPal_68101c[MISC_CUTSCENE_DATA.unk_C * PAL_ROW], PALRAM_BASE + 9 * PAL_ROW_SIZE, PAL_ROW_SIZE / sizeof(u32));
    }
}

/**
 * @brief 9c1bc | c | To document
 * 
 */
void unk_9c1bc(void)
{
    UpdateAudio();
}

