#include "menus/erase_sram.h"

#include "globals.h"

#include "data/menus/erase_sram_data.h"

#include "constants/game_state.h"
#include "constants/menus/erase_sram.h"

const u32* sEraseSramTextGfxPointers[LANGUAGE_COUNT][2] = {
    [LANGUAGE_JAPANESE] = {
        sEraseSramMenuPromptJapaneseGfx,
        sEraseSramMenuConfirmJapaneseGfx
    },
    [LANGUAGE_HIRAGANA] = {
        sEraseSramMenuPromptJapaneseGfx,
        sEraseSramMenuConfirmJapaneseGfx
    },
    [LANGUAGE_ENGLISH] = {
        sEraseSramMenuPromptEnglishGfx,
        sEraseSramMenuConfirmEnglishGfx
    },
    [LANGUAGE_GERMAN] = {
        sEraseSramMenuPromptGermanGfx,
        sEraseSramMenuConfirmGermanGfx
    },
    [LANGUAGE_FRENCH] = {
        sEraseSramMenuPromptFrenchGfx,
        sEraseSramMenuConfirmFrenchGfx
    },
    [LANGUAGE_ITALIAN] = {
        sEraseSramMenuPromptItalianGfx,
        sEraseSramMenuConfirmItalianGfx
    },
    [LANGUAGE_SPANISH] = {
        sEraseSramMenuPromptSpanishGfx,
        sEraseSramMenuConfirmSpanishGfx
    }
};

const struct FrameData* sEraseSramMenuOam[ERASE_SRAM_OAM_ID_COUNT] = {
    [ERASE_SRAM_OAM_ID_NONE] = sEraseSramOam_CursorIdle,
    [ERASE_SRAM_OAM_ID_CURSOR_IDLE] = sEraseSramOam_CursorIdle,
    [ERASE_SRAM_OAM_ID_CURSOR_SELECTING] = sEraseSramOam_CursorSelecting,
    [ERASE_SRAM_OAM_ID_PROMPT_WINDOW_NO_SELECTED] = sEraseSramOam_PromptWindowNoSelected,
    [ERASE_SRAM_OAM_ID_PROMPT_WINDOW_YES_SELECTED] = sEraseSramOam_PromptWindowYesSelected,
    [ERASE_SRAM_OAM_ID_CONFIRM_WINDOW_NO_SELECTED] = sEraseSramOam_ConfirmWindowNoSelected,
    [ERASE_SRAM_OAM_ID_CONFIRM_WINDOW_YES_SELECTED] = sEraseSramOam_ConfirmWindowYesSelected
};

/**
 * @brief 809f0 | 11c | Main handler for the erase SRAM menu
 * 
 * @return s32 bool, leaving
*/
bools32 EraseSramHandler(void)
{
    bools32 leaving;

    leaving = FALSE;

    APPLY_DELTA_TIME_INC(ERASE_SRAM_DATA.timer);

    switch (gSubGameMode1)
    {
        case 0:
            EraseSramInit();
            gSubGameMode1++;
            break;

        case 1:
            if (gWrittenToBldy != 0)
            {
                gWrittenToBldy--;
                break;
            }

            ERASE_SRAM_DATA.bldcnt = (BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT) & ~BLDCNT_OBJ_FIRST_TARGET_PIXEL;
            ERASE_SRAM_DATA.bldyTarget = gWrittenToBldy;

            gSubGameMode1++;
            ERASE_SRAM_DATA.timer = 0;
            break;

        case 2:
            gSubGameMode2 = EraseSramProcessInput();
            if (gSubGameMode2 == ERASE_SRAM_INPUT_ACTION_NONE)
                break;

            ERASE_SRAM_DATA.timer = 0;
            if (gSubGameMode2 == ERASE_SRAM_INPUT_ACTION_ERASING)
                gSubGameMode1 = 5;
            else
                gSubGameMode1 = 3;
            break;

        case 3:
            if (ERASE_SRAM_DATA.timer <= CONVERT_SECONDS(2/3.f))
                break;

            ERASE_SRAM_DATA.bldcnt = BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT;

            ERASE_SRAM_DATA.timer = 0;
            gSubGameMode1++;
            break;

        case 4:
            if (gWrittenToBldy < BLDY_MAX_VALUE)
            {
                gWrittenToBldy++;
                break;
            }

            leaving = TRUE;
            break;

        case 5:
            if (ERASE_SRAM_DATA.timer <= CONVERT_SECONDS(2/3.f))
                break;

            ERASE_SRAM_DATA.bldcnt = BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_INCREASE_EFFECT;

            ERASE_SRAM_DATA.timer = 0;
            gSubGameMode1++;
            break;

        case 6:
            if (gWrittenToBldy < BLDY_MAX_VALUE)
            {
                gWrittenToBldy++;
            }
            else
            {
                EraseSram();
                leaving = TRUE;
            }
            break;
    }

    EraseSramProcessOam();
    ResetFreeOam();

    return leaving;
}

