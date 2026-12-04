#include "nav_conversation_graphics.h"

#include "globals.h"
// #include "menus/pause_screen.h"
#include "text.h"

#include "data/event_data.h"
#include "data/menus/pause_screen_data.h"
#include "data/menus/pause_screen_misc_data.h"
#include "data/nav_conversation_data.h"
#include "data/sa_x_close_up.h"

#include "constants/audio.h"
#include "constants/game_state.h"
#include "constants/navigation.h"
#include "constants/text.h"

#include "structs/display.h"
#include "structs/event.h"
#include "structs/connection.h"

// TODO: Remove
 void PauseScreenVBlank(void);
 void PauseScreenVBlank_Unused(void);

extern u16** sPauseScreenTextPointers[LANGUAGE_COUNT];
extern u16** sMessageTextPointers[LANGUAGE_COUNT];

static Func_T sNavConversationPopUpFunctions[3] = {
    NavConversationInitPopUpGraphics,
    NavConversationUpdatePopUpGraphics,
    NavConversationClearPopUpGraphics,
};

static u8 sSamusCloseUpDurations[4] = {
    CONVERT_SECONDS(5/60.f),
    CONVERT_SECONDS(4/60.f),
    CONVERT_SECONDS(6/60.f),
    CONVERT_SECONDS(45/60.f)
};

static u8 sBslDiagramOamIds[BSL_DIAGRAM_ANGLES] = {
    PAUSE_OAM_ID_BSL_DIAGRAM_0_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_10_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_20_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_30_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_40_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_50_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_60_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_70_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_80_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_90_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_100_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_110_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_120_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_130_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_140_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_150_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_160_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_170_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_180_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_190_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_200_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_210_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_220_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_230_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_240_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_250_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_260_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_270_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_280_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_290_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_300_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_310_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_320_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_330_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_340_DEGREES,
    PAUSE_OAM_ID_BSL_DIAGRAM_350_DEGREES
};

static s8 sBslDiagramSectorTargetOffsets[BSL_DIAGRAM_ANGLES][3] = {
    // X offset, Y offset, OAM ID offset
    [0] = { 7, -6, 0 },
    [1] = { 5, -6, 0 },
    [2] = { 2, -6, 0 },
    [3] = { -1, -6, 0 },
    [4] = { -4, -6, 0 },
    [5] = { -7, -6, 0 },
    [6] = { -9, -6, 0 },
    [7] = { -12, -7, 0 },
    [8] = { -15, -8, 0 },
    [9] = { -17, -9, 0 },
    [10] = { -18, -11, 0 },
    [11] = { -18, -12, 0 },
    [12] = { -18, -13, 0 },
    [13] = { -18, -14, 0 },
    [14] = { -17, -15, 0 },
    [15] = { -16, -16, 0 },
    [16] = { -14, -17, 0 },
    [17] = { -12, -18, 0 },
    [18] = { -10, -19, 0 },
    [19] = { -8, -19, 0 },
    [20] = { -5, -19, 0 },
    [21] = { -2, -19, 0 },
    [22] = { 1, -19, 0 },
    [23] = { 5, -19, 0 },
    [24] = { 8, -19, 0 },
    [25] = { 11, -18, 0 },
    [26] = { 13, -17, 0 },
    [27] = { 15, -16, 0 },
    [28] = { 16, -15, 0 },
    [29] = { 16, -14, 0 },
    [30] = { 16, -13, 0 },
    [31] = { 16, -12, 0 },
    [32] = { 16, -10, 0 },
    [33] = { 15, -9, 0 },
    [34] = { 13, -8, 0 },
    [35] = { 10, -7, 0 }
};

static s8 sBslDiagramMainDeckTargetOffsets[7][3] = {
    // X offset, Y offset, OAM ID offset
    [NAV_TARGET_LOC_NONE] = { 0, 0, 0 },
    [NAV_TARGET_LOC_OPERATIONS_DECK] = { 0, -38, 1 },
    [NAV_TARGET_LOC_DOCKING_BAYS] = { 2, -28, 1 },
    [NAV_TARGET_LOC_HABITATION_DECK] = { 2, -18, 0 },
    [NAV_TARGET_LOC_MAIN_DECK] = { 2, -10, 0 },
    [NAV_TARGET_LOC_REACTOR_SILO] = { 2, 20, 0 },
    [NAV_TARGET_LOC_RESTRICTED_LAB] = { 0, 30, 0 }
};

static u8 sBlob_79c225_79c27c[] = INCBIN_U8("data/Blob_79c225_79c27c.bin");


/**
 * @brief 7b8d4 | 11c | Processes text on the pause screen
 * 
*/
void ProcessPauseScreenText(void)
{
    u8* dst;
    s32 totalLength;
    u16* pText;
    s32 value;
    s32 width;
    s32 lineLength;

    BitFill(3, 0, EWRAM_BASE + 0xC000, 0x1000, 16);
    dst = EWRAM_BASE + 0xC000;

    totalLength = 0;
    pText = sPauseScreenTextPointers[gLanguage][gEventCounter];

    for (; totalLength < 2 * TEXT_LINE_WIDTH && *pText != CHAR_TERMINATOR; pText++, totalLength += width)
    {
        value = TRUE;

        if ((*pText & CHAR_MASK) == CHAR_GAP_MASK)
        {
            width = LOW_BYTE(*pText);
            value = FALSE;
        }
        else if ((*pText & CHAR_MASK) == CHAR_INDENT_MASK)
        {
            width = 0;
            totalLength = LOW_BYTE(*pText);
            value = FALSE;
        }
        else if (*pText == CHAR_NEWLINE)
        {
            width = 0;
            if (totalLength > TEXT_LINE_WIDTH)
                break;

            totalLength = TEXT_LINE_WIDTH;
            value = FALSE;
        }

        if (!value)
            continue;

        width = TextGetCharacterWidth(*pText);
        value = totalLength + width;

        if (value > TEXT_LINE_WIDTH && totalLength < TEXT_LINE_WIDTH)
        {
            // Just reached second line
            totalLength = TEXT_LINE_WIDTH;
        }
        else if (value > 2 * TEXT_LINE_WIDTH)
        {
            // Past end of second line, abort
            break;
        }

        if (totalLength >= TEXT_LINE_WIDTH)
        {
            value = 0x800;
            lineLength = totalLength - TEXT_LINE_WIDTH;
        }
        else
        {
            value = 0;
            lineLength = totalLength;
        }

        value += DIV_SHIFT(lineLength, TILE_DIM) * TILE_SIZE;
        lineLength = MOD_AND(lineLength, TILE_DIM);
        TextDrawCharacter(*pText, (u32*)(dst + value), width, lineLength, 0);
    }
}

