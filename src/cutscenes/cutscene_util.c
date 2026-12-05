#include "cutscenes/cutscene_util.h"

#include "globals.h"
#include "fixed_point.h"
#include "text.h"

#include "constants/text.h"

#include "data/cutscene_data.h"
#include "data/cutscenes/restricted_lab_detaching_data.h"
#include "data/generic_data.h"
#include "data/haze_data.h"

#include "structs/monologue.h"

/**
 * @brief 9c938 | c0 | Processes the text cursor in monologue cutscenes
 */
void CutsceneMonologueProcessCursor(struct MonologueOam* pOam)
{
    if (*MONOLOGUE_DATA.pText == CHAR_TERMINATOR)
    {
        pOam->type = 0;
        pOam->isDrawn = FALSE;
    }
    else if (*MONOLOGUE_DATA.pText == CHAR_NEWLINE)
    {
        pOam->xPosition = MONOLOGUE_DATA.textTileX * 8 + 12 + MONOLOGUE_DATA.indent;
        pOam->yPosition = MONOLOGUE_DATA.textTileY * 8 + 12;
    }
    else if (*MONOLOGUE_DATA.pText == CHAR_NEW_PAGE)
    {
        pOam->pOam = sMonologueCursorOam_Typing;
        pOam->xPosition = 290;
        pOam->animationDurationCounter = 0;
        pOam->currentAnimationFrame = 0;
        pOam->stage = 0;
    }
    else if (*MONOLOGUE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
    {
        if (pOam->stage == 0)
        {
            if (gChangedInput & KEY_A)
            {
                pOam->xPosition = 290;
                pOam->animationDurationCounter = 0;
                pOam->currentAnimationFrame = 0;
            }
            else
            {
                pOam->pOam = sMonologueCursorOam_NextPage;
                pOam->xPosition = 118;
                pOam->yPosition = MONOLOGUE_DATA.textTileY * 8 + 24;
                pOam->animationDurationCounter = 0;
                pOam->currentAnimationFrame = 0;
                pOam->stage = 1;
            }
        }
        else if (pOam->stage == 1)
        {
            if (gChangedInput & KEY_A)
            {
                pOam->pOam = sMonologueCursorOam_Typing;
                pOam->xPosition = 290;
                pOam->animationDurationCounter = 0;
                pOam->currentAnimationFrame = 0;
                pOam->stage = 0;
            }
        }
    }
    else
    {
        pOam->xPosition = MONOLOGUE_DATA.textTileX * 8 + 12 + MONOLOGUE_DATA.indent;
        pOam->yPosition = MONOLOGUE_DATA.textTileY * 8 + 12;
    }
}

/**
 * @brief 9c9f8 | a4 | Processes special text characters in monologue cutscenes
 */
boolu32 CutsceneMonologueProcessSpecialTextCharacters(void)
{
    boolu32 finished;

    finished = FALSE;

    if (gButtonInput & KEY_A)
        MONOLOGUE_DATA.unk_10 += 2;
    else
        MONOLOGUE_DATA.unk_10 += 1;

    if (*MONOLOGUE_DATA.pText == CHAR_TERMINATOR)
    {
        MONOLOGUE_DATA.unk_10 = 0;
        MONOLOGUE_DATA.unk_17 = 100;
        finished = TRUE;
    }
    else if (*MONOLOGUE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
    {
        if (gChangedInput & KEY_A)
        {
            MONOLOGUE_DATA.unk_17 = 1;
            MONOLOGUE_DATA.unk_10 = 0;
        }
        else
        {
            MONOLOGUE_DATA.unk_10 = 0;
        }
    }
    else if ((*MONOLOGUE_DATA.pText & CHAR_MASK) == CHAR_DELAY_MASK)
    {
        if ((*MONOLOGUE_DATA.pText & 0xFF) <= MONOLOGUE_DATA.unk_10)
        {
            MONOLOGUE_DATA.unk_17 = 1;
            MONOLOGUE_DATA.unk_10 = 0;
        }
    }
    else if (MONOLOGUE_DATA.unk_10 > 2)
    {
        MONOLOGUE_DATA.unk_17 = 1;
        MONOLOGUE_DATA.unk_10 = 0;
    }

    return finished;
}

/**
 * @brief 9ca9c | 1b0 | Processes the text in monologue cutscenes
 */
void CutsceneMonologueProcessText(void)
{
    u32* charDst;
    u32 charWidth;
    u16 i;

    if (*MONOLOGUE_DATA.pText == CHAR_TERMINATOR)
    {
        return;
    }
    else if (*MONOLOGUE_DATA.pText == CHAR_NEWLINE)
    {
        for (i = MONOLOGUE_DATA.textTileX + 1; i < MONOLOGUE_TEXT_TILES_PER_LINE; i++)
            MONOLOGUE_DATA.charPalOffsets1[i + MONOLOGUE_DATA.textTileY / 2 * MONOLOGUE_TEXT_TILES_PER_LINE] = -1;

        MONOLOGUE_DATA.textTileX = 0;
        MONOLOGUE_DATA.textTileY += 2; // Monologue text is 2 tiles tall
        MONOLOGUE_DATA.pText++;
        MONOLOGUE_DATA.indent = 0;
    }
    else if (*MONOLOGUE_DATA.pText == CHAR_NEW_PAGE)
    {
        DMA3_FILL_32(0, VRAM_BASE + 0x8000, 0x4800);

        MONOLOGUE_DATA.unk_6 = 0;
        MONOLOGUE_DATA.unk_4 = 0;
        MONOLOGUE_DATA.textTileY = 0;
        MONOLOGUE_DATA.textTileX = 0;
        MONOLOGUE_DATA.pText++;
        MONOLOGUE_DATA.indent = 0;

        DMA3_FILL_32(0, &MONOLOGUE_DATA.charPalOffsets1, sizeof(MONOLOGUE_DATA.charPalOffsets1));
        DMA3_FILL_32(0, &MONOLOGUE_DATA.charPalOffsets2, sizeof(MONOLOGUE_DATA.charPalOffsets2));

        DMA3_COPY_32(EWRAM_BASE, VRAM_BASE + 0xC800, 0x800 / sizeof(u32));
    }
    else if (*MONOLOGUE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
    {
        MONOLOGUE_DATA.pText++;
    }
    else if ((*MONOLOGUE_DATA.pText & CHAR_MASK) == CHAR_DELAY_MASK)
    {
        MONOLOGUE_DATA.pText++;
    }
    else
    {
        charDst = MONOLOGUE_DATA.textTileX * 0x20 + MONOLOGUE_DATA.textTileY * 0x400 + VRAM_BASE + 0x8000;
        charWidth = TextGetCharacterWidth(*MONOLOGUE_DATA.pText);
        TextDrawCharacter(*MONOLOGUE_DATA.pText, charDst, charWidth, MONOLOGUE_DATA.indent, 0);

        if (MONOLOGUE_DATA.textTileX < MONOLOGUE_TEXT_TILES_PER_LINE)
        {
            MONOLOGUE_DATA.charPalOffsets1[MONOLOGUE_DATA.textTileY / 2 * MONOLOGUE_TEXT_TILES_PER_LINE + MONOLOGUE_DATA.textTileX] = 4;

            MONOLOGUE_DATA.indent += charWidth;
            while (MONOLOGUE_DATA.indent > 7)
            {
                MONOLOGUE_DATA.indent -= 8;

                MONOLOGUE_DATA.textTileX++;
                if (MONOLOGUE_DATA.textTileX >= MONOLOGUE_TEXT_TILES_PER_LINE)
                    break;

                if (MONOLOGUE_DATA.indent != 0)
                    MONOLOGUE_DATA.charPalOffsets1[MONOLOGUE_DATA.textTileY / 2 * MONOLOGUE_TEXT_TILES_PER_LINE + MONOLOGUE_DATA.textTileX] = 4;
            }
        }

        MONOLOGUE_DATA.pText++;
    }
}

/**
 * @brief 9cc4c | 134 | To document
 */
void unk_9cc4c(void)
{
    u16 lineIndex;
    u16 currLine;
    u16 lineEnd;
    u32 offs;
    u16* pVram1;
    u16* pVram2;
    u32 val1a;
    u32 val2a;
    u16 val1;
    u16 val2;

    lineIndex = MONOLOGUE_DATA.unk_4;

    for (currLine = MONOLOGUE_DATA.unk_6 / 2; currLine <= MONOLOGUE_DATA.textTileY / 2; currLine++)
    {
        if (*MONOLOGUE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
        {
            if (MONOLOGUE_DATA.textTileX < MONOLOGUE_TEXT_TILES_PER_LINE)
                lineEnd =  MONOLOGUE_DATA.textTileX + 1;
            else
                lineEnd = MONOLOGUE_TEXT_TILES_PER_LINE;
        }
        else if (currLine == MONOLOGUE_DATA.textTileY / 2)
        {
            if (MONOLOGUE_DATA.textTileX < MONOLOGUE_TEXT_TILES_PER_LINE)
                lineEnd = MONOLOGUE_DATA.textTileX;
            else
                lineEnd = MONOLOGUE_TEXT_TILES_PER_LINE;
        }
        else
        {
            lineEnd = MONOLOGUE_TEXT_TILES_PER_LINE;
        }

        for (; lineIndex < lineEnd; lineIndex++)
        {
            if (MONOLOGUE_DATA.charPalOffsets2[lineIndex + currLine * MONOLOGUE_TEXT_TILES_PER_LINE] == 5)
            {
                MONOLOGUE_DATA.charPalOffsets2[lineIndex + currLine * MONOLOGUE_TEXT_TILES_PER_LINE] = 0;
                MONOLOGUE_DATA.charPalOffsets1[lineIndex + currLine * MONOLOGUE_TEXT_TILES_PER_LINE]--;
                if (MONOLOGUE_DATA.charPalOffsets1[lineIndex + currLine * MONOLOGUE_TEXT_TILES_PER_LINE] > 0)
                {
                    offs = lineIndex * 2 + currLine * 0x80;
                    pVram1 = VRAM_BASE + 0xC842 + offs;
                    pVram2 = VRAM_BASE + 0xC882 + offs;

                    val1a = *pVram1;
                    val2a = *pVram2;

                    val1 = val1a >> 12;
                    val2 = val2a >> 12;

                    val1--;
                    val2--;

                    *pVram1 = (val1 << 12) | (val1a & 0xFFF);
                    *pVram2 = (val2 << 12) | (val2a & 0xFFF);
                }
                else if (MONOLOGUE_DATA.charPalOffsets1[lineIndex + currLine * MONOLOGUE_TEXT_TILES_PER_LINE] == 0)
                {
                    MONOLOGUE_DATA.unk_6 = currLine * 2;
                    MONOLOGUE_DATA.unk_4 = lineIndex;
                }
                else
                {
                    MONOLOGUE_DATA.charPalOffsets1[lineIndex + currLine * MONOLOGUE_TEXT_TILES_PER_LINE] = -1;
                    break;
                }
            }
            else
            {
                MONOLOGUE_DATA.charPalOffsets2[lineIndex + currLine * MONOLOGUE_TEXT_TILES_PER_LINE]++;
            }
        }

        lineIndex = 0;
    }
}

/**
 * @brief 9cd80 | 58 | Fades in a monologue cutscene
 */
void CutsceneMonologueFadeIn(void)
{
    CutsceneMonologueProcessOam();
    CutsceneMonologueDrawAllOam();

    if (gWrittenToBldy != 0)
    {
        if (gWrittenToBldy > 11)
        {
            MONOLOGUE_DATA.fadeTimer++;
            if (MONOLOGUE_DATA.fadeTimer == 3)
            {
                MONOLOGUE_DATA.fadeTimer = 0;
                gWrittenToBldy--;
            }
        }
        else if (gWrittenToBldy > 6)
        {
            MONOLOGUE_DATA.fadeTimer++;
            if (MONOLOGUE_DATA.fadeTimer == 2)
            {
                MONOLOGUE_DATA.fadeTimer = 0;
                gWrittenToBldy--;
            }
        }
        else
        {
            gWrittenToBldy--;
        }
    }
}

/**
 * @brief 9cdd8 | 58 | Fades out a monologue cutscene
 */
void CutsceneMonologueFadeOut(void)
{
    CutsceneMonologueProcessOam();
    CutsceneMonologueDrawAllOam();

    if (gWrittenToBldy < BLDY_MAX_VALUE)
    {
        if (gWrittenToBldy < 6)
        {
            MONOLOGUE_DATA.fadeTimer++;
            if (MONOLOGUE_DATA.fadeTimer == 3)
            {
                MONOLOGUE_DATA.fadeTimer = 0;
                gWrittenToBldy++;
            }
        }
        else if (gWrittenToBldy < 11)
        {
            MONOLOGUE_DATA.fadeTimer++;
            if (MONOLOGUE_DATA.fadeTimer == 2)
            {
                MONOLOGUE_DATA.fadeTimer = 0;
                gWrittenToBldy++;
            }
        }
        else
        {
            gWrittenToBldy++;
        }
    }
}

/**
 * @brief 9ce30 | 44 | Processes all monologue cutscene OAMs by calling their functions
 */
void CutsceneMonologueProcessOam(void)
{
    u8 slot;

    for (slot = 0; slot < ARRAY_SIZE(MONOLOGUE_DATA.oam); slot++)
    {
        if (MONOLOGUE_DATA.oam[slot].type != 0)
            MONOLOGUE_DATA.oam[slot].pFunction(&MONOLOGUE_DATA.oam[slot]);
    }
}

/**
 * @brief 9ce74 | 4c | Draws all monologue cutscene OAMs
 */
void CutsceneMonologueDrawAllOam(void)
{
    u8 slot;

    for (slot = 0; slot < ARRAY_SIZE(MONOLOGUE_DATA.oam); slot++)
    {
        if (MONOLOGUE_DATA.oam[slot].isDrawn != FALSE)
            CutsceneMonologueDrawOam(&MONOLOGUE_DATA.oam[slot]);
    }

    ResetFreeOam();
    gNextOamSlot = 0;
}

/**
 * @brief 9cec0 | 188 | Draws a monologue cutscene OAM
 */
void CutsceneMonologueDrawOam(struct MonologueOam* pOam)
{
    u16* dst;
    const struct FrameData* frame;
    const u16* src;
    u16 partsCount;
    s32 i;
    u16 part1;
    u16 part2;
    u32 slot;
    u32 offset;
    u16 x;
    u16 y;

    dst = (u16*)&gOamData[gNextOamSlot];
    frame = &pOam->pOam[pOam->currentAnimationFrame];

    if (frame->timer == pOam->animationDurationCounter)
    {
        pOam->currentAnimationFrame++;
        pOam->animationDurationCounter = 0;
        frame++;
    }

    if (frame->timer == 0)
    {
        frame -= pOam->currentAnimationFrame;
        pOam->currentAnimationFrame = 0;
    }

    src = frame->pFrame;
    partsCount = *src++;

    for (i = 0; i < partsCount; i++)
    {
        part1 = *src++;
        part2 = *src++;

        *dst++ = part1;
        *dst++ = part2;
        *dst++ = *src++;

        slot = gNextOamSlot + i;

        if (pOam->xFlip == TRUE)
        {
            gOamData[slot].split.xFlip ^= TRUE;
            offset = sMiscCutsceneOamXFlipOffsets[gOamData[slot].split.shape][gOamData[slot].split.size] * 8 + part2;
            x = MOD_AND(pOam->xPosition - offset, 512);
            y = MOD_AND(part1 + pOam->yPosition, 256);
        }
        else
        {
            y = MOD_AND(part1 + pOam->yPosition, 256);
            x = MOD_AND(part2 + pOam->xPosition, 512);
        }

        gOamData[slot].split.y = y;
        gOamData[slot].split.x = x;
        gOamData[slot].split.priority = pOam->priority;
        gOamData[slot].split.paletteNum += pOam->palette;
        gOamData[slot].split.tileNum += pOam->tile;
        gOamData[slot].split.objMode = pOam->objMode;

        dst++;
    }

    gNextOamSlot += partsCount;
    pOam->animationDurationCounter++;
}

/**
 * @brief 9d048 | 54 | Resets a monologue cutscene OAM
 */
void CutsceneMonologueResetOam(u8 slot)
{
    MONOLOGUE_DATA.oam[slot].currentAnimationFrame = 0;
    MONOLOGUE_DATA.oam[slot].animationDurationCounter = 0;
    MONOLOGUE_DATA.oam[slot].stage = 0;
    MONOLOGUE_DATA.oam[slot].objMode = 0;
    MONOLOGUE_DATA.oam[slot].priority = 0;
    MONOLOGUE_DATA.oam[slot].xFlip = FALSE;
    MONOLOGUE_DATA.oam[slot].palette = 0;
    MONOLOGUE_DATA.oam[slot].tile = 0;
}

/**
 * @brief 9d09c | 4 | Empty OAM update function for elevator monologue cutscenes
 */
void CutsceneElevatorMonologueProcessOam_Empty(struct MonologueOam* pOam)
{
    return;
}

/**
 * @brief 9d0a0 | 124 | Sets up a power bomb window for a cutscene? (unused)
 */
void unk_9d0a0(void)
{
    s16 startScanline;
    s16 endScanline;
    u16 i;
    const s16* src;
    s16* dst;
    s16 scanline;
    s16 left;
    s16 right;

    DMA3_COPY_32(EWRAM_BASE + 0x1000, EWRAM_BASE + 0x2000, 0x54);

    startScanline = MISC_CUTSCENE_DATA.unk_E - MISC_CUTSCENE_DATA.palTransferFlag;
    endScanline = MISC_CUTSCENE_DATA.unk_E + MISC_CUTSCENE_DATA.palTransferFlag;

    if (startScanline < 0)
    {
        i = -startScanline;
        if (i > MISC_CUTSCENE_DATA.palTransferFlag * 2)
            startScanline = SCREEN_SIZE_Y + 1;
        else
            startScanline = 0;
    }
    else
    {
        i = 0;
    }

    if (endScanline >= SCREEN_SIZE_Y)
        endScanline = SCREEN_SIZE_Y;

    src = sHaze_PowerBomb_WindowValuesPointers[MISC_CUTSCENE_DATA.palTransferFlag];
    dst = (s16*)(EWRAM_BASE + 0x1000);

    for (scanline = 0; scanline < startScanline; dst++, scanline++)
        *dst = 0;

    for (; scanline <= endScanline; dst++, i++, scanline++)
    {
        left = MISC_CUTSCENE_DATA.palIndex + src[i * 2 + 1];
        right = MISC_CUTSCENE_DATA.palIndex + src[i * 2 + 0];

        if (left < 0)
            left = 0;

        if (right > SCREEN_SIZE_X)
            right = SCREEN_SIZE_X;

        *dst = C_16_2_8_(left, right);
    }

    for (; scanline < SCREEN_SIZE_Y; dst++, scanline++)
        *dst = 0;
}

/**
 * @brief 9d1c4 | 20 | VBlank function related to the function above (unused)
 */
void unk_9d1c4(void)
{
    s16 vCount;

    vCount = READ_16(REG_VCOUNT);
    WRITE_16(REG_WIN0H, ((u16*)(EWRAM_BASE + 0x2000))[vCount]);
}

/**
 * @brief 9d1e4 | 44 | Destroys a monologue cutscene OAM of a given type
 */
void CutsceneMonologueDestroyOamOfType(u8 type)
{
    u8 slot;

    for (slot = 0; slot < ARRAY_SIZE(MISC_CUTSCENE_DATA.oam); slot++)
    {
        if (MISC_CUTSCENE_DATA.oam[slot].type != type)
            continue;

        MISC_CUTSCENE_DATA.oam[slot].type = 0;
        MISC_CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        break;
    }
}

/**
 * @brief 9d228 | 20 | Fades in a cutscene
 */
void CutsceneFadeIn(void)
{
    CutsceneProcessOam();
    CutsceneDrawAllOam();

    if (gWrittenToBldy != 0)
        gWrittenToBldy--;
}

/**
 * @brief 9d248 | 20 | Fades out a cutscene
 */
void CutsceneFadeOut(void)
{
    CutsceneProcessOam();
    CutsceneDrawAllOam();

    if (gWrittenToBldy < BLDY_MAX_VALUE)
        gWrittenToBldy++;
}

/**
 * @brief 9d268 | 44 | Destroys a cutscene OAM of a given type
 */
void CutsceneDestroyOamOfType(u8 type)
{
    u8 slot;

    for (slot = 0; slot < ARRAY_SIZE(MISC_CUTSCENE_DATA.oam); slot++)
    {
        if (MISC_CUTSCENE_DATA.oam[slot].type != type)
            continue;

        MISC_CUTSCENE_DATA.oam[slot].type = 0;
        MISC_CUTSCENE_DATA.oam[slot].isDrawn = FALSE;
        break;
    }
}

/**
 * @brief 9d2ac | 48 | Processes all cutscene OAMs by calling their functions
 */
void CutsceneProcessOam(void)
{
    u8 slot;

    MISC_CUTSCENE_DATA.processedOamCount = 0;

    for (slot = 0; slot < ARRAY_SIZE(MISC_CUTSCENE_DATA.oam); slot++)
    {
        if (MISC_CUTSCENE_DATA.oam[slot].type != 0)
        {
            MISC_CUTSCENE_DATA.oam[slot].pFunction(&MISC_CUTSCENE_DATA.oam[slot]);
            MISC_CUTSCENE_DATA.processedOamCount++;
        }
    }
}

/**
 * @brief 9d2f4 | 4c | Draws all cutscene OAMs
 */
void CutsceneDrawAllOam(void)
{
    u8 slot;

    for (slot = 0; slot < ARRAY_SIZE(MISC_CUTSCENE_DATA.oam); slot++)
    {
        if (MISC_CUTSCENE_DATA.oam[slot].isDrawn != FALSE)
            CutsceneDrawOam(&MISC_CUTSCENE_DATA.oam[slot]);
    }

    ResetFreeOam();
    gNextOamSlot = 0;
    gCutsceneOamAffineIndex = 0;
}

/**
 * @brief 9d340 | 830 | Draws a cutscene OAM
 */
void CutsceneDrawOam(struct MiscCutsceneOam* pOam)
{
    u16* dst;
    const struct FrameData* frame;
    const u16* src;
    u16 part1;
    u16 part2;
    u32 slot;
    u32 offset;
    s16 x;
    s16 y;
    s16 xRot;
    s16 yRot;
    u8 affineOffset;

    // Stack variables, order matters for matching asm
    u16 xPosition;
    u16 yPosition;
    s16 sp_8;
    s16 xScaling;
    s16 yScaling;
    s32 i;
    u16 partsCount;
    s16 xOffset;
    s16 yOffset;
    s16 tmpX;
    s16 tmpY;

    dst = (u16*)&gOamData[gNextOamSlot];
    frame = &pOam->pOam[pOam->currentAnimationFrame];

    if (frame->timer == pOam->animationDurationCounter)
    {
        pOam->currentAnimationFrame++;
        pOam->animationDurationCounter = 0;
        frame++;
    }

    if (frame->timer == 0)
    {
        frame -= pOam->currentAnimationFrame;
        pOam->currentAnimationFrame = 0;
    }

    src = frame->pFrame;
    partsCount = *src++;

    if (pOam->affineMode == OAM_AFFINE_MODE_NORMAL)
    {
        for (i = 0; i < partsCount; i++)
        {
            part1 = *src++;
            part2 = *src++;

            *dst++ = part1;
            *dst++ = part2;
            *dst++ = *src++;

            slot = gNextOamSlot + i;

            if (pOam->xFlip == TRUE)
            {
                gOamData[slot].split.xFlip ^= TRUE;
                offset = part2 + sCutsceneOamXFlipOffsets[gOamData[slot].split.shape][gOamData[slot].split.size] * 8;
                xPosition = MOD_AND((-offset) + pOam->xPosition, 512);
                yPosition = MOD_AND(part1 + pOam->yPosition, 256);
            }
            else
            {
                yPosition = MOD_AND(part1 + pOam->yPosition, 256);
                xPosition = MOD_AND(part2 + pOam->xPosition, 512);
            }

            gOamData[slot].split.y = yPosition;
            gOamData[slot].split.x = xPosition;
            gOamData[slot].split.priority = pOam->priority;
            gOamData[slot].split.paletteNum += pOam->palette;
            gOamData[slot].split.tileNum += pOam->tile;
            gOamData[slot].split.objMode = pOam->objMode;

            dst++;
        }
    }
    else if (pOam->affineMode == OAM_AFFINE_MODE_AFFINE)
    {
        xPosition = pOam->xPosition + BLOCK_SIZE;
        yPosition = pOam->yPosition + BLOCK_SIZE;

        if (!pOam->xFlip)
            xScaling = pOam->scaling;
        else
            xScaling = -pOam->scaling;

        if (!pOam->yFlip)
            yScaling = pOam->scaling;
        else
            yScaling = -pOam->scaling;

        for (i = 0; i < partsCount; i++)
        {
            part1 = *src++;
            part2 = *src++;

            *dst++ = part1;
            *dst++ = part2;
            *dst++ = *src++;

            slot = gNextOamSlot + i;

            xOffset = PIXEL_TO_SUB_PIXEL(sCutsceneOamXFlipOffsets[gOamData[slot].split.shape][gOamData[slot].split.size]);
            yOffset = PIXEL_TO_SUB_PIXEL(sCutsceneOamYFlipOffsets[gOamData[slot].split.shape][gOamData[slot].split.size]);

            // Get current positions
            y = MOD_AND(part1 + yPosition, 256);
            x = MOD_AND(part2 + xPosition, 512);

            tmpX = x - xPosition + xOffset;
            tmpY = y - yPosition + yOffset;

            // Apply scaling
            sp_8 = Q_24_8_TO_INT(tmpX * xScaling) - tmpX;
            tmpY = Q_24_8_TO_INT(tmpY * yScaling) - tmpY;

            if (gOamData[slot].split.xFlip)
            {
                gOamData[slot].split.xFlip = FALSE;
                xScaling = -xScaling;
            }

            if (gOamData[slot].split.yFlip)
            {
                gOamData[slot].split.yFlip = FALSE;
                yScaling = -yScaling;
            }

            x += sp_8;
            y += tmpY;

            // Offset to 0;0 temporarily to apply the rotation
            xRot = x - xPosition + xOffset;
            yRot = y - yPosition + yOffset;

            // Rotation matrix
            x = Q_24_8_TO_INT(xRot * COS(pOam->rotation) - yRot * SIN(pOam->rotation));
            y = Q_24_8_TO_INT(xRot * SIN(pOam->rotation) + yRot * COS(pOam->rotation));

            x -= xOffset;
            y -= yOffset;

            // Rotated position + position
            gOamData[slot].split.y = MOD_AND(y + yPosition - BLOCK_SIZE, 256);
            gOamData[slot].split.x = MOD_AND(x + xPosition - BLOCK_SIZE, 512);

            gOamData[slot].split.affineMode = OAM_AFFINE_MODE_AFFINE;

            if (gCutsceneOamAffineIndex & 0x10)
                gOamData[slot].split.yFlip = TRUE;

            if (gCutsceneOamAffineIndex & 0x8)
                gOamData[slot].split.xFlip = TRUE;

            gOamData[slot].split.matrixNum = MOD_AND(gCutsceneOamAffineIndex, 8);
            gOamData[slot].split.priority = pOam->priority;
            gOamData[slot].split.paletteNum += pOam->palette;
            gOamData[slot].split.tileNum += pOam->tile;
            gOamData[slot].split.objMode = pOam->objMode;

            dst++;
        }

        affineOffset = gCutsceneOamAffineIndex * 4;
        gOamData[affineOffset + 0].all.affineParam = FixedMultiplication(COS(pOam->rotation), FixedInverse(xScaling));
        gOamData[affineOffset + 1].all.affineParam = FixedMultiplication(SIN(pOam->rotation), FixedInverse(xScaling));
        gOamData[affineOffset + 2].all.affineParam = FixedMultiplication(-SIN(pOam->rotation), FixedInverse(yScaling));
        gOamData[affineOffset + 3].all.affineParam = FixedMultiplication(COS(pOam->rotation), FixedInverse(yScaling));

        gCutsceneOamAffineIndex++;
    }
    else if (pOam->affineMode == OAM_AFFINE_MODE_DOUBLE_SIZED)
    {
        xPosition = pOam->xPosition + BLOCK_SIZE;
        yPosition = pOam->yPosition + BLOCK_SIZE;

        if (!pOam->xFlip)
            xScaling = pOam->scaling;
        else
            xScaling = -pOam->scaling;

        if (!pOam->yFlip)
            yScaling = pOam->scaling;
        else
            yScaling = -pOam->scaling;

        for (i = 0; i < partsCount; i++)
        {
            part1 = *src++;
            part2 = *src++;

            *dst++ = part1;
            *dst++ = part2;
            *dst++ = *src++;

            slot = gNextOamSlot + i;

            xOffset = PIXEL_TO_SUB_PIXEL(sCutsceneOamXFlipOffsets[gOamData[slot].split.shape][gOamData[slot].split.size]);
            yOffset = PIXEL_TO_SUB_PIXEL(sCutsceneOamYFlipOffsets[gOamData[slot].split.shape][gOamData[slot].split.size]);

            // Get current positions
            y = MOD_AND(part1 + yPosition, 256);
            x = MOD_AND(part2 + xPosition, 512);

            tmpX = x - xPosition + xOffset;
            tmpY = y - yPosition + yOffset;

            // Apply scaling
            sp_8 = Q_24_8_TO_INT(tmpX * xScaling) - tmpX;
            tmpY = Q_24_8_TO_INT(tmpY * yScaling) - tmpY;

            if (gOamData[slot].split.xFlip)
            {
                gOamData[slot].split.xFlip = FALSE;
                xScaling = -xScaling;
            }

            if (gOamData[slot].split.yFlip)
            {
                gOamData[slot].split.yFlip = FALSE;
                yScaling = -yScaling;
            }

            x += sp_8;
            y += tmpY;

            // Offset to 0;0 temporarily to apply the rotation
            xRot = x - xPosition + xOffset;
            yRot = y - yPosition + yOffset;

            // Rotation matrix
            x = Q_24_8_TO_INT(xRot * COS(pOam->rotation) - yRot * SIN(pOam->rotation));
            y = Q_24_8_TO_INT(xRot * SIN(pOam->rotation) + yRot * COS(pOam->rotation));

            x -= xOffset * 2;
            y -= yOffset * 2;

            // Rotated position + position
            gOamData[slot].split.y = MOD_AND(y + yPosition - BLOCK_SIZE, 256);
            gOamData[slot].split.x = MOD_AND(x + xPosition - BLOCK_SIZE, 512);

            gOamData[slot].split.affineMode = OAM_AFFINE_MODE_DOUBLE_SIZED;

            if (gCutsceneOamAffineIndex & 0x10)
                gOamData[slot].split.yFlip = TRUE;

            if (gCutsceneOamAffineIndex & 0x8)
                gOamData[slot].split.xFlip = TRUE;

            gOamData[slot].split.matrixNum = MOD_AND(gCutsceneOamAffineIndex, 8);
            gOamData[slot].split.priority = pOam->priority;
            gOamData[slot].split.paletteNum += pOam->palette;
            gOamData[slot].split.tileNum += pOam->tile;
            gOamData[slot].split.objMode = pOam->objMode;

            dst++;
        }

        affineOffset = gCutsceneOamAffineIndex * 4;
        gOamData[affineOffset + 0].all.affineParam = FixedMultiplication(COS(pOam->rotation), FixedInverse(xScaling));
        gOamData[affineOffset + 1].all.affineParam = FixedMultiplication(SIN(pOam->rotation), FixedInverse(xScaling));
        gOamData[affineOffset + 2].all.affineParam = FixedMultiplication(-SIN(pOam->rotation), FixedInverse(yScaling));
        gOamData[affineOffset + 3].all.affineParam = FixedMultiplication(COS(pOam->rotation), FixedInverse(yScaling));

        gCutsceneOamAffineIndex++;
    }

    gNextOamSlot += partsCount;
    pOam->animationDurationCounter++;
}

/**
 * @brief 9db70 | 4 | Empty cutscene OAM update function
 */
void CutsceneProcessOam_Empty(struct MiscCutsceneOam* pOam)
{
    return;
}
