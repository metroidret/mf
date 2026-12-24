#include "cutscenes/special_cutscene.h"

#include "fixed_point.h"
#include "globals.h"
#include "macros.h"
#include "oam.h"
#include "text.h"
#include "types.h"

#include "constants/text.h"

#include "data/cutscene_data.h"
#include "data/generic_data.h"
#include "data/haze_data.h"
#include "data/sprite_data.h"

#include "structs/cutscene.h"

#define VRAM_TILES_PER_LINE 32

/**
 * @brief 97dd0 | d8 | Checks if a new file intro monologue has ended
 */
boolu32 NewFileIntroCheckMonologueEnded(void)
{
    boolu32 finished;

    finished = FALSE;

    CUTSCENE_DATA.unk_20C++;

    if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
    {
        CUTSCENE_DATA.unk_20C = 0;
        CUTSCENE_DATA.unk_213 = 100;
        finished = TRUE;
    }
    else if (*CUTSCENE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
    {
        CUTSCENE_DATA.unk_20C = 0;

        if (CUTSCENE_DATA.unk_218 == 1)
        {
            CUTSCENE_DATA.pText++;
            CUTSCENE_DATA.unk_213 = CUTSCENE_DATA.unk_218;

            if (*CUTSCENE_DATA.pText == CHAR_NEW_PAGE)
            {
                CUTSCENE_DATA.unk_218 = 2;
            }
            else if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
            {
                CUTSCENE_DATA.unk_218 = 3;
            }
            else if (*CUTSCENE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
            {
                CUTSCENE_DATA.unk_218 = 4;

                CUTSCENE_DATA.pText++;
                if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
                    CUTSCENE_DATA.unk_218 = 3;
            }
            else
            {
                CUTSCENE_DATA.unk_218 = 0;
            }
        }
    }
    else if ((*CUTSCENE_DATA.pText & CHAR_MASK) == CHAR_DELAY_MASK)
    {
        if ((*CUTSCENE_DATA.pText & 0xFF) <= CUTSCENE_DATA.unk_20C)
        {
            CUTSCENE_DATA.unk_213 = 1;
            CUTSCENE_DATA.unk_20C = 0;
        }
    }
    else if (CUTSCENE_DATA.unk_20C > 2)
    {
        CUTSCENE_DATA.unk_213 = 1;
        CUTSCENE_DATA.unk_20C = 0;
    }

    return finished;
}

/**
 * @brief 97ea8 | d8 | Checks if an ending monologue has ended
 */
boolu32 EndingCheckMonologueEnded(void)
{
    boolu32 finished;

    finished = FALSE;

    CUTSCENE_DATA.unk_20C++;

    if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
    {
        CUTSCENE_DATA.unk_20C = 0;
        CUTSCENE_DATA.unk_213 = 100;
        finished = TRUE;
    }
    else if (*CUTSCENE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
    {
        CUTSCENE_DATA.unk_20C = 0;

        if (CUTSCENE_DATA.unk_218 == 1)
        {
            CUTSCENE_DATA.pText++;
            CUTSCENE_DATA.unk_213 = CUTSCENE_DATA.unk_218;

            if (*CUTSCENE_DATA.pText == CHAR_NEW_PAGE)
            {
                CUTSCENE_DATA.unk_218 = 2;
            }
            else if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
            {
                CUTSCENE_DATA.unk_218 = 3;
            }
            else if (*CUTSCENE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
            {
                CUTSCENE_DATA.unk_218 = 4;

                CUTSCENE_DATA.pText++;
                if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
                    CUTSCENE_DATA.unk_218 = 3;
            }
            else
            {
                CUTSCENE_DATA.unk_218 = 0;
            }
        }
    }
    else if ((*CUTSCENE_DATA.pText & CHAR_MASK) == CHAR_DELAY_MASK)
    {
        if ((*CUTSCENE_DATA.pText & 0xFF) <= CUTSCENE_DATA.unk_20C)
        {
            CUTSCENE_DATA.unk_213 = 1;
            CUTSCENE_DATA.unk_20C = 0;
        }
    }
    else if (CUTSCENE_DATA.unk_20C > 3)
    {
        CUTSCENE_DATA.unk_213 = 1;
        CUTSCENE_DATA.unk_20C = 0;
    }

    return finished;
}

/**
 * @brief 97f80 | 1d8 | Processes a special cutscene monologue
 */
void SpecialCutsceneProcessMonologue(void)
{
    u16 i;
    u32* charDst;
    u32 charWidth;

    if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
    {
        return;
    }
    else if (*CUTSCENE_DATA.pText == CHAR_NEWLINE)
    {
        for (i = CUTSCENE_DATA.textTileX + 1; i < MONOLOGUE_TEXT_TILES_PER_LINE; i++)
            CUTSCENE_DATA.charPalOffsets1[i + CUTSCENE_DATA.textTileY / 2 * MONOLOGUE_TEXT_TILES_PER_LINE] = -1;

        CUTSCENE_DATA.textTileX = 0;
        CUTSCENE_DATA.textTileY += 2;
        CUTSCENE_DATA.pText++;
        CUTSCENE_DATA.indent = 0;
    }
    else if (*CUTSCENE_DATA.pText == CHAR_NEW_PAGE)
    {
        DMA3_FILL_32(0, VRAM_BASE, 0x4800);

        CUTSCENE_DATA.textTileStartY = 0;
        CUTSCENE_DATA.textTileStartX = 0;
        CUTSCENE_DATA.textTileY = 0;
        CUTSCENE_DATA.textTileX = 0;
        CUTSCENE_DATA.pText++;
        CUTSCENE_DATA.indent = 0;

        DMA3_FILL_32(0, &CUTSCENE_DATA.charPalOffsets1, sizeof(CUTSCENE_DATA.charPalOffsets1));
        DMA3_FILL_32(0, &CUTSCENE_DATA.charPalOffsets2, sizeof(CUTSCENE_DATA.charPalOffsets2));

        DMA3_COPY_32(EWRAM_BASE, VRAM_BASE + 0x4800, 0x800 / sizeof(u32));
    }
    else if (*CUTSCENE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
    {
        CUTSCENE_DATA.textTileX++;
    }
    else if ((*CUTSCENE_DATA.pText & CHAR_MASK) == CHAR_DELAY_MASK)
    {
        CUTSCENE_DATA.pText++;
    }
    else
    {
        charDst = CUTSCENE_DATA.textTileX * 0x20 + CUTSCENE_DATA.textTileY * 0x400 + VRAM_BASE;
        charWidth = TextGetCharacterWidth(*CUTSCENE_DATA.pText);
        TextDrawCharacter(*CUTSCENE_DATA.pText, charDst, charWidth, CUTSCENE_DATA.indent, 0);

        if (CUTSCENE_DATA.textTileX < MONOLOGUE_TEXT_TILES_PER_LINE)
        {
            CUTSCENE_DATA.charPalOffsets1[CUTSCENE_DATA.textTileY / 2 * MONOLOGUE_TEXT_TILES_PER_LINE + CUTSCENE_DATA.textTileX] = 4;

            CUTSCENE_DATA.indent += charWidth;
            while (CUTSCENE_DATA.indent > 7)
            {
                CUTSCENE_DATA.indent -= 8;

                CUTSCENE_DATA.textTileX++;
                if (CUTSCENE_DATA.textTileX >= MONOLOGUE_TEXT_TILES_PER_LINE)
                    break;

                if (CUTSCENE_DATA.indent != 0)
                    CUTSCENE_DATA.charPalOffsets1[CUTSCENE_DATA.textTileY / 2 * MONOLOGUE_TEXT_TILES_PER_LINE + CUTSCENE_DATA.textTileX] = 4;
            }
        }

        CUTSCENE_DATA.pText++;
    }
}

/**
 * @brief 98158 | 134 | Processes the monologue text color fading effect by modifying the text tilemap
 */
void SpecialCutsceneProcessMonologueTextColorFade(void)
{
    u16 lineIndex;
    u16 lineEnd;
    u32 offset;
    u16* pTmEntry1;
    u16* pTmEntry2;
    u32 tmEntry1;
    u32 tmEntry2;
    u16 palette1;
    u16 palette2;
    u16 currLine;

    lineIndex = CUTSCENE_DATA.textTileStartX;

    for (currLine = CUTSCENE_DATA.textTileStartY / 2; currLine <= CUTSCENE_DATA.textTileY / 2; currLine++)
    {
        if (*CUTSCENE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
        {
            if (CUTSCENE_DATA.textTileX < MONOLOGUE_TEXT_TILES_PER_LINE)
                lineEnd =  CUTSCENE_DATA.textTileX + 1;
            else
                lineEnd = MONOLOGUE_TEXT_TILES_PER_LINE;
        }
        else if (currLine == CUTSCENE_DATA.textTileY / 2)
        {
            if (CUTSCENE_DATA.textTileX < MONOLOGUE_TEXT_TILES_PER_LINE)
                lineEnd = CUTSCENE_DATA.textTileX;
            else
                lineEnd = MONOLOGUE_TEXT_TILES_PER_LINE;
        }
        else
        {
            lineEnd = MONOLOGUE_TEXT_TILES_PER_LINE;
        }

        for (; lineIndex < lineEnd; lineIndex++)
        {
            if (CUTSCENE_DATA.charPalOffsets2[lineIndex + currLine * MONOLOGUE_TEXT_TILES_PER_LINE] == 5)
            {
                CUTSCENE_DATA.charPalOffsets2[lineIndex + currLine * MONOLOGUE_TEXT_TILES_PER_LINE] = 0;
                CUTSCENE_DATA.charPalOffsets1[lineIndex + currLine * MONOLOGUE_TEXT_TILES_PER_LINE]--;

                if (CUTSCENE_DATA.charPalOffsets1[lineIndex + currLine * MONOLOGUE_TEXT_TILES_PER_LINE] > 0)
                {
                    offset = lineIndex * 2 + currLine * 0x80;

                    // Get pointers to the tilemap entries for the character
                    pTmEntry1 = VRAM_BASE + 0x4842 + offset; // Upper tile
                    pTmEntry2 = VRAM_BASE + 0x4882 + offset; // Lower tile

                    // Get tilemap entries
                    tmEntry1 = *pTmEntry1;
                    tmEntry2 = *pTmEntry2;

                    // Extract the palette components
                    palette1 = tmEntry1 >> 12;
                    palette2 = tmEntry2 >> 12;

                    palette1--;
                    palette2--;

                    // Write back the modified tilemap entries
                    *pTmEntry1 = (palette1 << 12) | (tmEntry1 & 0xFFF);
                    *pTmEntry2 = (palette2 << 12) | (tmEntry2 & 0xFFF);
                }
                else if (CUTSCENE_DATA.charPalOffsets1[lineIndex + currLine * MONOLOGUE_TEXT_TILES_PER_LINE] == 0)
                {
                    CUTSCENE_DATA.textTileStartX = lineIndex;
                    CUTSCENE_DATA.textTileStartY = currLine * 2;
                }
                else
                {
                    CUTSCENE_DATA.charPalOffsets1[lineIndex + currLine * MONOLOGUE_TEXT_TILES_PER_LINE] = -1;
                    break;
                }
            }
            else
            {
                CUTSCENE_DATA.charPalOffsets2[lineIndex + currLine * MONOLOGUE_TEXT_TILES_PER_LINE]++;
            }
        }

        lineIndex = 0;
    }
}

/**
 * @brief 9828c | 220 | Processes Adam's text in the ending cutscene
 */
boolu32 EndingProcessAdamText(void)
{
    boolu32 finished;
    u32* charDst;
    u32 charWidth;

    finished = FALSE;

    CUTSCENE_DATA.unk_20C++;

    if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
    {
        if (CUTSCENE_DATA.unk_20C > 15)
        {
            CUTSCENE_DATA.unk_20C = 0;

            DMA3_FILL_32(0, VRAM_BASE + 0xD000, 0x1000);

            CUTSCENE_DATA.textTileY = 0;
            CUTSCENE_DATA.textTileX = 0;
            CUTSCENE_DATA.indent = 0;
            finished = TRUE;
        }
    }
    else if (*CUTSCENE_DATA.pText == CHAR_NEWLINE)
    {
        if (CUTSCENE_DATA.textTileY < 2)
        {
            if (CUTSCENE_DATA.unk_20C > 5)
            {
                CUTSCENE_DATA.unk_20C = 0;
                CUTSCENE_DATA.textTileY = 2;
                CUTSCENE_DATA.textTileX = 0;
                CUTSCENE_DATA.indent = 0;
                CUTSCENE_DATA.pText++;
            }
        }
        else if (CUTSCENE_DATA.unk_20C > 125)
        {
            CUTSCENE_DATA.unk_20C = 0;
            CUTSCENE_DATA.textTileY = 0;
            CUTSCENE_DATA.textTileX = 0;
            CUTSCENE_DATA.indent = 0;
            CUTSCENE_DATA.pText++;

            DMA3_FILL_32(0, VRAM_BASE + 0xD000, 0x1000);
        }
    }
    else if (*CUTSCENE_DATA.pText == CHAR_NEW_PAGE)
    {
        if (CUTSCENE_DATA.unk_20C > 15)
        {
            CUTSCENE_DATA.unk_20C = 0;

            DMA3_FILL_32(0, VRAM_BASE + 0xD000, 0x1000);

            CUTSCENE_DATA.textTileY = 0;
            CUTSCENE_DATA.textTileX = 0;
            CUTSCENE_DATA.pText++;
            CUTSCENE_DATA.indent = 0;
        }
    }
    else if (*CUTSCENE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
    {
        CUTSCENE_DATA.unk_20C = 0;

        if (CUTSCENE_DATA.unk_218 == 1)
        {
            CUTSCENE_DATA.pText++;

            if (*CUTSCENE_DATA.pText == CHAR_NEW_PAGE)
                CUTSCENE_DATA.unk_218 = 2;
            else if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
                CUTSCENE_DATA.unk_218 = 3;
            else
                CUTSCENE_DATA.unk_218 = 0;
        }
    }
    else if ((*CUTSCENE_DATA.pText & CHAR_MASK) == CHAR_DELAY_MASK)
    {
        if ((*CUTSCENE_DATA.pText & 0xFF) <= CUTSCENE_DATA.unk_20C)
        {
            CUTSCENE_DATA.unk_20C = 0;
            CUTSCENE_DATA.pText++;
        }
    }
    else if (CUTSCENE_DATA.unk_20C > 5)
    {
        CUTSCENE_DATA.unk_20C = 0;

        charDst = CUTSCENE_DATA.textTileX * 0x20 + CUTSCENE_DATA.textTileY * 0x400 + VRAM_BASE + 0xD000;
        charWidth = TextGetCharacterWidth(*CUTSCENE_DATA.pText);
        TextDrawCharacter(*CUTSCENE_DATA.pText, charDst, charWidth, CUTSCENE_DATA.indent, 0);

        if (*CUTSCENE_DATA.pText != CHAR_SPACE)
            PlayCharacterAppearingSound(*CUTSCENE_DATA.pText, 1);

        if (CUTSCENE_DATA.textTileX < VRAM_TILES_PER_LINE)
        {
            CUTSCENE_DATA.indent += charWidth;
            while (CUTSCENE_DATA.indent > 7)
            {
                CUTSCENE_DATA.indent -= 8;

                CUTSCENE_DATA.textTileX++;
                if (CUTSCENE_DATA.textTileX >= VRAM_TILES_PER_LINE)
                    break;
            }
        }

        CUTSCENE_DATA.pText++;
    }

    return finished;
}

/**
 * @brief 984ac | 244 | Processes the text in the intro cutscene
 */
boolu32 IntroProcessText(void)
{
    boolu32 finished;
    u32* charDst;
    u32 charWidth;

    finished = FALSE;

    CUTSCENE_DATA.unk_20C++;

    if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
    {
        if (CUTSCENE_DATA.unk_20C > 12)
        {
            CUTSCENE_DATA.unk_20C = 0;

            DMA3_FILL_32(0, VRAM_BASE + 0xD000, 0x1000);

            CUTSCENE_DATA.textTileY = 0;
            CUTSCENE_DATA.textTileX = 0;
            CUTSCENE_DATA.indent = 0;
            finished = TRUE;
        }
    }
    else if (*CUTSCENE_DATA.pText == CHAR_NEWLINE)
    {
        if (CUTSCENE_DATA.textTileY < 2)
        {
            if (CUTSCENE_DATA.unk_20C > 2)
            {
                CUTSCENE_DATA.unk_20C = 0;
                CUTSCENE_DATA.textTileY = 2;
                CUTSCENE_DATA.textTileX = 0;
                CUTSCENE_DATA.indent = 0;
                CUTSCENE_DATA.pText++;
            }
        }
        else if (CUTSCENE_DATA.unk_20C > 122)
        {
            CUTSCENE_DATA.unk_20C = 0;
            CUTSCENE_DATA.textTileY = 0;
            CUTSCENE_DATA.textTileX = 0;
            CUTSCENE_DATA.indent = 0;
            CUTSCENE_DATA.pText++;

            DMA3_FILL_32(0, VRAM_BASE + 0xD000, 0x1000);
        }
    }
    else if (*CUTSCENE_DATA.pText == CHAR_NEW_PAGE)
    {
        if (CUTSCENE_DATA.unk_20C > 12)
        {
            CUTSCENE_DATA.unk_20C = 0;

            DMA3_FILL_32(0, VRAM_BASE + 0xD000, 0x1000);

            CUTSCENE_DATA.textTileY = 0;
            CUTSCENE_DATA.textTileX = 0;
            CUTSCENE_DATA.pText++;
            CUTSCENE_DATA.indent = 0;
        }
    }
    else if (*CUTSCENE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
    {
        CUTSCENE_DATA.unk_20C = 0;

        if (CUTSCENE_DATA.unk_218 == 1)
        {
            CUTSCENE_DATA.pText++;
            if (*CUTSCENE_DATA.pText == CHAR_NEW_PAGE)
            {
                CUTSCENE_DATA.unk_218 = 2;
            }
            else if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
            {
                CUTSCENE_DATA.unk_218 = 3;
            }
            else if (*CUTSCENE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
            {
                CUTSCENE_DATA.pText++;
                if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
                    CUTSCENE_DATA.unk_218 = 3;
                else
                    CUTSCENE_DATA.unk_218 = 4;
            }
            else
            {
                CUTSCENE_DATA.unk_218 = 0;
            }
        }
    }
    else if ((*CUTSCENE_DATA.pText & CHAR_MASK) == CHAR_DELAY_MASK)
    {
        if ((*CUTSCENE_DATA.pText & 0xFF) <= CUTSCENE_DATA.unk_20C)
        {
            CUTSCENE_DATA.unk_20C = 0;
            CUTSCENE_DATA.pText++;
        }
    }
    else if (CUTSCENE_DATA.unk_20C > 2)
    {
        CUTSCENE_DATA.unk_20C = 0;

        charDst = CUTSCENE_DATA.textTileX * 0x20 + CUTSCENE_DATA.textTileY * 0x400 + VRAM_BASE + 0xD000;
        charWidth = TextGetCharacterWidth(*CUTSCENE_DATA.pText);
        TextDrawCharacter(*CUTSCENE_DATA.pText, charDst, charWidth, CUTSCENE_DATA.indent, 0);

        if (CUTSCENE_DATA.textTileX < VRAM_TILES_PER_LINE)
        {
            CUTSCENE_DATA.indent += charWidth;
            while (CUTSCENE_DATA.indent > 7)
            {
                CUTSCENE_DATA.indent -= 8;

                CUTSCENE_DATA.textTileX++;
                if (CUTSCENE_DATA.textTileX >= VRAM_TILES_PER_LINE)
                    break;
            }
        }

        CUTSCENE_DATA.pText++;
    }

    return finished;
}

/**
 * @brief 986f0 | 250 | Processes Adam's text in the new file intro cutscene
 */
boolu32 NewFileIntroProcessAdamText(void)
{
    boolu32 finished;
    u32* charDst;
    u32 charWidth;

    finished = FALSE;

    CUTSCENE_DATA.unk_20C++;

    if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
    {
        if (CUTSCENE_DATA.unk_20C > 12)
        {
            CUTSCENE_DATA.unk_20C = 0;

            DMA3_FILL_32(0, VRAM_BASE + 0xD000, 0x1000);

            CUTSCENE_DATA.textTileY = 0;
            CUTSCENE_DATA.textTileX = 0;
            CUTSCENE_DATA.indent = 0;
            finished = TRUE;
        }
    }
    else if (*CUTSCENE_DATA.pText == CHAR_NEWLINE)
    {
        if (CUTSCENE_DATA.textTileY < 2)
        {
            if (CUTSCENE_DATA.unk_20C > 2)
            {
                CUTSCENE_DATA.unk_20C = 0;
                CUTSCENE_DATA.textTileY = 2;
                CUTSCENE_DATA.textTileX = 0;
                CUTSCENE_DATA.indent = 0;
                CUTSCENE_DATA.pText++;
            }
        }
        else if (CUTSCENE_DATA.unk_20C > 122)
        {
            CUTSCENE_DATA.unk_20C = 0;
            CUTSCENE_DATA.textTileY = 0;
            CUTSCENE_DATA.textTileX = 0;
            CUTSCENE_DATA.indent = 0;
            CUTSCENE_DATA.pText++;

            DMA3_FILL_32(0, VRAM_BASE + 0xD000, 0x1000);
        }
    }
    else if (*CUTSCENE_DATA.pText == CHAR_NEW_PAGE)
    {
        if (CUTSCENE_DATA.unk_20C > 12)
        {
            CUTSCENE_DATA.unk_20C = 0;

            DMA3_FILL_32(0, VRAM_BASE + 0xD000, 0x1000);

            CUTSCENE_DATA.textTileY = 0;
            CUTSCENE_DATA.textTileX = 0;
            CUTSCENE_DATA.pText++;
            CUTSCENE_DATA.indent = 0;
        }
    }
    else if (*CUTSCENE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
    {
        CUTSCENE_DATA.unk_20C = 0;

        if (CUTSCENE_DATA.unk_218 == 1)
        {
            CUTSCENE_DATA.pText++;

            if (*CUTSCENE_DATA.pText == CHAR_NEW_PAGE)
            {
                CUTSCENE_DATA.unk_218 = 2;
            }
            else if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
            {
                CUTSCENE_DATA.unk_218 = 3;
            }
            else if (*CUTSCENE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
            {
                CUTSCENE_DATA.pText++;
                if (*CUTSCENE_DATA.pText == CHAR_TERMINATOR)
                    CUTSCENE_DATA.unk_218 = 3;
                else
                    CUTSCENE_DATA.unk_218 = 4;
            }
            else
            {
                CUTSCENE_DATA.unk_218 = 0;
            }
        }
    }
    else if ((*CUTSCENE_DATA.pText & CHAR_MASK) == CHAR_DELAY_MASK)
    {
        if ((*CUTSCENE_DATA.pText & 0xFF) <= CUTSCENE_DATA.unk_20C)
        {
            CUTSCENE_DATA.unk_20C = 0;
            CUTSCENE_DATA.pText++;
        }
    }
    else if (CUTSCENE_DATA.unk_20C > 2)
    {
        CUTSCENE_DATA.unk_20C = 0;

        charDst = CUTSCENE_DATA.textTileX * 0x20 + CUTSCENE_DATA.textTileY * 0x400 + VRAM_BASE + 0xD000;
        charWidth = TextGetCharacterWidth(*CUTSCENE_DATA.pText);
        TextDrawCharacter(*CUTSCENE_DATA.pText, charDst, charWidth, CUTSCENE_DATA.indent, 0);

        if (*CUTSCENE_DATA.pText != CHAR_SPACE)
            PlayCharacterAppearingSound(*CUTSCENE_DATA.pText, 1);

        if (CUTSCENE_DATA.textTileX < VRAM_TILES_PER_LINE)
        {
            CUTSCENE_DATA.indent += charWidth;
            while (CUTSCENE_DATA.indent > 7)
            {
                CUTSCENE_DATA.indent -= 8;

                CUTSCENE_DATA.textTileX++;
                if (CUTSCENE_DATA.textTileX >= VRAM_TILES_PER_LINE)
                    break;
            }
        }

        CUTSCENE_DATA.pText++;
    }

    return finished;
}

/**
 * @brief 98940 | 40 | Unused DMA3 transfer function
 */
void Dma3Transfer32_Unused(void* src, void* dst, u16 transferSize, u16 transferCount)
{
    u16 size;
    u16 i;

    size = transferSize * 0x20;

    for (i = 0; i < transferCount; i++)
    {
        DMA3_COPY_32(src, dst, size / sizeof(u32));
        src += 0x400;
        dst += 0x400;
    }
}

/**
 * @brief 98980 | 3c | Used in the title intro to copy slices of the sideways BSL ship tilemap to VRAM
 *
 * @param src Tilemap source address
 * @param dst Tilemap destination address
 * @param tilesPerLine Width of the tilemap slice in tiles
 * @param lineCount Height of the tilemap slice in tiles
 */
void TitleIntroSidewaysBslShipCopyTilemapSlice(void* src, void* dst, u16 tilesPerLine, u16 lineCount)
{
    u16 size;
    u16 i;

    size = tilesPerLine * 2;

    for (i = 0; i < lineCount; i++)
    {
        DMA3_COPY_16(src, dst, size / sizeof(u16));
        src += 0x40;
        dst += 0x40;
    }
}

/**
 * @brief 989bc | 48 | Unused DMA3 clear function
 */
void Dma3Clear_Unused(void* dst, u16 size, u16 count)
{
    u16 fillSize;
    u16 i;

    fillSize = size * 0x20;

    for (i = 0; i < count; i++)
    {
        DMA3_FILL_32(0, dst, fillSize);
        dst += 0x400;
    }
}

/**
 * @brief 98a04 | 9c | Unused, purpose unknown
 */
void unk_98a04(void)
{
    u8 i;

    for (i = 0; i < 4; i++)
    {
        if (gNonGameplayRam.unused.unk_110[i] <= gNonGameplayRam.unused.unk_12C[i])
        {
            gNonGameplayRam.unused.unk_12C[i] = 0;
            gNonGameplayRam.unused.unk_164[i] = 1;

            if (gNonGameplayRam.unused.unk_148[i] < 38)
                gNonGameplayRam.unused.unk_148[i]++;
            else
                gNonGameplayRam.unused.unk_148[i] = 0;
        }
        else
        {
            gNonGameplayRam.unused.unk_12C[i]++;
        }
    }

    if (gNonGameplayRam.unused.unk_11A <= gNonGameplayRam.unused.unk_136)
    {
        gNonGameplayRam.unused.unk_136 = 0;
        gNonGameplayRam.unused.unk_16E = 1;

        if (gNonGameplayRam.unused.unk_152 < 15)
            gNonGameplayRam.unused.unk_152++;
        else
            gNonGameplayRam.unused.unk_152 = 0;
    }
    else
    {
        gNonGameplayRam.unused.unk_136++;
    }
}

/**
 * @brief 98aa0 | 12c | Sets up a window for the Samus getting cured cutscene
 */
void NewFileIntroSamusGettingCuredSetupWindow(void)
{
    s16 startScanline;
    s16 endScanline;
    u16 i;
    const s16* src;
    s16* dst;
    s16 scanline;
    s16 left;
    s16 right;

    DMA3_COPY_32(EWRAM_BASE + 0x1000, EWRAM_BASE + 0x2000, 0x58);

    startScanline = CUTSCENE_WINDOW_CENTER_Y - CUTSCENE_WINDOW_RADIUS;
    endScanline = CUTSCENE_WINDOW_CENTER_Y + CUTSCENE_WINDOW_RADIUS;

    if (startScanline < 0)
    {
        i = -startScanline;
        if (i > CUTSCENE_WINDOW_RADIUS * 2)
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

    src = sHaze_PowerBomb_WindowValuesPointers[CUTSCENE_WINDOW_RADIUS];
    dst = (s16*)(EWRAM_BASE + 0x1000);

    for (scanline = 0; scanline < startScanline; dst++, scanline++)
        *dst = 0;

    for (; scanline <= endScanline; dst++, i++, scanline++)
    {
        left = CUTSCENE_WINDOW_CENTER_X + src[i * 2 + 1];
        right = CUTSCENE_WINDOW_CENTER_X + src[i * 2 + 0];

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
 * @brief 98bcc | 20 | Fades in a special cutscene
 */
void SpecialCutsceneFadeIn(void)
{
    SpecialCutsceneProcessOam();
    SpecialCutsceneDrawAllOam();

    if (gWrittenToBldy != 0)
        gWrittenToBldy--;
}

/**
 * @brief 98bec | 20 | Fades out a special cutscene
 */
void SpecialCutsceneFadeOut(void)
{
    SpecialCutsceneProcessOam();
    SpecialCutsceneDrawAllOam();

    if (gWrittenToBldy < BLDY_MAX_VALUE)
        gWrittenToBldy++;
}

/**
 * @brief 98c0c | 2c | Processes the next page arrow in the new file intro cutscenes
 */
void NewFileIntroProcessNextPageArrow(struct SpecialCutsceneOam* pOam)
{
    if (*CUTSCENE_DATA.pText == CHAR_NEXT_PAGE_ARROW)
    {
        pOam->xPosition = 235;
        pOam->yPosition = 152;
    }
    else
    {
        pOam->xPosition = 260; // Hide it off-screen
    }
}

/**
 * @brief 98c38 | 34 | Clears all the OAM in the cutscene data by setting the drawn flag to false
 */
void SpecialCutsceneClearOam(void)
{
    u8 i;

    for (i = 0; i < ARRAY_SIZE(CUTSCENE_DATA.oam); i++)
        CUTSCENE_DATA.oam[i].isDrawn = FALSE;
}

/**
 * @brief 98c6c | 3c | Enables all the OAM in the cutscene data that has a non-zero type by setting the drawn flag to true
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
 * @brief 98ca8 | 4c | Destroys all the OAM that has the specified type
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
 * @brief 98cf4 | 58 | Processes all the OAM by calling their function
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
 * @brief 98d4c | 54 | Draws all the cutscene OAM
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
 * @brief 98da0 | a04 | Draws a cutscene oam
 *
 * @param pOam The OAM to draw
 */
void SpecialCutsceneDrawOam(struct SpecialCutsceneOam* pOam)
{
    u16 xPosition;
    u16 yPosition;
    s16 xOffset;
    s16 yOffset;
    s16 tmpX;
    s16 tmpY;

    s16 xScaling;
    s16 yScaling;
    s32 i;
    u16 partCount;
    u32 unk_24;
    boolu32 unk_28;
    s16 unk_2C;
    s16 unk_30;

    const u16* src;

    const struct FrameData* pFrame;
    u16* dst;

    u16 part1;
    u16 part2;
    s32 offset;
    u8 affineOffset;

    s16 y;
    s16 x;
    s16 unk_2;
    s16 unk_3;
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

            // Offset to 0;0 temporarily to apply the rotation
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

            // Offset to 0;0 temporarily to apply the rotation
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