/**
 * @brief 7b9f0 | 200 | Processes the easy sleep text
 * 
*/
void ProcessEasySleepText(void)
{
    s32 i;
    u8* dst;
    u16* pText;
    s32 totalLength;
    s32 value;
    s32 width;
    s32 lineLength;

    BitFill(3, 0, EWRAM_BASE + 0xD000, 0x1000, 16);
    BitFill(3, 0, EWRAM_BASE + 0xE000, 0x1000, 16);
    BitFill(3, 0, EWRAM_BASE + 0xF000, 0x800, 16);

    for (i = 0; i < 2; i++)
    {
        if (i == 0)
            dst = EWRAM_BASE + 0xD000;
        else
            dst = EWRAM_BASE + 0xE000;

        // TODO: Message enum
        pText = sMessageTextPointers[gLanguage][45 + i];
        totalLength = 0;

        for (; totalLength < 2 * TEXT_LINE_WIDTH && *pText != CHAR_TERMINATOR; pText++, totalLength += width)
        {
            value = TRUE;

            if ((*pText & CHAR_MASK) == CHAR_GAP_MASK)
            {
                width = LOW_BYTE(*pText);
                value = FALSE;
            }
            else if ((*pText & CHAR_MASK) == CHAR_INDENT_MASK)
            {
                width = 0;
                totalLength = LOW_BYTE(*pText);
                value = FALSE;
            }
            else if (*pText == CHAR_NEWLINE)
            {
                width = 0;
                if (totalLength > TEXT_LINE_WIDTH)
                    break;
    
                totalLength = TEXT_LINE_WIDTH;
                value = FALSE;
            }

            if (!value)
                continue;

            width = TextGetCharacterWidth(*pText);
            value = totalLength + width;

            if (value > TEXT_LINE_WIDTH && totalLength < TEXT_LINE_WIDTH)
            {
                // Just reached second line
                totalLength = TEXT_LINE_WIDTH;
            }
            else if (value > 2 * TEXT_LINE_WIDTH)
            {
                // Past end of second line, abort
                break;
            }
    
            if (totalLength >= TEXT_LINE_WIDTH)
            {
                value = 0x800;
                lineLength = totalLength - TEXT_LINE_WIDTH;
            }
            else
            {
                value = 0;
                lineLength = totalLength;
            }
    
            value += DIV_SHIFT(lineLength, TILE_DIM) * TILE_SIZE;
            lineLength = MOD_AND(lineLength, TILE_DIM);
            TextDrawCharacter(*pText, (u32*)(dst + value), width, lineLength, 0);
        }
    }

    dst = EWRAM_BASE + 0xF000;
    // TODO: Message enum
    pText = sMessageTextPointers[gLanguage][47];
    totalLength = 0;

    for (; totalLength < 2 * TEXT_LINE_WIDTH && *pText != CHAR_TERMINATOR; pText++, totalLength += width)
    {
        value = TRUE;

        if (*pText == CHAR_NEWLINE)
        {
            width = 0;

            if (totalLength <= 0x70)
                totalLength = 0x70;
            else
                break;

            value = FALSE;
        }
        else if (*pText & 0x8000)
        {
            // Unsupported control character, skip it
            width = 0;
            value = FALSE;
        }
    
        if (!value)
            continue;

        width = TextGetCharacterWidth(*pText);
        value = totalLength + width;

        if (value > 2 * TEXT_LINE_WIDTH)
            break;
        
        value = DIV_SHIFT(totalLength, TILE_DIM) * TILE_SIZE;
        lineLength = MOD_AND(totalLength, TILE_DIM);
        TextDrawCharacter(*pText, (u32*)(dst + value), width, lineLength, 0);
    }
}

/**
 * @brief 7bbf0 | a8 | Gets the sector number that should be flashing based on the event
 * 
 * @return u8 sector number
*/
u8 GetFlashingSectorNumber(void)
{
    s32 i;
    s32 value;

    gNavTargetArea = 0;

    i = gEventCounter;

    while (i > 0 && sEventLocationAndNavigationInfo[i].navConversation == 0)
        i--;

    value = sEventLocationAndNavigationInfo[i].navConversation;
    if (gPreviousNavConversation != value)
        return gNavTargetArea;
    
    value = FALSE;
    
    for (i = 0; i < (u32)ARRAY_SIZE(sNavTargetLocationInfo); i++)
    {
        if (gPreviousNavConversation == sNavTargetLocationInfo[i].conversationNumber)
        {
            value = TRUE;
            break;
        }
    }

    if (value)
    {
        i = sNavTargetLocationInfo[i].navTargetLocation;
        gNavTargetArea = sNavTargetLocationAreas[i];
    }

    return gNavTargetArea;
}

/**
 * @brief 7bc98 | f8 | Loads the graphics for a pop-up during a navigation conversation
 * 
*/
void NavConversationLoadPopUpGraphics(void)
{
    s32 i;
    const struct NavConversationPopUpSet* pUnk;
    u8* dst;

    for (i = ARRAY_SIZE(sNavConversationPopUpSets); i > 0; i--)
    {
        if (PAUSE_SCREEN_DATA.conversationNumber == sNavConversationPopUpSets[i - 1].conversationNumber)
            break;
    }

    if (i != 0)
    {
        i--;
        pUnk = &sNavConversationPopUpSets[i];
        
        if (pUnk->popUp1 != NAV_POP_UP_NONE)
            LZ77UncompVram(sNavPopUpGraphicsInfo[pUnk->popUp1].pGraphics, EWRAM_BASE);
        
        if (pUnk->popUp2 != NAV_POP_UP_NONE)
            LZ77UncompVram(sNavPopUpGraphicsInfo[pUnk->popUp2].pGraphics, EWRAM_BASE + 0x4000);
        
        if (pUnk->popUp3 != NAV_POP_UP_NONE)
            LZ77UncompVram(sNavPopUpGraphicsInfo[pUnk->popUp3].pGraphics, EWRAM_BASE + 0x8000);

        i = 5;
        dst = VRAM_OBJ + 0x5700;
        while (i >= 0)
        {
            BitFill(3, -1, dst, 0x100, 32);
            dst -= 0x400;
            i--;
        }
        
        DMA3_FILL_32(0, PALRAM_OBJ + 15 * PAL_ROW_SIZE, 1 * PAL_ROW_SIZE);
    }
}