/**
 * @brief 80b0c | 50 | Handles input on the erase SRAM menu
 * 
 * @return s32 Input action
*/
s32 EraseSramProcessInput(void)
{
    s32 result;

    result = ERASE_SRAM_INPUT_ACTION_NONE;

    if (ERASE_SRAM_DATA.nextOption & ERASE_SRAM_OPTION_CHANGED_FLAG)
        EraseSramApplyInput();
    else
        result = EraseSramCheckForInput();

    // Update BLDY based on target
    if (ERASE_SRAM_DATA.bldyTarget != gWrittenToBldy)
    {
        if (ERASE_SRAM_DATA.bldyTarget > gWrittenToBldy)
            gWrittenToBldy++;
        else
            gWrittenToBldy--;
    }
    
    EraseSramUpdateCursorPosition();

    return result;
}

/**
 * @brief 80b5c | 90 | Applies input on the erase SRAM menu
 * 
*/
void EraseSramApplyInput(void)
{
    if (ERASE_SRAM_DATA.oam[0].oamId == ERASE_SRAM_OAM_ID_CURSOR_SELECTING)
        return;

    ERASE_SRAM_DATA.nextOption &= ~ERASE_SRAM_OPTION_CHANGED_FLAG;
    ERASE_SRAM_DATA.currentOption = ERASE_SRAM_DATA.nextOption;

    switch (ERASE_SRAM_DATA.nextOption)
    {
        case ERASE_SRAM_OPTION_QUESTION_NO:
            ERASE_SRAM_DATA.oam[2].oamId = sEraseSramQuestionWindowNoSelectedOamId;
            ERASE_SRAM_DATA.oam[1].oamId = ERASE_SRAM_OAM_ID_NONE;
            break;

        case ERASE_SRAM_OPTION_QUESTION_YES:
            ERASE_SRAM_DATA.oam[2].oamId = sEraseSramQuestionWindowYesSelectedOamId;
            ERASE_SRAM_DATA.oam[1].oamId = ERASE_SRAM_OAM_ID_NONE;
            break;

        case ERASE_SRAM_OPTION_CONFIRM_NO:
            ERASE_SRAM_DATA.oam[1].oamId = sEraseSramConfirmWindowNoSelectedOamId;
            break;

        case ERASE_SRAM_OPTION_CONFIRM_YES:
            ERASE_SRAM_DATA.oam[1].oamId = sEraseSramConfirmWindowYesSelectedOamId;
            break;
    }

    ERASE_SRAM_DATA.oam[1].animationDurationCounter = 0;
    ERASE_SRAM_DATA.oam[1].currentAnimationFrame = 0;

    ERASE_SRAM_DATA.oam[2].animationDurationCounter = 0;
    ERASE_SRAM_DATA.oam[2].currentAnimationFrame = 0;

    ERASE_SRAM_DATA.oam[0].oamId = ERASE_SRAM_OAM_ID_CURSOR_IDLE;
    ERASE_SRAM_DATA.oam[0].animationDurationCounter = 0;
    ERASE_SRAM_DATA.oam[0].currentAnimationFrame = 0;
}

