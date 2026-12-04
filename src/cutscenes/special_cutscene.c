#include "cutscenes/special_cutscene.h"
#include "fixed_point.h"

#include "oam.h"
#include "data/cutscene_data.h"
#include "data/generic_data.h"
#include "data/sprite_data.h"
#include "macros.h"
#include "globals.h"
#include "structs/cutscene.h"
#include "types.h"

/**
 * @brief 98C38 | 34 | Clears all the OAM in the cutscene data by setting the drawn flag to false
 */
void SpecialCutsceneClearOam(void)
{
    u8 i;

    for (i = 0; i < ARRAY_SIZE(CUTSCENE_DATA.oam); i++)
        CUTSCENE_DATA.oam[i].isDrawn = FALSE;
}

/**
 * @brief 98C6C | 3c | Enables all the OAM in the cutscene data that has a non-zero type by setting the drawn flag to true
 */
void SpecialCutsceneEnableOam(void)
{
    u8 i;

    for (i = 0; i < ARRAY_SIZE(CUTSCENE_DATA.oam); i++)
    {
        if (CUTSCENE_DATA.oam[i].type != 0)
            CUTSCENE_DATA.oam[i].isDrawn = TRUE;
    }
}

/**
 * @brief 98CA8 | 4c | Destroys all the OAM that has the specified type
 *
 * @param type The OAM type to destroy
 */
void SpecialCutsceneDestroyOamOfType(u8 type)
{
    u8 i;

    for (i = 0; i < ARRAY_SIZE(CUTSCENE_DATA.oam); i++)
    {
        if (CUTSCENE_DATA.oam[i].type != type)
            continue;

        CUTSCENE_DATA.oam[i].type = 0;
        CUTSCENE_DATA.oam[i].isDrawn = FALSE;
        break;
    }
}

/**
 * @brief 98CF4 | 58 | Processes all the OAM by calling their function
 */
void SpecialCutsceneProcessOam(void)
{
    u8 i;

    CUTSCENE_DATA.numberOfProcessedOam = 0;

    for (i = 0; i < ARRAY_SIZE(CUTSCENE_DATA.oam); i++)
    {
        if (CUTSCENE_DATA.oam[i].type == 0)
            continue;

        CUTSCENE_DATA.oam[i].pFunction(&CUTSCENE_DATA.oam[i]);
        CUTSCENE_DATA.numberOfProcessedOam++;
    }
}

/**
 * @brief 98D4C | 54 | Draws all the cutscene OAM
 */
void SpecialCutsceneDrawAllOam(void)
{
    u8 i;

    for (i = 0; i < ARRAY_SIZE(CUTSCENE_DATA.oam); i++)
    {
        if (CUTSCENE_DATA.oam[i].isDrawn)
            SpecialCutsceneDrawOam(&CUTSCENE_DATA.oam[i]);
    }

    ResetFreeOam();
    gNextOamSlot = 0;
    gCutsceneOamAffineIndex = 0;
}

/**
 * @brief 98DA0 | a04 | Draws a cutscene oam
 *
 * @param pOam The OAM to draw
 */