/**
 * @brief 7bd90 | 50 | Calls a handler function for a pop-up during a navigation conversation
 * 
*/
void NavConversationCallPopUpHandler(void)
{
    if (NAV_CONV_POP_UP_DATA.stage == 0)
        return;

    APPLY_DELTA_TIME_INC(NAV_CONV_POP_UP_DATA.timer);

    sNavConversationPopUpFunctions[NAV_CONV_POP_UP_DATA.stage - 1]();

    if (NAV_CONV_POP_UP_DATA.paletteFade != 0)
        NavConversationFadeInPopUpPalette();
}

/**
 * @brief 7bde0 | 1f4 | Initializes the graphics for a pop-up during a navigation conversation
 * 
*/
void NavConversationInitPopUpGraphics(void)
{
    s32 i;

    NAV_CONV_POP_UP_DATA.popUpId = UCHAR_MAX;

    for (i = ARRAY_SIZE(sNavConversationPopUpSets); i > 0; i--)
    {
        if (PAUSE_SCREEN_DATA.conversationNumber == sNavConversationPopUpSets[i - 1].conversationNumber)
            break;
    }

    i--;
#ifdef BUGFIX
    if (i == -1)
#else // !BUGFIX
    // BUG: This condition is never true since i is s32
    if (i == UCHAR_MAX)
#endif
    {
        NAV_CONV_POP_UP_DATA.stage = 0;
        return;
    }

    if (NAV_CONV_POP_UP_DATA.popUpSlot == 1)
        NAV_CONV_POP_UP_DATA.popUpId = sNavConversationPopUpSets[i].popUp2;
    else if (NAV_CONV_POP_UP_DATA.popUpSlot == 2)
        NAV_CONV_POP_UP_DATA.popUpId = sNavConversationPopUpSets[i].popUp3;
    else
        NAV_CONV_POP_UP_DATA.popUpId = sNavConversationPopUpSets[i].popUp1;

    if (NAV_CONV_POP_UP_DATA.popUpId == NAV_POP_UP_NONE)
    {
        NAV_CONV_POP_UP_DATA.stage = 0;
        return;
    }

    PAUSE_SCREEN_DATA.popUpColorTimer = 0;
    PAUSE_SCREEN_DATA.popUpColorIndex = 0;

    if (NAV_CONV_POP_UP_DATA.popUpSlot == 1)
        NAV_CONV_POP_UP_DATA.pGraphics = EWRAM_BASE + 0x4000;
    else if (NAV_CONV_POP_UP_DATA.popUpSlot == 2)
        NAV_CONV_POP_UP_DATA.pGraphics = EWRAM_BASE + 0x8000;
    else
        NAV_CONV_POP_UP_DATA.pGraphics = EWRAM_BASE;

    if (sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].rowSize == 8)
    {
        i = sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].tileRowCount;
        while (i > 0)
        {
            i--;
            DMA3_COPY_16(NAV_CONV_POP_UP_DATA.pGraphics + (i * 0x400), VRAM_OBJ + 0x4300 + (i * 0x400) +
                (sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].vramRowOffset * 0x400), 0x80);
        }
    }
    else if (sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].rowSize == 4)
    {
        i = sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].tileRowCount;
        while (i > 0)
        {
            i--;
            DMA3_COPY_16(NAV_CONV_POP_UP_DATA.pGraphics + (i * 0x400), VRAM_OBJ + 0x4300 + (i * 0x400) +
                (sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].vramRowOffset * 0x400) + 0x40, 0x40);
        }
    }

    if (NAV_CONV_POP_UP_DATA.popUpId == NAV_POP_UP_ANIMALS)
        SoundPlay(SOUND_125);

    NAV_CONV_POP_UP_DATA.paletteFade = 1;
    NAV_CONV_POP_UP_DATA.stage++;
    NAV_CONV_POP_UP_DATA.timer = 0;
}

/**
 * @brief 7bfd4 | fc | Fades in the palette for a pop-up during a navigation conversation
 * 
*/
void NavConversationFadeInPopUpPalette(void)
{
    const u16* src;
    u16* dst;
    s32 i;
    u8 srcColor[3];
    u8 dstColor[3];
    s32 j;

    src = sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].pPalette;
    dst = PALRAM_OBJ + 15 * PAL_ROW_SIZE;

    for (i = 0; i < PAL_ROW; i++, src++, dst++)
    {
        srcColor[0] = RED(*src);
        srcColor[1] = GREEN(*src);
        srcColor[2] = BLUE(*src);

        dstColor[0] = RED(*dst);
        dstColor[1] = GREEN(*dst);
        dstColor[2] = BLUE(*dst);

        for (j = 0; j < 3; j++)
        {
            if (srcColor[j] > dstColor[j])
                dstColor[j]++;
            else if (srcColor[j] < dstColor[j])
                dstColor[j]--;
        }

        *dst = COLOR_GRAD(dstColor[0], dstColor[1], dstColor[2]);
    }

    if (NAV_CONV_POP_UP_DATA.paletteFade > CONVERT_SECONDS(8/15.f))
        NAV_CONV_POP_UP_DATA.paletteFade = 0;
    else
        APPLY_DELTA_TIME_INC(NAV_CONV_POP_UP_DATA.paletteFade);
}