/**
 * @brief 80bec | 10c | Checks for input on the erase SRAM menu
 * 
 * @return s32 Input action
*/
s32 EraseSramCheckForInput(void)
{
    s32 result;
    s32 sound;
    bools32 exiting;

    result = ERASE_SRAM_INPUT_ACTION_NONE;
    sound = ERASE_SRAM_SOUND_NONE;
    exiting = FALSE;

    switch (ERASE_SRAM_DATA.currentOption)
    {
        case ERASE_SRAM_OPTION_QUESTION_NO:
            if (gChangedInput & KEY_RIGHT)
            {
                ERASE_SRAM_DATA.nextOption = ERASE_SRAM_OPTION_CHANGED_FLAG | ERASE_SRAM_OPTION_QUESTION_YES;
                sound = ERASE_SRAM_SOUND_CURSOR;
            }
            else if (gChangedInput & KEY_A)
            {
                result = ERASE_SRAM_INPUT_ACTION_OPENING_SUB_WINDOW;
                sound = ERASE_SRAM_SOUND_CONFIRM;
                exiting = TRUE;
            }
            break;

        case ERASE_SRAM_OPTION_QUESTION_YES:
            if (gChangedInput & KEY_LEFT)
            {
                ERASE_SRAM_DATA.nextOption = ERASE_SRAM_OPTION_CHANGED_FLAG | ERASE_SRAM_OPTION_QUESTION_NO;
                sound = ERASE_SRAM_SOUND_CURSOR;
            }
            else if (gChangedInput & KEY_A)
            {
                ERASE_SRAM_DATA.nextOption = ERASE_SRAM_OPTION_CHANGED_FLAG | ERASE_SRAM_OPTION_CONFIRM_NO;
                sound = ERASE_SRAM_SOUND_CONFIRM;
                ERASE_SRAM_DATA.bldyTarget = 4;
            }
            break;

        case ERASE_SRAM_OPTION_CONFIRM_NO:
            if (gChangedInput & KEY_RIGHT)
            {
                ERASE_SRAM_DATA.nextOption = ERASE_SRAM_OPTION_CHANGED_FLAG | ERASE_SRAM_OPTION_CONFIRM_YES;
                sound = ERASE_SRAM_SOUND_CURSOR;
            }
            else if (gChangedInput & (KEY_A | KEY_B))
            {
                ERASE_SRAM_DATA.nextOption = ERASE_SRAM_OPTION_CHANGED_FLAG | ERASE_SRAM_OPTION_QUESTION_NO;
                ERASE_SRAM_DATA.bldyTarget = 0;

                if (gChangedInput & KEY_A)
                    sound = ERASE_SRAM_INPUT_ACTION_ERASING;
                else
                    sound = ERASE_SRAM_SOUND_REFUSE;
            }
            break;

        case ERASE_SRAM_OPTION_CONFIRM_YES:
            if (gChangedInput & KEY_LEFT)
            {
                ERASE_SRAM_DATA.nextOption = ERASE_SRAM_OPTION_CHANGED_FLAG | ERASE_SRAM_OPTION_CONFIRM_NO;
                sound = ERASE_SRAM_SOUND_CURSOR;
            }
            else if (gChangedInput & KEY_A)
            {
                result = ERASE_SRAM_INPUT_ACTION_ERASING;
                sound = ERASE_SRAM_SOUND_SELECT_YES;
                exiting = TRUE;

            }
            else if (gChangedInput & KEY_B)
            {
                ERASE_SRAM_DATA.nextOption = ERASE_SRAM_OPTION_CHANGED_FLAG | ERASE_SRAM_OPTION_QUESTION_NO;
                sound = ERASE_SRAM_SOUND_REFUSE;
                ERASE_SRAM_DATA.bldyTarget = 0;
            }
            break;
    }

    if (exiting)
    {
        ERASE_SRAM_DATA.oam[0].oamId = ERASE_SRAM_OAM_ID_CURSOR_SELECTING;
        ERASE_SRAM_DATA.oam[0].animationDurationCounter = 0;
        ERASE_SRAM_DATA.oam[0].currentAnimationFrame = 0;
    }

    if (sEraseSramMenuSoundIds[sound])
        SoundPlay(sEraseSramMenuSoundIds[sound]);

    return result;
}