void SpecialCutsceneDrawOam(struct SpecialCutsceneOam* pOam)
{
    u16 xPosition; // 0x0
    u16 yPosition; // 0x4
    s16 xOffset; // 0x8
    s16 yOffset; // 0xC
    s16 tmpX; // 0x10
    s16 tmpY;

    s16 xScaling; // 0x14
    s16 yScaling; // 0x18
    s32 i; // 0x1C
    u16 partCount; // 0x20
    u32 unk_24; // 0x24
    boolu32 unk_28; // 0x28
    s16 unk_2C;
    s16 unk_30;

    const u16* src;

    const struct FrameData* pFrame;
    u16* dst;

    u16 part1;
    u16 part2;
    s32 offset;
    u8 affineOffset;

    s16 actualY;
    s16 actualX;
    s16 y;
    s16 x;
    s16 unk_2;
    s16 unk_3;
    s16 scaledX;
    s16 scaledY;
    u32 currentSlot;

    dst = (u16*)&gOamData[gNextOamSlot];
    pFrame = &pOam->pOam[pOam->currentAnimationFrame];

    if (pFrame->timer == pOam->animationDurationCounter)
    {
        pOam->currentAnimationFrame++;
        pOam->animationDurationCounter = 0;
        pFrame++;
    }

    if (pFrame->timer == 0)
    {
        pFrame -= pOam->currentAnimationFrame;
        pOam->currentAnimationFrame = 0;
    }

    src = pFrame->pFrame;
    partCount = *src++;

    if (pOam->affineMode == OAM_AFFINE_MODE_NORMAL)
    {
        for (i = 0; i < partCount; i++)
        {
            part1 = *src++;
            part2 = *src++;

            *dst++ = part1;
            *dst++ = part2;
            *dst++ = *src++;

            currentSlot = gNextOamSlot + i;
            if (pOam->xFlip == 1)
            {
                gOamData[currentSlot].split.xFlip ^= pOam->xFlip;

                offset = sCutsceneOamXFlipOffsets[gOamData[currentSlot].split.shape][gOamData[currentSlot].split.size] * 8;

                // Properly offset x position
                xPosition = (-(part2 + offset) + pOam->xPosition) & 0x1FF;
                yPosition = (pOam->yPosition + part1) & 0xFF;
            }
            else
            {
                yPosition = (pOam->yPosition + part1) & 0xFF;
                xPosition = (pOam->xPosition + part2) & 0x1FF;
            }

            gOamData[currentSlot].split.y = yPosition;
            gOamData[currentSlot].split.x = xPosition;

            gOamData[currentSlot].split.priority = pOam->priority;
            gOamData[currentSlot].split.paletteNum += pOam->palette;
            gOamData[currentSlot].split.tileNum += pOam->tileNumber;
            gOamData[currentSlot].split.objMode = pOam->objMode;
            gOamData[currentSlot].split.mosaic = pOam->mosaic;

            dst++;
        }
    }
    else if (pOam->affineMode == OAM_AFFINE_MODE_AFFINE)
    {
        xPosition = pOam->xPosition + 0x40;
        yPosition = pOam->yPosition + 0x40;

        if (!pOam->xFlip)
            xScaling = pOam->scaling;
        else
            xScaling = -pOam->scaling;

        if (!pOam->yFlip)
            yScaling = pOam->scaling;
        else
            yScaling = -pOam->scaling;

        unk_28 = FALSE;
        for (i = 0; i < partCount; i++)
        {
            part1 = *src++;
            part2 = *src++;

            *dst++ = part1;
            *dst++ = part2;
            *dst++ = *src++;

            currentSlot = gNextOamSlot + i;

            xOffset = PIXEL_TO_SUB_PIXEL(sCutsceneOamXFlipOffsets[gOamData[currentSlot].split.shape][gOamData[currentSlot].split.size]);
            yOffset = PIXEL_TO_SUB_PIXEL(sCutsceneOamYFlipOffsets[gOamData[currentSlot].split.shape][gOamData[currentSlot].split.size]);

            // Get current positions
            y = MOD_AND(part1 + yPosition, 256);
            x = MOD_AND(part2 + xPosition, 512);

            tmpX = x - xPosition + xOffset;
            tmpY = y - yPosition + yOffset;

            // Apply scaling
            tmpX = Q_24_8_TO_INT(tmpX * xScaling) - tmpX;
            tmpY = Q_24_8_TO_INT(tmpY * yScaling) - tmpY;

            if (gOamData[currentSlot].split.xFlip)
            {
                gOamData[currentSlot].split.xFlip = FALSE;
                unk_28 = TRUE;
                unk_24 = 1;
            }
            else
            {
                unk_24 = 0;
            }

            if (gOamData[currentSlot].split.yFlip)
            {
                gOamData[currentSlot].split.yFlip = FALSE;
                yScaling = -yScaling;
            }

            x += tmpX;
            y += tmpY;

            // Offset to 0;0 temporarly to apply the rotation
            unk_2 = x - xPosition + xOffset;
            unk_3 = y - yPosition + yOffset;

            // Rotation matrix
            x = Q_24_8_TO_INT(unk_2 * COS(pOam->rotation) - unk_3 * SIN(pOam->rotation));
            y = Q_24_8_TO_INT(unk_2 * SIN(pOam->rotation) + unk_3 * COS(pOam->rotation));

            x -= xOffset;
            y -= yOffset;

            // Rotated position + position
            gOamData[currentSlot].split.y = MOD_AND(y + yPosition - BLOCK_SIZE, 256);
            gOamData[currentSlot].split.x = MOD_AND(x + xPosition - BLOCK_SIZE, 512);

            if (unk_24 == 1)
                gOamData[currentSlot].split.x--;

            gOamData[currentSlot].split.affineMode = OAM_AFFINE_MODE_AFFINE;

            if ((gCutsceneOamAffineIndex + unk_24) & 0x10)
                gOamData[currentSlot].split.yFlip = TRUE;

            if ((gCutsceneOamAffineIndex + unk_24) & 0x8)
                gOamData[currentSlot].split.xFlip = TRUE;

            gOamData[currentSlot].split.matrixNum = (gCutsceneOamAffineIndex + unk_24) & 0x7;

            gOamData[currentSlot].split.priority = pOam->priority;
            gOamData[currentSlot].split.paletteNum += pOam->palette;
            gOamData[currentSlot].split.tileNum += pOam->tileNumber;
            gOamData[currentSlot].split.objMode = pOam->objMode;
            gOamData[currentSlot].split.mosaic = pOam->mosaic;

            dst++;
        }

        affineOffset = gCutsceneOamAffineIndex * 4;
        gOamData[affineOffset + 0].all.affineParam = FixedMultiplication(COS(pOam->rotation), FixedInverse(xScaling));
        gOamData[affineOffset + 1].all.affineParam = FixedMultiplication(SIN(pOam->rotation), FixedInverse(xScaling));
        gOamData[affineOffset + 2].all.affineParam = FixedMultiplication(-SIN(pOam->rotation), FixedInverse(yScaling));
        gOamData[affineOffset + 3].all.affineParam = FixedMultiplication(COS(pOam->rotation), FixedInverse(yScaling));

        gCutsceneOamAffineIndex++;

        if (unk_28 == 1)
        {
            affineOffset = gCutsceneOamAffineIndex * 4;
            gOamData[affineOffset + 0].all.affineParam = FixedMultiplication(COS(pOam->rotation), FixedInverse(-xScaling));
            gOamData[affineOffset + 1].all.affineParam = FixedMultiplication(SIN(pOam->rotation), FixedInverse(-xScaling));
            gOamData[affineOffset + 2].all.affineParam = FixedMultiplication(-SIN(pOam->rotation), FixedInverse(yScaling));
            gOamData[affineOffset + 3].all.affineParam = FixedMultiplication(COS(pOam->rotation), FixedInverse(yScaling));

            gCutsceneOamAffineIndex++;
        }
    }
    else if (pOam->affineMode == OAM_AFFINE_MODE_DOUBLE_SIZED)
    {
        xPosition = pOam->xPosition + 0x40;
        yPosition = pOam->yPosition + 0x40;

        if (!pOam->xFlip)
            xScaling = pOam->scaling;
        else
            xScaling = -pOam->scaling;

        if (!pOam->yFlip)
            yScaling = pOam->scaling;
        else
            yScaling = -pOam->scaling;

        for (i = 0; i < partCount; i++)
        {
            part1 = *src++;
            part2 = *src++;

            *dst++ = part1;
            *dst++ = part2;
            *dst++ = *src++;

            currentSlot = gNextOamSlot + i;

            unk_2C = PIXEL_TO_SUB_PIXEL(sCutsceneOamXFlipOffsets[gOamData[currentSlot].split.shape][gOamData[currentSlot].split.size]);
            unk_30 = PIXEL_TO_SUB_PIXEL(sCutsceneOamYFlipOffsets[gOamData[currentSlot].split.shape][gOamData[currentSlot].split.size]);

            // Get current positions
            y = MOD_AND(part1 + yPosition, 256);
            x = MOD_AND(part2 + xPosition, 512);

            tmpX = x - xPosition + unk_2C;
            tmpY = y - yPosition + unk_30;

            // Apply scaling
            tmpX = Q_24_8_TO_INT(tmpX * xScaling) - tmpX;
            tmpY = Q_24_8_TO_INT(tmpY * yScaling) - tmpY;

            if (gOamData[currentSlot].split.xFlip)
            {
                gOamData[currentSlot].split.xFlip = FALSE;
                xScaling = -xScaling;
            }

            if (gOamData[currentSlot].split.yFlip)
            {
                gOamData[currentSlot].split.yFlip = FALSE;
                yScaling = -yScaling;
            }

            x += tmpX;
            y += tmpY;

            // Offset to 0;0 temporarly to apply the rotation
            unk_2 = x - xPosition + unk_2C;
            unk_3 = y - yPosition + unk_30;

            // Rotation matrix
            x = Q_24_8_TO_INT(unk_2 * COS(pOam->rotation) - unk_3 * SIN(pOam->rotation));
            y = Q_24_8_TO_INT(unk_2 * SIN(pOam->rotation) + unk_3 * COS(pOam->rotation));

            x -= unk_2C * 2;
            y -= unk_30 * 2;

            // Rotated position + position
            gOamData[currentSlot].split.y = MOD_AND(y + yPosition - BLOCK_SIZE, 256);
            gOamData[currentSlot].split.x = MOD_AND(x + xPosition - BLOCK_SIZE, 512);

            gOamData[currentSlot].split.affineMode = OAM_AFFINE_MODE_DOUBLE_SIZED;

            if (gCutsceneOamAffineIndex & 0x10)
                gOamData[currentSlot].split.yFlip = TRUE;

            if (gCutsceneOamAffineIndex & 0x8)
                gOamData[currentSlot].split.xFlip = TRUE;

            gOamData[currentSlot].split.matrixNum = gCutsceneOamAffineIndex & 0x7;

            gOamData[currentSlot].split.priority = pOam->priority;
            gOamData[currentSlot].split.paletteNum += pOam->palette;
            gOamData[currentSlot].split.tileNum += pOam->tileNumber;
            gOamData[currentSlot].split.objMode = pOam->objMode;
            gOamData[currentSlot].split.mosaic = pOam->mosaic;

            dst++;
        }

        affineOffset = gCutsceneOamAffineIndex * 4;
        gOamData[affineOffset + 0].all.affineParam = FixedMultiplication(COS(pOam->rotation), FixedInverse(xScaling));
        gOamData[affineOffset + 1].all.affineParam = FixedMultiplication(SIN(pOam->rotation), FixedInverse(xScaling));
        gOamData[affineOffset + 2].all.affineParam = FixedMultiplication(-SIN(pOam->rotation), FixedInverse(yScaling));
        gOamData[affineOffset + 3].all.affineParam = FixedMultiplication(COS(pOam->rotation), FixedInverse(yScaling));

        gCutsceneOamAffineIndex++;
    }

    gNextOamSlot += partCount;
    pOam->animationDurationCounter++;
}