/**
 * @brief 7c0d0 | 248 | Updates the graphics for a pop-up during a navigation conversation
 * 
*/
void NavConversationUpdatePopUpGraphics(void)
{
    const u8 (*pAnim)[2];
    u8 tileRowCount;
    u8 vramRowOffset;
    s32 i;

    NavConversationUpdatePopUpAnimatedColor();

    if (sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].rowSize == 8)
    {
        pAnim = sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].pAnimation;
    
        if (NAV_CONV_POP_UP_DATA.timer < pAnim[NAV_CONV_POP_UP_DATA.animation][1])
            return;
    
        NAV_CONV_POP_UP_DATA.timer = 0;
        NAV_CONV_POP_UP_DATA.animation++;
    
        if (NAV_CONV_POP_UP_DATA.animation >= sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].frameCount)
            NAV_CONV_POP_UP_DATA.animation = 0;
    
        if (NAV_CONV_POP_UP_DATA.popUpSlot == 1)
            NAV_CONV_POP_UP_DATA.pGraphics = EWRAM_BASE + 0x4000;
        else if (NAV_CONV_POP_UP_DATA.popUpSlot == 2)
            NAV_CONV_POP_UP_DATA.pGraphics = EWRAM_BASE + 0x8000;
        else
            NAV_CONV_POP_UP_DATA.pGraphics = EWRAM_BASE;

        tileRowCount = sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].tileRowCount;
        vramRowOffset = sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].vramRowOffset;
        i = MOD_AND(pAnim[NAV_CONV_POP_UP_DATA.animation][0], 4) * 0x100;
        i += DIV_SHIFT(pAnim[NAV_CONV_POP_UP_DATA.animation][0], 4) * 0x1800;
        NAV_CONV_POP_UP_DATA.pGraphics += i;

        i = tileRowCount;
        while (i > 0)
        {
            i--;
            DMA3_COPY_16(NAV_CONV_POP_UP_DATA.pGraphics + (i * 0x400),
                VRAM_OBJ + 0x4300 + (i * 0x400) + (vramRowOffset * 0x400), 0x80);
        }
    }
    else if (sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].rowSize == 4)
    {
        pAnim = sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].pAnimation;

        if (NAV_CONV_POP_UP_DATA.timer >= pAnim[NAV_CONV_POP_UP_DATA.animation][1])
        {
            NAV_CONV_POP_UP_DATA.timer = 0;
            NAV_CONV_POP_UP_DATA.animation++;

            if (NAV_CONV_POP_UP_DATA.animation >= sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].frameCount)
                NAV_CONV_POP_UP_DATA.animation = 0;
            
            if (NAV_CONV_POP_UP_DATA.popUpSlot == 1)
                NAV_CONV_POP_UP_DATA.pGraphics = EWRAM_BASE + 0x4000;
            else if (NAV_CONV_POP_UP_DATA.popUpSlot == 2)
                NAV_CONV_POP_UP_DATA.pGraphics = EWRAM_BASE + 0x8000;
            else
                NAV_CONV_POP_UP_DATA.pGraphics = EWRAM_BASE;
            
            tileRowCount = sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].tileRowCount;
            vramRowOffset = sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].vramRowOffset;
            i = MOD_AND(pAnim[NAV_CONV_POP_UP_DATA.animation][0], 8) * 0x80;
            i += DIV_SHIFT(pAnim[NAV_CONV_POP_UP_DATA.animation][0], 8) * 0x1000;
            NAV_CONV_POP_UP_DATA.pGraphics += i;

            i = tileRowCount;
            while (i > 0)
            {
                i--;
                DMA3_COPY_16(NAV_CONV_POP_UP_DATA.pGraphics + (i * 0x400),
                    VRAM_OBJ + 0x4340 + (i * 0x400) + (vramRowOffset * 0x400), 0x40);
            }
        }
    }
}

/**
 * @brief 7c318 | 9c | Clears the graphics for a pop-up during a navigation conversation
 * 
*/
void NavConversationClearPopUpGraphics(void)
{
    s32 i;
    u8* dst;

    for (i = 5, dst = VRAM_OBJ + 0x5700; i >= 0; dst -= 0x400, i--)
        BitFill(3, -1, dst, 0x100, 0x20);

    DMA3_FILL_32(0, PALRAM_OBJ + 15 * PAL_ROW_SIZE, 1 * PAL_ROW_SIZE);

    if (NAV_CONV_POP_UP_DATA.popUpId == NAV_POP_UP_ANIMALS)
        SoundStop(SOUND_125);

    NAV_CONV_POP_UP_DATA.stage = 0;
    NAV_CONV_POP_UP_DATA.animation = 0;
    NAV_CONV_POP_UP_DATA.timer = 0;
    NAV_CONV_POP_UP_DATA.paletteFade = 0;
    NAV_CONV_POP_UP_DATA.popUpSlot++;
}

/**
 * @brief 7c3b4 | 8c | Updates the animated color for a pop-up during a navigation conversation
 * 
*/
void NavConversationUpdatePopUpAnimatedColor(void)
{
    const u16* pPalette;

    if (sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].animColorDelay == 0)
        return;

    APPLY_DELTA_TIME_INC(PAUSE_SCREEN_DATA.popUpColorTimer);

    if (PAUSE_SCREEN_DATA.popUpColorTimer >= sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].animColorDelay)
    {
        PAUSE_SCREEN_DATA.popUpColorTimer = 0;

        pPalette = &sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].pAnimColors[PAUSE_SCREEN_DATA.popUpColorIndex];
        if (*pPalette == COLOR_BLACK)
        {
            PAUSE_SCREEN_DATA.popUpColorIndex = 0;
            pPalette = &sNavPopUpGraphicsInfo[NAV_CONV_POP_UP_DATA.popUpId].pAnimColors[0];
        }

        WRITE_16(PALRAM_OBJ + 15 * PAL_ROW_SIZE + 15 * sizeof(u16), *pPalette);

        PAUSE_SCREEN_DATA.popUpColorIndex++;
        if (PAUSE_SCREEN_DATA.popUpColorIndex >= PAL_ROW)
            PAUSE_SCREEN_DATA.popUpColorIndex = 0;
    }
}