/**
 * @brief 80cf8 | 200 | Initializes the erase SRAM menu
 * 
*/
void EraseSramInit(void)
{
    WRITE_16(REG_IME, FALSE);
    WRITE_16(REG_DISPSTAT, READ_16(REG_DISPSTAT) & ~DSTAT_IF_HBLANK);
    WRITE_16(REG_IE, READ_16(REG_IE) & ~IF_HBLANK);
    WRITE_16(REG_IME, TRUE);
    
    CallbackSetVBlank(EraseSramLoadingVBlank);

    WRITE_16(REG_BLDCNT, BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_INCREASE_EFFECT);

    gWrittenToBldy = BLDY_MAX_VALUE;
    WRITE_16(REG_BLDY, BLDY_MAX_VALUE);

    DMA3_FILL_32(0, &gNonGameplayRam, sizeof(gNonGameplayRam));

    ClearGfxRam();
    gNextOamSlot = 0;
    ResetFreeOam();

    ERASE_SRAM_DATA.language = gLanguage;
    if (INVALID_EU_LANGUAGE(ERASE_SRAM_DATA.language))
    {
        ERASE_SRAM_DATA.language = LANGUAGE_ENGLISH;
        gLanguage = 0;
    }

    while (READ_16(REG_VCOUNT) >= 21 && READ_16(REG_VCOUNT) <= SCREEN_SIZE_Y);

    DMA3_COPY_16(sEraseSramMenuBackgroundPal, PALRAM_BASE, ARRAY_SIZE(sEraseSramMenuBackgroundPal));
    DMA3_COPY_16(sEraseSramMenuObjectPal, PALRAM_OBJ, ARRAY_SIZE(sEraseSramMenuObjectPal));

    LZ77UncompVram(sEraseSramMenuBackgroundGfx, VRAM_BASE + 0x1000);
    LZ77UncompVram(sEraseSramMenuObjectGfx, VRAM_BASE + 0x12000);

    LZ77UncompVram(sEraseSramTextGfxPointers[ERASE_SRAM_DATA.language][0], VRAM_BASE);
    LZ77UncompVram(sEraseSramTextGfxPointers[ERASE_SRAM_DATA.language][1], VRAM_BASE + 0x11000);
    LZ77UncompVram(sEraseSramTextGfxPointers[ERASE_SRAM_DATA.language][0], VRAM_OBJ);

    LZ77UncompVram(sEraseSramMenuBoxTilemap, VRAM_BASE + 0xD000);
    LZ77UncompVram(sEraseSramMenuBackgroundTilemap, VRAM_BASE + 0xF000);

    WRITE_16(REG_BG0CNT, 0);
    WRITE_16(REG_BG2CNT, 0);
    
    WRITE_16(REG_BG1CNT, CREATE_BGCNT(0, 26, BGCNT_HIGH_MID_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG3CNT, CREATE_BGCNT(0, 30, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256));

    gWrittenToBldalpha_Evb = 0;
    WRITE_16(REG_BLDALPHA, 0);

    gUnk_3000be3 = 0;

    gBg1XPosition = 0;
    gBg1YPosition = 0;
    gBg3XPosition = 0;
    gBg3YPosition = 0;

    EraseSramResetOam();
    EraseSramProcessOam();

    WRITE_16(REG_DISPCNT, DCNT_BG1 | DCNT_BG3 | DCNT_OBJ);

    CallbackSetVBlank(EraseSramVBlank);
}

/**
 * @brief 80ef8 | 5c | Resets OAM on the erase SRAM menu
 * 
*/
void EraseSramResetOam(void)
{
    ERASE_SRAM_DATA.currentOption = 0;
    ERASE_SRAM_DATA.nextOption = 0x80;

    ERASE_SRAM_DATA.oam[2].oamId = sEraseSramQuestionWindowNoSelectedOamId;
    ERASE_SRAM_DATA.oam[2].animationDurationCounter = 0;
    ERASE_SRAM_DATA.oam[2].currentAnimationFrame = 0;
    ERASE_SRAM_DATA.oam[2].yPosition = sEraseSramMenuCursorPosition[0][1];
    ERASE_SRAM_DATA.oam[2].xPosition = sEraseSramMenuCursorPosition[0][0];

    ERASE_SRAM_DATA.oam[0].oamId = ERASE_SRAM_OAM_ID_CURSOR_IDLE;
    ERASE_SRAM_DATA.oam[0].animationDurationCounter = 0;
    ERASE_SRAM_DATA.oam[0].currentAnimationFrame = 0;

    ERASE_SRAM_DATA.oam[1].oamId = ERASE_SRAM_OAM_ID_NONE;
    ERASE_SRAM_DATA.oam[1].animationDurationCounter = 0;
    ERASE_SRAM_DATA.oam[1].currentAnimationFrame = 0;
    ERASE_SRAM_DATA.oam[1].yPosition = sEraseSramMenuCursorPosition[1][1];
    ERASE_SRAM_DATA.oam[1].xPosition = sEraseSramMenuCursorPosition[1][0];

    EraseSramUpdateCursorPosition();
}

/**
 * @brief 80f54 | 4c | Updates the cursor position on the erase SRAM menu
 * 
*/
void EraseSramUpdateCursorPosition(void)
{
    // Panel position + option position
    ERASE_SRAM_DATA.oam[0].yPosition = sEraseSramMenuCursorPosition[DIV_SHIFT(ERASE_SRAM_DATA.currentOption, 2)][1] +
        sEraseSramMenuCursorPositionOffset[ERASE_SRAM_DATA.currentOption][1];

    ERASE_SRAM_DATA.oam[0].xPosition = sEraseSramMenuCursorPosition[DIV_SHIFT(ERASE_SRAM_DATA.currentOption, 2)][0] +
        sEraseSramMenuCursorPositionOffset[ERASE_SRAM_DATA.currentOption][0];
}

/**
 * @brief 80fa0 | 78 | V-blank for the erase SRAM menu
 * 
*/
void EraseSramVBlank(void)
{
    DMA3_COPY_32(gOamData, OAM_BASE, OAM_SIZE / sizeof(u32));

    WRITE_16(REG_BLDY, gWrittenToBldy);

    WRITE_16(REG_BG1HOFS, gBg1XPosition);
    WRITE_16(REG_BG1VOFS, gBg1YPosition);

    WRITE_16(REG_BG3HOFS, gBg3XPosition);
    WRITE_16(REG_BG3VOFS, gBg3YPosition);

    if (ERASE_SRAM_DATA.bldcnt != 0)
    {
        WRITE_16(REG_BLDCNT, ERASE_SRAM_DATA.bldcnt);
        ERASE_SRAM_DATA.bldcnt = 0;
    }
}

/**
 * @brief 81018 | c | V-blank for the erase SRAM menu when it's loading
 * 
*/
void EraseSramLoadingVBlank(void)
{
    UpdateAudio();
}

/**
 * @brief 81024 | 148 | Processes OAM on the erase SRAM menu
 * 
*/
void EraseSramProcessOam(void)
{
    u16* dst;
    s32 nextSlot;
    s32 currSlot;
    s32 i;
    s32 oamId;
    const struct FrameData* pFrame;
    s16 yOffset;
    s16 xOffset;
    const u16* src;
    u16 attr;

    gNextOamSlot = 0;
    dst = (u16*)gOamData;
    nextSlot = 0;
    currSlot = 0;

    for (i = 0; i < 3; i++)
    {
        if (ERASE_SRAM_DATA.oam[i].oamId == ERASE_SRAM_OAM_ID_NONE)
            continue;

        oamId = ERASE_SRAM_DATA.oam[i].oamId;
        if (oamId != ERASE_SRAM_OAM_ID_NONE)
        {
            if (oamId >= ERASE_SRAM_OAM_ID_NONE)
            {
                if (oamId < ERASE_SRAM_OAM_ID_COUNT)
                {
                    pFrame = sEraseSramMenuOam[oamId];
                    if (ERASE_SRAM_DATA.oam[i].animationDurationCounter >= pFrame[ERASE_SRAM_DATA.oam[i].currentAnimationFrame].timer)
                    {
                        ERASE_SRAM_DATA.oam[i].animationDurationCounter = 0;
                        ERASE_SRAM_DATA.oam[i].currentAnimationFrame++;
        
                        if (pFrame[ERASE_SRAM_DATA.oam[i].currentAnimationFrame].timer == 0)
                            ERASE_SRAM_DATA.oam[i].currentAnimationFrame = 0;
                    }
                }
            }
        }

        ERASE_SRAM_DATA.oam[i].animationDurationCounter++;
        
        yOffset = ERASE_SRAM_DATA.oam[i].yPosition - gBg1YPosition;
        xOffset = ERASE_SRAM_DATA.oam[i].xPosition - gBg1XPosition;
        
        pFrame += ERASE_SRAM_DATA.oam[i].currentAnimationFrame;
        src = pFrame->pFrame;
        nextSlot += *src++;        

        for (; currSlot < nextSlot; currSlot++)
        {
            attr = *src++;
            *dst++ = attr;
            gOamData[currSlot].split.y = attr + yOffset;
            
            attr = *src++;
            *dst++ = attr;
            gOamData[currSlot].split.x = (attr + xOffset) & 0x1FF;
            
            *dst++ = *src++;
            gOamData[currSlot].split.priority = 1;

            dst++;
        }
    }

    gNextOamSlot = nextSlot;
}