/**
 * @brief 997a4 | 108 | Setup for the new file intro
 */
void NewFileIntroInit(void)
{
    WRITE_16(REG_IME, FALSE);
    WRITE_16(REG_DISPSTAT, READ_16(REG_DISPSTAT) & ~DSTAT_IF_HBLANK);
    WRITE_16(REG_IE, READ_16(REG_IE) & ~IF_HBLANK);
    WRITE_16(REG_IME, TRUE);

    CallbackSetVBlank(SpecialCutsceneInitVBlank);

    WRITE_16(REG_BLDCNT, BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT);
    gWrittenToBldy = BLDY_MAX_VALUE;
    WRITE_16(REG_BLDY, BLDY_MAX_VALUE);

    gNextOamSlot = 0;
    ResetFreeOam();

    DMA3_FILL_32(0, &gNonGameplayRam, sizeof(gNonGameplayRam));
    DMA3_FILL_32(COLOR_WHITE, PALRAM_BASE, PAL_SIZE);
    SET_BACKDROP_COLOR(COLOR_BLACK);
    DMA3_FILL_32(0, VRAM_BASE, 0x10000);

    WRITE_16(REG_BG3CNT, 0);
    WRITE_16(REG_BG2CNT, 0);
    WRITE_16(REG_BG1CNT, 0);
    WRITE_16(REG_BG0CNT, 0);

    WRITE_16(REG_BG0HOFS, 0);
    WRITE_16(REG_BG0VOFS, 0);
    WRITE_16(REG_BG1HOFS, 0);
    WRITE_16(REG_BG1VOFS, 0);
    WRITE_16(REG_BG2HOFS, 0);
    WRITE_16(REG_BG2VOFS, 0);
    WRITE_16(REG_BG3HOFS, 0);
    WRITE_16(REG_BG3VOFS, 0);

    WRITE_16(REG_DISPCNT, 0);

    CallbackSetVBlank(NewFileIntroVBlank);
}

/**
 * @brief 998ac | 48 | Generates a random number for a special cutscene
 */
u8 SpecialCutsceneGetRandomNumber(void)
{
    gSpecialCutsceneRandomNumber.whole = 4 * gSpecialCutsceneRandomNumber.whole + gSpecialCutsceneRandomNumber.whole + 0x3573 + (gFrameCounter8Bit & 0xFFU);
    gSpecialCutsceneRandomNumber.split[1] += sRandomNumberTable[MOD_AND(gFrameCounter16Bit, ARRAY_SIZE(sRandomNumberTable))];

    return gSpecialCutsceneRandomNumber.split[1];
}

/**
 * @brief 998f4 | 4c | VBlank for new file intro init function
 */
void NewFileIntroVBlank(void)
{
    DMA3_COPY_32(gOamData, OAM_BASE, OAM_SIZE / sizeof(u32));

    WRITE_16(REG_BLDALPHA, C_16_2_8(gWrittenToBldalpha_Evb, gWrittenToBldalpha_Eva));
    WRITE_16(REG_BLDY, gWrittenToBldy);
}

/**
 * @brief 99940 | c | VBlank for special cutscene init functions
 */
void SpecialCutsceneInitVBlank(void)
{
    UpdateAudio();
}