/**
 * @brief 7c440 | 174 | Updates the minimap and background palettes during a navigation conversation
 * 
*/
void NavConversationUpdateAnimatedPalettes(void)
{
    u16* pPalette;
    u16 offset;
    u16 i;

    APPLY_DELTA_TIME_INC(PAUSE_SCREEN_DATA.minimapTileColorTimer);

    if (PAUSE_SCREEN_DATA.minimapTileColorTimer >= sMinimapTileAnimatedColorDurations[PAUSE_SCREEN_DATA.minimapTileColorIndex])
    {
        PAUSE_SCREEN_DATA.minimapTileColorTimer = 0;

        PAUSE_SCREEN_DATA.minimapTileColorIndex++;
        if (PAUSE_SCREEN_DATA.minimapTileColorIndex >= ARRAY_SIZE(sMinimapTileAnimatedColorDurations))
            PAUSE_SCREEN_DATA.minimapTileColorIndex = 0;

        pPalette = PALRAM_BASE;
        WRITE_16(pPalette + 1 * PAL_ROW + 2, sMinimapNormalTileAnimatedColors[PAUSE_SCREEN_DATA.minimapTileColorIndex]);
        WRITE_16(pPalette + 1 * PAL_ROW + 3, sMinimapNormalTileAnimatedColors[PAUSE_SCREEN_DATA.minimapTileColorIndex]);
        WRITE_16(pPalette + 2 * PAL_ROW + 2, sMinimapHiddenTileAnimatedColors[PAUSE_SCREEN_DATA.minimapTileColorIndex]);
        WRITE_16(pPalette + 2 * PAL_ROW + 3, sMinimapHiddenTileAnimatedColors[PAUSE_SCREEN_DATA.minimapTileColorIndex]);
    }

    if (PAUSE_SCREEN_DATA.screenType == PAUSE_SCREEN_TYPE_NORMAL)
        return;

    if (PAUSE_SCREEN_DATA.screenType == PAUSE_SCREEN_TYPE_NAV_ROOM)
    {
        APPLY_DELTA_TIME_INC(PAUSE_SCREEN_DATA.bgAnimatedPalTimer);

        if (PAUSE_SCREEN_DATA.bgAnimatedPalTimer >= sNavConversationRoomAnimatedPalDurations[PAUSE_SCREEN_DATA.bgAnimatedPalRow])
        {
            PAUSE_SCREEN_DATA.bgAnimatedPalTimer = 0;

            PAUSE_SCREEN_DATA.bgAnimatedPalRow++;
            if (PAUSE_SCREEN_DATA.bgAnimatedPalRow >= ARRAY_SIZE(sNavConversationRoomAnimatedPalDurations))
                PAUSE_SCREEN_DATA.bgAnimatedPalRow = 0;

            pPalette = PALRAM_BASE + 9 * PAL_ROW_SIZE + 12 * sizeof(u16);
            offset = PAUSE_SCREEN_DATA.bgAnimatedPalRow * PAL_ROW + 12;
            for (i = 0; i < 4; i++, offset++, pPalette++)
                *pPalette = sNavConversationRoomAnimatedPal[offset];
        }
    }
    else if (PAUSE_SCREEN_DATA.screenType == PAUSE_SCREEN_TYPE_NAV_SHIP)
    {
        APPLY_DELTA_TIME_INC(PAUSE_SCREEN_DATA.bgAnimatedPalTimer);

        if (PAUSE_SCREEN_DATA.bgAnimatedPalTimer >= sNavConversationShipAnimatedPalDurations[PAUSE_SCREEN_DATA.bgAnimatedPalRow])
        {
            PAUSE_SCREEN_DATA.bgAnimatedPalTimer = 0;

            PAUSE_SCREEN_DATA.bgAnimatedPalRow++;
            if (PAUSE_SCREEN_DATA.bgAnimatedPalRow >= ARRAY_SIZE(sNavConversationShipAnimatedPalDurations))
                PAUSE_SCREEN_DATA.bgAnimatedPalRow = 0;

            pPalette = PALRAM_BASE + 12 * PAL_ROW_SIZE + 10 * sizeof(u16);
            offset = PAUSE_SCREEN_DATA.bgAnimatedPalRow * PAL_ROW + 10;
            for (i = 0; i < 6; i++, offset++, pPalette++)
                *pPalette = sNavConversationShipAnimatedPal[offset];
        }
    }
}

/**
 * @brief 7c5b4 | 7c | Loads the graphics for a close-up during a navigation conversation
 * 
*/
void NavConversationLoadCloseUpGraphics(void)
{
    if (PAUSE_SCREEN_DATA.conversationNumber == NAV_CONV_GO_TO_OPERATIONS_ROOM)
    {
        LZ77UncompVram(sSamusCloseUpGfx, EWRAM_BASE);
        LZ77UncompVram(sSamusCloseUpTilemap1, EWRAM_BASE + 0x6000);
        LZ77UncompVram(sSamusCloseUpTilemap2, EWRAM_BASE + 0x6800);
        LZ77UncompVram(sSamusCloseUpTilemap3, EWRAM_BASE + 0x7000);
        LZ77UncompVram(sSamusCloseUpTilemap4, EWRAM_BASE + 0x7800);
    }
    else if (PAUSE_SCREEN_DATA.conversationNumber == NAV_CONV_FIND_SECURITY_ROOM_AND_DOWNLOAD_BOMBS)
    {
        LZ77UncompVram(sSaXCloseUpGfx, EWRAM_BASE);
    }
}

/**
 * @brief 7c630 | 83c | Handler for a close-up during a navigation conversation
 * 
*/
void NavConversationCloseUpHandler(void)
{
    switch (PAUSE_SCREEN_DATA.closeUpStage)
    {
        case 0:
            PAUSE_SCREEN_DATA.dispcntBackup = READ_16(REG_DISPCNT);
            PAUSE_SCREEN_DATA.bg3CntBackup = READ_16(REG_BG3CNT);
            PAUSE_SCREEN_DATA.bg2CntBackup = READ_16(REG_BG2CNT);
            PAUSE_SCREEN_DATA.bldcntBackup = READ_16(REG_BLDCNT);
            PAUSE_SCREEN_DATA.bldalphaBackup = READ_16(REG_BLDALPHA);
            PAUSE_SCREEN_DATA.dispcnt = 0;

            DMA3_COPY_16(PALRAM_BASE, EWRAM_BASE + 0x35000, COLORS_IN_PAL);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 1:
            DmaTransfer(3, VRAM_BASE + 0x4000, EWRAM_BASE + 0x8000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 2:
            DmaTransfer(3, VRAM_BASE + 0x5000, EWRAM_BASE + 0x9000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 3:
            DmaTransfer(3, VRAM_BASE + 0x6000, EWRAM_BASE + 0xA000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 4:
            DmaTransfer(3, VRAM_BASE + 0x7000, EWRAM_BASE + 0xB000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 5:
            DmaTransfer(3, EWRAM_BASE, VRAM_BASE + 0x4000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 6:
            DmaTransfer(3, EWRAM_BASE + 0x1000, VRAM_BASE + 0x5000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 7:
            DmaTransfer(3, EWRAM_BASE + 0x2000, VRAM_BASE + 0x6000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 8:
            DmaTransfer(3, EWRAM_BASE + 0x3000, VRAM_BASE + 0x7000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 9:
            DmaTransfer(3, EWRAM_BASE + 0x4000, VRAM_BASE + 0x8000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 10:
            DmaTransfer(3, EWRAM_BASE + 0x5000, VRAM_BASE + 0x9000, 0x1000, 16);

            if (PAUSE_SCREEN_DATA.conversationNumber == NAV_CONV_GO_TO_OPERATIONS_ROOM)
            {
                PAUSE_SCREEN_DATA.closeUpStage = 13;
            }
            else
            {
                gWrittenToBldalpha_Evb = 0;
                gWrittenToBldalpha_Eva = BLDALPHA_MAX_VALUE;
                PAUSE_SCREEN_DATA.closeUpStage++;
            }
            break;
        
        case 11:
            DmaTransfer(3, EWRAM_BASE + 0x6000, VRAM_BASE + 0xA000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 12:
            DmaTransfer(3, EWRAM_BASE + 0x7000, VRAM_BASE + 0xB000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage = 21;
            break;
        
        case 13:
            DmaTransfer(3, EWRAM_BASE + 0x6000, VRAM_BASE + 0xA000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 14:
            DmaTransfer(3, EWRAM_BASE + 0x7000, VRAM_BASE + 0xB000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 15:
            DMA3_COPY_16(sSamusCloseUpPal, PALRAM_BASE, COLORS_IN_PAL);
            CallbackSetVBlank(PauseScreenVBlank_Unused);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 16:
            gWrittenToBg3cnt = CREATE_BGCNT(1, 20, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256);
            PAUSE_SCREEN_DATA.dispcnt |= DCNT_BG3;
            PAUSE_SCREEN_DATA.closeUpStage++;
            PAUSE_SCREEN_DATA.closeUpTimer = 0;
            break;
        
        case 17:
            APPLY_DELTA_TIME_INC(PAUSE_SCREEN_DATA.closeUpTimer);
            if (PAUSE_SCREEN_DATA.closeUpTimer > sSamusCloseUpDurations[0])
            {
                gWrittenToBg3cnt = CREATE_BGCNT(1, 21, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256);
                PAUSE_SCREEN_DATA.closeUpStage++;
                PAUSE_SCREEN_DATA.closeUpTimer = 0;
            }
            break;
        
        case 18:
            APPLY_DELTA_TIME_INC(PAUSE_SCREEN_DATA.closeUpTimer);
            if (PAUSE_SCREEN_DATA.closeUpTimer > sSamusCloseUpDurations[1])
            {
                gWrittenToBg3cnt = CREATE_BGCNT(1, 22, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256);
                PAUSE_SCREEN_DATA.closeUpStage++;
                PAUSE_SCREEN_DATA.closeUpTimer = 0;
            }
            break;
        
        case 19:
            APPLY_DELTA_TIME_INC(PAUSE_SCREEN_DATA.closeUpTimer);
            if (PAUSE_SCREEN_DATA.closeUpTimer > sSamusCloseUpDurations[2])
            {
                gWrittenToBg3cnt = CREATE_BGCNT(1, 23, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256);
                PAUSE_SCREEN_DATA.closeUpStage++;
                PAUSE_SCREEN_DATA.closeUpTimer = 0;
            }
            break;
        
        case 20:
            APPLY_DELTA_TIME_INC(PAUSE_SCREEN_DATA.closeUpTimer);
            if (PAUSE_SCREEN_DATA.closeUpTimer > sSamusCloseUpDurations[3])
            {
                PAUSE_SCREEN_DATA.closeUpStage = 27;
                PAUSE_SCREEN_DATA.closeUpTimer = 0;
            }
            break;
        
        case 21:
            LZ77UncompVram(sSaXCloseUpTileTable1, VRAM_BASE + 0x7800);
            LZ77UncompVram(sSaXCloseUpTileTable2, VRAM_BASE + 0xB800);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
       
        case 22:
            DMA3_COPY_16(sSaXCloseUpPalGrayscale, PALRAM_BASE, COLORS_IN_PAL);
            CallbackSetVBlank(PauseScreenVBlank_Unused);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 23:
            WRITE_16(REG_BG2CNT, CREATE_BGCNT(1, 15, BGCNT_LOW_MID_PRIORITY, BGCNT_SIZE_256x256));
            WRITE_16(REG_BG3CNT, CREATE_BGCNT(1, 23, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256));
            WRITE_16(REG_BLDCNT, BLDCNT_BG2_FIRST_TARGET_PIXEL | BLDCNT_ALPHA_BLENDING_EFFECT | BLDCNT_BG3_SECOND_TARGET_PIXEL);

            PAUSE_SCREEN_DATA.dispcnt |= DCNT_BG2 | DCNT_BG3;
            PAUSE_SCREEN_DATA.closeUpStage++;
            PAUSE_SCREEN_DATA.closeUpTimer = 0;
            break;
        
        case 24:
            APPLY_DELTA_TIME_INC(PAUSE_SCREEN_DATA.closeUpTimer);
            if (PAUSE_SCREEN_DATA.closeUpTimer > sSaXCloseUpDurations[0])
            {
                PAUSE_SCREEN_DATA.closeUpStage++;
                PAUSE_SCREEN_DATA.closeUpTimer = 0;
            }
            break;
        
        case 25:
            if (gWrittenToBldalpha_Eva == 0)
            {
                PAUSE_SCREEN_DATA.closeUpStage++;
                PAUSE_SCREEN_DATA.closeUpTimer = 0;
            }
            else
            {
                gWrittenToBldalpha_Eva--;
                gWrittenToBldalpha_Evb = BLDALPHA_MAX_VALUE - gWrittenToBldalpha_Eva;
            }
            break;
        
        case 26:
            APPLY_DELTA_TIME_INC(PAUSE_SCREEN_DATA.closeUpTimer);
            if (PAUSE_SCREEN_DATA.closeUpTimer > sSaXCloseUpDurations[1])
            {
                PAUSE_SCREEN_DATA.closeUpStage = 27;
                PAUSE_SCREEN_DATA.closeUpTimer = 0;
            }
            break;
        
        case 27:
            PAUSE_SCREEN_DATA.dispcnt = 0;
            PAUSE_SCREEN_DATA.closeUpStage++;
            PAUSE_SCREEN_DATA.closeUpTimer = 0;
            break;
        
        case 28:
            DmaTransfer(3, sMinimapTilesGfx, VRAM_BASE + 0x8000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 29:
            DmaTransfer(3, sMinimapTilesGfx + 0x1000, VRAM_BASE + 0x9000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 30:
            DmaTransfer(3, sMinimapTilesGfx + 0x2000, VRAM_BASE + 0xA000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 31:
            DmaTransfer(3, sMinimapTilesGfx + 0x3000, VRAM_BASE + 0xB000, 0x800, 16);
            DMA3_COPY_16(VRAM_BASE + 0x9800, VRAM_BASE + 0x9400, 0x200);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 32:
            DmaTransfer(3, EWRAM_BASE + 0x8000, VRAM_BASE + 0x4000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 33:
            DmaTransfer(3, EWRAM_BASE + 0x9000, VRAM_BASE + 0x5000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 34:
            DmaTransfer(3, EWRAM_BASE + 0xA000, VRAM_BASE + 0x6000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 35:
            DmaTransfer(3, EWRAM_BASE + 0xB000, VRAM_BASE + 0x7000, 0x1000, 16);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 36:
            DMA3_COPY_16(EWRAM_BASE + 0x35000, PALRAM_BASE, COLORS_IN_PAL);
            CallbackSetVBlank(PauseScreenVBlank);
            PAUSE_SCREEN_DATA.closeUpStage++;
            break;
        
        case 37:
            WRITE_16(REG_BG3CNT, PAUSE_SCREEN_DATA.bg3CntBackup);
            WRITE_16(REG_BG2CNT, PAUSE_SCREEN_DATA.bg2CntBackup);
            WRITE_16(REG_BLDCNT, PAUSE_SCREEN_DATA.bldcntBackup);
            WRITE_16(REG_BLDALPHA, PAUSE_SCREEN_DATA.bldalphaBackup);

            PAUSE_SCREEN_DATA.dispcnt = PAUSE_SCREEN_DATA.dispcntBackup;
            PAUSE_SCREEN_DATA.closeUpStage = 0;
            PAUSE_SCREEN_DATA.closeUpActive = FALSE;
            break;
    }
}

/**
 * @brief 7ce6c | 144 | Initializes the BSL diagram during a navigation conversation
 * 
*/
void NavConversationInitBslDiagram(void)
{
    if (gCurrentArea >= AREA_NORMAL_COUNT)
        return;

    BSL_DIAGRAM_DATA = sBslDiagram_Empty;

    if (PAUSE_SCREEN_DATA.screenType == PAUSE_SCREEN_TYPE_NORMAL)
        return;

    if (gPauseScreenFlag == 4)
        return;

    if (gCurrentArea != AREA_MAIN_DECK)
        BSL_DIAGRAM_DATA.angleIndex = sBslDiagramSectorAngles[sSectorNavTargetLocations[gCurrentArea]];
    else
        BSL_DIAGRAM_DATA.angleIndex = sBslDiagramSectorAngles[NAV_TARGET_LOC_SECTOR_1];

    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM].oamId = sBslDiagramOamIds[BSL_DIAGRAM_DATA.angleIndex];
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM].xPosition = 0x1C;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM].yPosition = 0x32;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM].priority = 1;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM].objMode = 0;

    UpdateMenuOamDataId(PAUSE_OAM_IDX_BSL_DIAGRAM_TARGET, PAUSE_OAM_ID_NONE);
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM_TARGET].priority = 1;

    if (gCurrentArea != AREA_MAIN_DECK)
        BSL_DIAGRAM_DATA.targetLocation = sSectorNavTargetLocations[gCurrentArea];
    else
        BSL_DIAGRAM_DATA.targetLocation = sMainDeckNavTargetLocations[gCurrentRoom + 1];
    
    NavConversationComputeBslDiagramRotation();
    DMA3_FILL_16(COLOR(19, 19, 30), PALRAM_OBJ + 10 * PAL_ROW_SIZE + 1 * sizeof(u16), 24);
}

/**
 * @brief 7cfb0 | 2cc | Updates the BSL diagram during a navigation conversation
 * 
*/
void NavConversationUpdateBslDiagram(void)
{
    s32 i;

    if (PAUSE_SCREEN_DATA.screenType == PAUSE_SCREEN_TYPE_NORMAL)
        return;

    if (gPauseScreenFlag == 4)
        return;

    APPLY_DELTA_TIME_INC(BSL_DIAGRAM_DATA.paletteTimer);

    if (BSL_DIAGRAM_DATA.paletteTimer > CONVERT_SECONDS(7/60.f))
    {
        BSL_DIAGRAM_DATA.paletteTimer = 0;
        
        BSL_DIAGRAM_DATA.paletteRow++;
        if (BSL_DIAGRAM_DATA.paletteRow > 5)
            BSL_DIAGRAM_DATA.paletteRow = 0;

        i = BSL_DIAGRAM_DATA.targetLocation;
        WRITE_16(PALRAM_OBJ + (10 * PAL_ROW_SIZE) + (i * sizeof(u16)),
            sBslDiagramTargetPal[BSL_DIAGRAM_DATA.paletteRow * PAL_ROW + i]);
    }

    if (BSL_DIAGRAM_DATA.targetMarkerState == 2)
    {
        BSL_DIAGRAM_DATA.targetMarkerState = 3;
        PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM_TARGET].xPosition = 0x1C;
        PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM_TARGET].yPosition = 0x32;
    }
    else if (BSL_DIAGRAM_DATA.targetMarkerState == 3)
    {
        i = sBslDiagramTargetAngles[gNavTargetLocation];
        if (i >= 0)
        {
            i += BSL_DIAGRAM_DATA.angleIndex;
            if (i >= BSL_DIAGRAM_ANGLES)
                i -= BSL_DIAGRAM_ANGLES;

            PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM_TARGET].xPosition =
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM].xPosition + sBslDiagramSectorTargetOffsets[i][0];
            PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM_TARGET].yPosition =
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM].yPosition + sBslDiagramSectorTargetOffsets[i][1];
            PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM_TARGET].oamId =
                sBslDiagramSectorTargetOffsets[i][2] + PAUSE_OAM_ID_BSL_DIAGRAM_TARGET_ABOVE;
        }
        else
        {
            i = gNavTargetLocation;
            PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM_TARGET].xPosition =
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM].xPosition + sBslDiagramMainDeckTargetOffsets[i][0];
            PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM_TARGET].yPosition =
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM].yPosition + sBslDiagramMainDeckTargetOffsets[i][1];
            PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM_TARGET].oamId =
                sBslDiagramMainDeckTargetOffsets[i][2] + PAUSE_OAM_ID_BSL_DIAGRAM_TARGET_ABOVE;
        }
    }

    if (BSL_DIAGRAM_DATA.state == 0)
        return;

    APPLY_DELTA_TIME_INC(BSL_DIAGRAM_DATA.rotationTimer);

    switch (BSL_DIAGRAM_DATA.state)
    {
        case 1:
            if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_REVEALING_TARGET)
                BSL_DIAGRAM_DATA.state = 2;
            break;

        case 2:
            if (!(PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_REVEALING_TARGET))
            {
                BSL_DIAGRAM_DATA.targetMarkerState = 2;
                BSL_DIAGRAM_DATA.state = 1;
            }
            break;
    
        case 3:
            if (BSL_DIAGRAM_DATA.rotationTimer > CONVERT_SECONDS(2/15.f))
            {
                BSL_DIAGRAM_DATA.rotationTimer = 0;
                
                BSL_DIAGRAM_DATA.angleIndex++;
                if (BSL_DIAGRAM_DATA.angleIndex >= BSL_DIAGRAM_ANGLES)
                    BSL_DIAGRAM_DATA.angleIndex = 0;
    
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM].oamId = sBslDiagramOamIds[BSL_DIAGRAM_DATA.angleIndex];
            }
            break;

        case 4:
            if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_REVEALING_TARGET)
            {
                BSL_DIAGRAM_DATA.state = 5;
                BSL_DIAGRAM_DATA.rotating = TRUE;
            }
            break;
    
        case 5:
            if (!(PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_REVEALING_TARGET))
            {
                BSL_DIAGRAM_DATA.state = 6;
                BSL_DIAGRAM_DATA.targetMarkerState = 2;
            }
            break;
    
        case 6:
            if (BSL_DIAGRAM_DATA.angleIndex == BSL_DIAGRAM_DATA.targetAngle)
            {
                BSL_DIAGRAM_DATA.state = 4;
                BSL_DIAGRAM_DATA.rotating = FALSE;
            }
            else if (BSL_DIAGRAM_DATA.rotationTimer > CONVERT_SECONDS(2/15.f))
            {
                BSL_DIAGRAM_DATA.rotationTimer = 0;
                BSL_DIAGRAM_DATA.angleIndex = BSL_DIAGRAM_DATA.angleIndex + BSL_DIAGRAM_DATA.rotationDirection;

                if (BSL_DIAGRAM_DATA.angleIndex >= BSL_DIAGRAM_ANGLES)
                    BSL_DIAGRAM_DATA.angleIndex = 0;
                else if (BSL_DIAGRAM_DATA.angleIndex < 0)
                    BSL_DIAGRAM_DATA.angleIndex = BSL_DIAGRAM_ANGLES - 1;
                
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BSL_DIAGRAM].oamId = sBslDiagramOamIds[BSL_DIAGRAM_DATA.angleIndex];
            }
            break;
    }
}

/**
 * @brief 7d27c | d0 | Computes the target angle and rotation direction for the BSL diagram during a navigation conversation
 * 
*/
void NavConversationComputeBslDiagramRotation(void)
{
    s32 diff;
    s32 sign1;
    s32 sign2;

    if (gNavTargetLocation == NAV_TARGET_LOC_NONE)
    {
        BSL_DIAGRAM_DATA.state = 0;
        return;
    }

    BSL_DIAGRAM_DATA.state = 1;

    if (PAUSE_SCREEN_DATA.conversationNumber == gPreviousNavConversation)
        BSL_DIAGRAM_DATA.targetMarkerState = 2;
    else
        BSL_DIAGRAM_DATA.targetMarkerState = 1;

    if (sBslDiagramSectorAngles[gNavTargetLocation] >= 0)
    {
        BSL_DIAGRAM_DATA.targetAngle = sBslDiagramSectorAngles[gNavTargetLocation];

        if (BSL_DIAGRAM_DATA.targetAngle != BSL_DIAGRAM_DATA.angleIndex)
        {
            BSL_DIAGRAM_DATA.state = 4;
            diff = BSL_DIAGRAM_DATA.targetAngle - BSL_DIAGRAM_DATA.angleIndex;
            sign1 = diff < 0 ? -1 : 1;

            if (diff * sign1 > BSL_DIAGRAM_ANGLES / 2)
            {
                sign2 = -1;
            }
            else
            {
                if (diff * sign1 == BSL_DIAGRAM_ANGLES / 2)
                    sign1 = 1;
                sign2 = 1;
            }

            BSL_DIAGRAM_DATA.rotationDirection = sign2 * sign1;
        }
    }
}
