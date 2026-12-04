#include "nav_conversation.h"

#include "globals.h"

#include "data/event_data.h"
#include "data/menus/pause_screen_misc_data.h"
#include "data/nav_conversation_data.h"

#include "constants/audio.h"
#include "constants/event.h"
#include "constants/game_state.h"
#include "constants/text.h"

#include "structs/event.h"
#include "structs/connection.h"
#include "structs/minimap.h"

#define KEY_ADVANCE_TEXT (KEY_A | KEY_B | KEY_DOWN)

#define PAUSE_SCREEN_TEXT_CONTROL_CHAR PAUSE_SCREEN_DATA.textWork[0][PAUSE_SCREEN_DATA.textBox]
#define PAUSE_SCREEN_TEXT_CURR_LENGTH PAUSE_SCREEN_DATA.textWork[1][PAUSE_SCREEN_DATA.textBox]

extern u16** sNavConversationTextPointers[LANGUAGE_COUNT];
extern u16** sMessageTextPointers[LANGUAGE_COUNT];


/**
 * @brief 79afc | 600 | Processes text during a navigation conversation
 * 
*/
void NavConversationProcessText(void)
{
    u8* dst;
    bools32 fastText;
    s32 value;
    u16* pText;
    s32 charCategory;
    u16 charControl;
    s32 tmp;
    s16 pixel;

    if (PAUSE_SCREEN_DATA.navSpeaker != NAV_SPEAKER_ADAM)
    {
        if (!(PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_TOP_TEXT_BOX_OPEN))
            return;
    }
    else
    {
        if (!(PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_BOTTOM_TEXT_BOX_OPEN))
            return;
    }

    if (PAUSE_SCREEN_DATA.textBox != NAV_TEXT_BOX_BOTTOM)
        dst = VRAM_BASE + 0x6000;
    else
        dst = VRAM_BASE + 0x7000;
        
    fastText = FALSE;

    if (PAUSE_SCREEN_TEXT_CONTROL_CHAR == CHAR_NEXT_PAGE_ARROW)
    {
        if (!(gChangedInput & KEY_ADVANCE_TEXT))
            return;
        
        SoundPlay(SOUND_203);
        PAUSE_SCREEN_TEXT_CONTROL_CHAR = 0;

        if (PAUSE_SCREEN_TEXT_CURR_LENGTH > TEXT_LINE_WIDTH)
            TextClearGraphics(2);

        PAUSE_SCREEN_TEXT_CURR_LENGTH = TEXT_LINE_WIDTH;
        PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_NAV_TEXT_CURSOR;
        PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].animationDurationCounter = 0;
        PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].currentAnimationFrame = 0;
        return;
    }

    if (PAUSE_SCREEN_TEXT_CONTROL_CHAR == CHAR_NEWLINE)
    {
        PAUSE_SCREEN_TEXT_CONTROL_CHAR = 0;

        if (PAUSE_SCREEN_TEXT_CURR_LENGTH > TEXT_LINE_WIDTH)
            TextClearGraphics(2);

        PAUSE_SCREEN_TEXT_CURR_LENGTH = TEXT_LINE_WIDTH;
        PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_NAV_TEXT_CURSOR;
        PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].animationDurationCounter = 0;
        PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].currentAnimationFrame = 0;
        return;
    }

    if (PAUSE_SCREEN_TEXT_CONTROL_CHAR == CHAR_NEW_PAGE)
    {
        if (!(gChangedInput & KEY_ADVANCE_TEXT))
            return;

        SoundPlay(SOUND_203);
        PAUSE_SCREEN_TEXT_CONTROL_CHAR = 0;

        TextClearGraphics(1);
        
        PAUSE_SCREEN_TEXT_CURR_LENGTH = 0;
        PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_NAV_TEXT_CURSOR;
        PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].animationDurationCounter = 0;
        PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].currentAnimationFrame = 0;
        return;
    }

    if (PAUSE_SCREEN_TEXT_CONTROL_CHAR == CHAR_TARGET_WAIT)
    {
        if (!(PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_REVEALING_TARGET))
            PAUSE_SCREEN_TEXT_CONTROL_CHAR = 0;
        return;
    }

    if (PAUSE_SCREEN_DATA.textDelayTimer != 0)
    {
        APPLY_DELTA_TIME_DEC(PAUSE_SCREEN_DATA.textDelayTimer);
        return;
    }

    if (PAUSE_SCREEN_DATA.ignoreHeldInput && !(gButtonInput & KEY_ADVANCE_TEXT))
        PAUSE_SCREEN_DATA.ignoreHeldInput = FALSE;

    APPLY_DELTA_TIME_INC(PAUSE_SCREEN_TEXT_CONTROL_CHAR);

    if ((gButtonInput & KEY_ADVANCE_TEXT) && !PAUSE_SCREEN_DATA.ignoreHeldInput)
        fastText = TRUE;
    else if (PAUSE_SCREEN_TEXT_CONTROL_CHAR < PAUSE_SCREEN_DATA.textSpeed)
        return;

    PAUSE_SCREEN_TEXT_CONTROL_CHAR = 0;

    value = (PAUSE_SCREEN_DATA.conversationNumber - 1) * 2;
    if (PAUSE_SCREEN_DATA.conversationNumber == gPreviousNavConversation)
        value++;

    pText = sNavConversationTextPointers[gLanguage][value];
    pText += PAUSE_SCREEN_DATA.textCharIndex;
    PAUSE_SCREEN_DATA.textCharIndex++;

    while (TRUE)
    {
        value = TEXT_STATE_DRAW_CHAR;
        charCategory = *pText >> 12;
        charControl = *pText & CHAR_MASK;
    
        switch (charCategory)
        {
            case 0xF:
                if (*pText == CHAR_TERMINATOR)
                {
                    PAUSE_SCREEN_DATA.navConvMode = CONV_MODE_TEXT_END;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_NAV_TEXT_ARROW;
                    value = TEXT_STATE_AWAIT_INPUT;
                }
                else if (*pText == CHAR_NEWLINE)
                {
                    PAUSE_SCREEN_TEXT_CONTROL_CHAR = CHAR_NEWLINE;
                    value = TEXT_STATE_END_FRAME;
                }
                else if (*pText == CHAR_NEW_PAGE)
                {
                    PAUSE_SCREEN_TEXT_CONTROL_CHAR = CHAR_NEW_PAGE;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_NAV_TEXT_ARROW;
                    PAUSE_SCREEN_DATA.ignoreHeldInput = TRUE;
                    value = TEXT_STATE_AWAIT_INPUT;
                }
                else if (*pText == CHAR_NEXT_PAGE_ARROW)
                {
                    PAUSE_SCREEN_TEXT_CONTROL_CHAR = CHAR_NEXT_PAGE_ARROW;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_NAV_TEXT_ARROW;
                    PAUSE_SCREEN_DATA.ignoreHeldInput = TRUE;
                    value = TEXT_STATE_AWAIT_INPUT;
                }
                else if (*pText == CHAR_OBJECTIVE)
                {
                    PAUSE_SCREEN_DATA.navConvMode = CONV_MODE_OBJECTIVE;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_NAV_TEXT_ARROW;
                    value = TEXT_STATE_AWAIT_INPUT;
                }
                break;
    
            case 0xE:
                if (charControl == 0xE000)
                {
                    if (*pText == CHAR_TARGET)
                    {
                        if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_TARGET_SCROLL_PENDING)
                            PAUSE_SCREEN_DATA.navConvStatus |= CONV_STATUS_REVEALING_TARGET;
                    }
                    else if (*pText == CHAR_TARGET_WAIT)
                    {
                        PAUSE_SCREEN_TEXT_CONTROL_CHAR = CHAR_TARGET_WAIT;
                        value = TEXT_STATE_END_FRAME;
                    }
                }
                else if (charControl == CHAR_DELAY_MASK)
                {
                    PAUSE_SCREEN_DATA.textDelayTimer = LOW_BYTE(*pText);
                }
                else if (charControl == CHAR_SPEAKER_MASK)
                {
                    if (*pText == CHAR_SPEAKER_SAMUS)
                    {
                        PAUSE_SCREEN_DATA.navConvStatus |= CONV_STATUS_SPEAKER_SAMUS;
                        PAUSE_SCREEN_DATA.textBox = NAV_TEXT_BOX_TOP;
                        PAUSE_SCREEN_DATA.textCursorOamIndex = PAUSE_OAM_IDX_TOP_TEXT_BOX_CURSOR;
                    }
                    else if (*pText == CHAR_SPEAKER_FEDERATION)
                    {
                        PAUSE_SCREEN_DATA.navConvStatus |= CONV_STATUS_SPEAKER_FEDERATION;
                        PAUSE_SCREEN_DATA.textBox = NAV_TEXT_BOX_TOP;
                        PAUSE_SCREEN_DATA.textCursorOamIndex = PAUSE_OAM_IDX_TOP_TEXT_BOX_CURSOR;
                    }
                    else // CHAR_SPEAKER_ADAM
                    {
                        PAUSE_SCREEN_DATA.navConvStatus |= CONV_STATUS_SPEAKER_ADAM;
                        PAUSE_SCREEN_DATA.textBox = NAV_TEXT_BOX_BOTTOM;
                        PAUSE_SCREEN_DATA.textCursorOamIndex = PAUSE_OAM_IDX_CURSOR;
                    }

                    PAUSE_SCREEN_DATA.navSpeaker = LOW_BYTE(*pText);
                }
                else if (charControl == CHAR_POP_UP_MASK)
                {
                    if (*pText == CHAR_POP_UP_OPEN)
                        PAUSE_SCREEN_DATA.navConvStatus |= CONV_STATUS_POP_UP_OPEN;
                    else if (*pText == CHAR_POP_UP_CLOSE)
                        PAUSE_SCREEN_DATA.navConvStatus &= ~CONV_STATUS_POP_UP_OPEN;
                }

                value = TEXT_STATE_END_FRAME;
                break;
            
            case 0xC: // ?
                PAUSE_SCREEN_DATA.navConvMode = CONV_MODE_FORCE_END;
                value = TEXT_STATE_END_FRAME;
                break;
            
            case 0xB:
                if (*pText == CHAR_SAMUS_FACE)
                {
                    PAUSE_SCREEN_DATA.closeUpActive = TRUE;
                    value = TEXT_STATE_END_FRAME;
                }
                else if (*pText == CHAR_SA_X_FACE)
                {
                    PAUSE_SCREEN_DATA.closeUpActive = TRUE;
                    value = TEXT_STATE_END_FRAME;
                }
                else if (*pText == CHAR_GAME_START)
                {
                    if (PAUSE_SCREEN_DATA.navConvMode != CONV_MODE_REPEAT_PROMPT &&
                        PAUSE_SCREEN_DATA.navConvMode != CONV_MODE_OBJECTIVE_PROMPT)
                    {
                        PlayMusic(MUSIC_SILENCE_1_SHIP, 2);
                        SoundEventUpdate(SOUND_EVENT_FIRST_CONVERSATION_STARTED, SEVENT_TTYPE_ROOM_EVENT);
                    }
                    value = TEXT_STATE_CONTINUE;
                }
                break;
    
            case 0xA: // Stop music
                tmp = PAUSE_SCREEN_DATA.conversationOnRepeat != 0;
                unk_3c14(*pText & 0xFFF, tmp != 0);
                value = TEXT_STATE_CONTINUE;
                break;
            
            case 9: // Play music
                tmp = PAUSE_SCREEN_DATA.conversationOnRepeat != 0;
                unk_3bd4(*pText & 0xFFF, tmp != 0);
                value = TEXT_STATE_CONTINUE;
                break;
            
            case 8:
                if (charControl == CHAR_GAP_MASK)
                {
                    PAUSE_SCREEN_TEXT_CURR_LENGTH += LOW_BYTE(*pText);
                }
                else if (charControl == CHAR_COLOR_MASK)
                {
                    PAUSE_SCREEN_DATA.textColor = LOW_BYTE(*pText);
                }
                else if (charControl == CHAR_SPEED_MASK)
                {
                    PAUSE_SCREEN_DATA.textSpeed = LOW_BYTE(*pText);
                    if (PAUSE_SCREEN_DATA.textSpeed == 0)
                        PAUSE_SCREEN_DATA.textSpeed = NAV_TEXT_SPEED;
                }
                else if (charControl == CHAR_INDENT_MASK)
                {
                    if (PAUSE_SCREEN_TEXT_CURR_LENGTH >= TEXT_LINE_WIDTH)
                        PAUSE_SCREEN_TEXT_CURR_LENGTH = TEXT_LINE_WIDTH;
                    else
                        PAUSE_SCREEN_TEXT_CURR_LENGTH = 0;
                    
                    PAUSE_SCREEN_TEXT_CURR_LENGTH += LOW_BYTE(*pText);
                }
                
                value = TEXT_STATE_CONTINUE;
                break;
        }
    
        if (value == TEXT_STATE_CONTINUE)
        {
            PAUSE_SCREEN_DATA.textCharIndex++;
            pText++;
        }
        else
        {
            break;
        }
    }

    if (value == TEXT_STATE_AWAIT_INPUT)
    {
        PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].animationDurationCounter = 0;
        PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].currentAnimationFrame = 0;
        return;
    }

    if (value == TEXT_STATE_END_FRAME)
        return;

    PAUSE_SCREEN_DATA.navConvCharacterWidth = TextGetCharacterWidth(*pText);
    value = PAUSE_SCREEN_TEXT_CURR_LENGTH + PAUSE_SCREEN_DATA.navConvCharacterWidth;

    // Check if past end of text box
    if (value > 2 * TEXT_LINE_WIDTH)
    {
        TextClearGraphics(2);
        PAUSE_SCREEN_TEXT_CURR_LENGTH = TEXT_LINE_WIDTH;
    }
    else if (value > TEXT_LINE_WIDTH && PAUSE_SCREEN_TEXT_CURR_LENGTH < TEXT_LINE_WIDTH)
    {
        // Just reached second line
        PAUSE_SCREEN_TEXT_CURR_LENGTH = TEXT_LINE_WIDTH;
    }

    // This code accomplishes nothing
    if (PAUSE_SCREEN_TEXT_CURR_LENGTH == 0)
        PAUSE_SCREEN_TEXT_CURR_LENGTH = 0;
    else if (PAUSE_SCREEN_TEXT_CURR_LENGTH == TEXT_LINE_WIDTH)
        PAUSE_SCREEN_TEXT_CURR_LENGTH = TEXT_LINE_WIDTH;

    value = PAUSE_SCREEN_TEXT_CURR_LENGTH;
    if (PAUSE_SCREEN_TEXT_CURR_LENGTH >= TEXT_LINE_WIDTH)
    {
        dst += 0x800;
        value -= TEXT_LINE_WIDTH;
    }

    value = DIV_SHIFT(value, TILE_DIM) * TILE_SIZE;
    dst += value;
    pixel = MOD_AND(PAUSE_SCREEN_TEXT_CURR_LENGTH, TILE_DIM);
    TextDrawCharacter(*pText, (u32*)dst, PAUSE_SCREEN_DATA.navConvCharacterWidth, pixel, PAUSE_SCREEN_DATA.textColor);

    // Play a sound when non-space characters appear
    if (!fastText && *pText != CHAR_SPACE)
    {
        if (PAUSE_SCREEN_DATA.navSpeaker == NAV_SPEAKER_SAMUS)
        {
            PlayCharacterAppearingSound(*pText, 0x21);
            PAUSE_SCREEN_DATA.navPortrait = NAV_PORTRAIT_SAMUS;
        }
        else if (PAUSE_SCREEN_DATA.navSpeaker == NAV_SPEAKER_FEDERATION)
        {
            PlayCharacterAppearingSound(*pText, 0x41);
            PAUSE_SCREEN_DATA.navPortrait = NAV_PORTRAIT_FEDERATION;
        }
        else // NAV_SPEAKER_ADAM
        {
            PlayCharacterAppearingSound(*pText, 1);
            PAUSE_SCREEN_DATA.navPortrait = NAV_PORTRAIT_ADAM;
        }
    }

    value = TRUE;

    // Check if the next character would end the line
    if (pText[1] & 0x8000)
        value = (pText[1] & 0xF000) != 0xF000;

    if (value)
        PAUSE_SCREEN_TEXT_CURR_LENGTH += PAUSE_SCREEN_DATA.navConvCharacterWidth;
}

/**
 * @brief 7a0fc | 1e0 | Process the objective prompt text during a navigation conversation
 * 
 * @param messageOffset Offset added to the message ID (0 for "objective clear?" and 1 for "confirm objective?")
 * @return s32 bool, ended
*/
bools32 NavConversationProcessObjectivePromptText(u8 messageOffset)
{
    bools32 ended;
    u8 secondLine;
    u8* dst;
    u16* pText;
    u16 charControl;
    s32 indent;
    s16 pixel;

    if (!(PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_BOTTOM_TEXT_BOX_OPEN))
        return FALSE;

    ended = FALSE;
    secondLine = FALSE;

    while (TRUE)
    {
        // TODO: Message enum
        pText = sMessageTextPointers[gLanguage][43 + messageOffset];
        dst = VRAM_BASE + 0x7000;
        pText += PAUSE_SCREEN_DATA.objectiveCharIndex;
    
        if (*pText == CHAR_NEWLINE)
        {
            PAUSE_SCREEN_DATA.objectiveCharTimer = 0;
            PAUSE_SCREEN_DATA.navConvTextIndent = TEXT_LINE_WIDTH;
            PAUSE_SCREEN_DATA.objectiveCharIndex++;
            continue;
        }

        charControl = *pText & CHAR_MASK;

        if (charControl == CHAR_GAP_MASK)
        {
            PAUSE_SCREEN_DATA.objectiveCharTimer = 0;
            PAUSE_SCREEN_DATA.navConvTextIndent += LOW_BYTE(*pText);
            PAUSE_SCREEN_DATA.objectiveCharIndex++;
            continue;
        }

        if (charControl == CHAR_INDENT_MASK)
        {
            PAUSE_SCREEN_DATA.objectiveCharTimer = 0;

            if (PAUSE_SCREEN_DATA.navConvTextIndent >= TEXT_LINE_WIDTH)
                PAUSE_SCREEN_DATA.navConvTextIndent = TEXT_LINE_WIDTH;
            else
                PAUSE_SCREEN_DATA.navConvTextIndent = 0;
            
            PAUSE_SCREEN_DATA.navConvTextIndent += LOW_BYTE(*pText);
            
            if (*pText == (CHAR_INDENT_MASK | 0xA0))
                PAUSE_SCREEN_DATA.navConvTextIndent -= 16;
            
            PAUSE_SCREEN_DATA.objectiveCharIndex++;
            continue;
        }

        if (!secondLine)
        {
            if (*pText != CHAR_SPACE && PAUSE_SCREEN_DATA.navConvTextIndent < TEXT_LINE_WIDTH)
            {
                if (PAUSE_SCREEN_DATA.ignoreHeldInput && !(gButtonInput & KEY_ADVANCE_TEXT))
                    PAUSE_SCREEN_DATA.ignoreHeldInput = FALSE;

                PAUSE_SCREEN_DATA.objectiveCharTimer++;
                if ((!(gButtonInput & KEY_ADVANCE_TEXT) || PAUSE_SCREEN_DATA.ignoreHeldInput) &&
                    PAUSE_SCREEN_DATA.objectiveCharTimer < NAV_TEXT_SPEED)
                {
                    break;
                }
            }

            PAUSE_SCREEN_DATA.objectiveCharTimer = 0;
        }

        PAUSE_SCREEN_DATA.navConvCharacterWidth = TextGetCharacterWidth(*pText);

        if (PAUSE_SCREEN_DATA.navConvTextIndent + PAUSE_SCREEN_DATA.navConvCharacterWidth > TEXT_LINE_WIDTH &&
            PAUSE_SCREEN_DATA.navConvTextIndent < TEXT_LINE_WIDTH)
        {
            PAUSE_SCREEN_DATA.navConvTextIndent = TEXT_LINE_WIDTH;
        }

        // This code accomplishes nothing
        if (PAUSE_SCREEN_DATA.navConvTextIndent == 0)
            PAUSE_SCREEN_DATA.navConvTextIndent = 0;
        else if (PAUSE_SCREEN_DATA.navConvTextIndent == TEXT_LINE_WIDTH)
            PAUSE_SCREEN_DATA.navConvTextIndent = TEXT_LINE_WIDTH;

        if (*pText != CHAR_SPACE)
        {
            PlayCharacterAppearingSound(*pText, 1);
            indent = PAUSE_SCREEN_DATA.navConvTextIndent;

            if (PAUSE_SCREEN_DATA.navConvTextIndent >= TEXT_LINE_WIDTH)
            {
                secondLine = TRUE;
                dst += 0x800;
                indent -= TEXT_LINE_WIDTH;
            }

            dst += DIV_SHIFT(indent, TILE_DIM) * TILE_SIZE;
            pixel = MOD_AND(PAUSE_SCREEN_DATA.navConvTextIndent, TILE_DIM);
            TextDrawCharacter(*pText, (u32*)dst, PAUSE_SCREEN_DATA.navConvCharacterWidth, pixel, 0);
        }

        PAUSE_SCREEN_DATA.navConvTextIndent += PAUSE_SCREEN_DATA.navConvCharacterWidth;
        PAUSE_SCREEN_DATA.objectiveCharIndex++;
        
        if (pText[1] == CHAR_TERMINATOR)
            ended = TRUE;
        
        if (!secondLine || ended)
            break;
    }

    return ended;
}

/**
 * @brief 7a2dc | c8 | Finds the current navigation conversation based on the event and initializes OAM
 * 
*/
void NavConversationGetCurrentConversation(void)
{
    s32 event;
    u8 navConversation;

    for (event = gEventCounter; event > 0; event--)
    {
        if (sEventLocationAndNavigationInfo[event].navConversation != NAV_CONV_NONE)
            break;
    }

    navConversation = sEventLocationAndNavigationInfo[event].navConversation;
    PAUSE_SCREEN_DATA.conversationNumber = navConversation;

    if (navConversation == gPreviousNavConversation)
        PAUSE_SCREEN_DATA.conversationOnRepeat = TRUE;
    else
        PAUSE_SCREEN_DATA.conversationOnRepeat = FALSE;

    TextClearGraphics(0);
    NavConversationUpdateTarget(TRUE);
    NavConversationSetupOam();
    
    PAUSE_SCREEN_DATA.bottomTextBoxOamStage = 0;
    PAUSE_SCREEN_DATA.bottomTextBoxOamTimer = 0;
    PAUSE_SCREEN_DATA.topTextBoxOamStage = 0;
    PAUSE_SCREEN_DATA.topTextBoxOamTimer = 0;
    PAUSE_SCREEN_DATA.transitionFlags = 0;
    PAUSE_SCREEN_DATA.transitionStage = 0;
    PAUSE_SCREEN_DATA.transitionTimer = 0;
}

/**
 * @brief 7a3a4 | ab0 | Main handler for navigation conversations
 * 
 * @return s32 bool, finished
*/
bools32 NavConversationHandler(void)
{
    bools32 finished;
    s32 value;
    u16 length;

    NavConversationTransitionHandler();
    NavigationConversionScrollToTarget();
    NavConversationPopUpHandler();
    NavConversationUpdateBottomTextBoxOam();
    NavConversationUpdateTopTextBoxOam();

    finished = FALSE;

    switch (PAUSE_SCREEN_DATA.subMenuStage)
    {
        case 0:
            PAUSE_SCREEN_DATA.timer = 0;
            NavConversationSetupOam();

            if (PAUSE_SCREEN_DATA.conversationOnRepeat)
            {
                PAUSE_SCREEN_DATA.navConvMode = CONV_MODE_REPEAT_CONV;
                PAUSE_SCREEN_DATA.subMenuStage = 17;
            }
            else
            {
                PAUSE_SCREEN_DATA.navConvMode = CONV_MODE_NORMAL;
                PAUSE_SCREEN_DATA.subMenuStage++;
            }
            break;
        
        case 1:
            PAUSE_SCREEN_DATA.dispcnt |= DCNT_BG0;
            PAUSE_SCREEN_DATA.scrollToTargetStage = 1;
            PAUSE_SCREEN_DATA.popUpStage = 1;
            PAUSE_SCREEN_DATA.textSpeed = NAV_TEXT_SPEED;
            PAUSE_SCREEN_DATA.textColor = 0;
            PAUSE_SCREEN_DATA.textDelayTimer = 0;

            value = (PAUSE_SCREEN_DATA.conversationNumber - 1) * 2;
            if (PAUSE_SCREEN_DATA.conversationOnRepeat)
                value++;

            value = *sNavConversationTextPointers[gLanguage][value];
            if (value == CHAR_SPEAKER_SAMUS)
            {
                PAUSE_SCREEN_DATA.navConvStatus |= CONV_STATUS_SPEAKER_SAMUS;
                PAUSE_SCREEN_DATA.textBox = NAV_TEXT_BOX_TOP;
                PAUSE_SCREEN_DATA.textCursorOamIndex = PAUSE_OAM_IDX_TOP_TEXT_BOX_CURSOR;
                PAUSE_SCREEN_DATA.navSpeaker = NAV_SPEAKER_SAMUS;
            }
            else if (value == CHAR_SPEAKER_FEDERATION)
            {
                PAUSE_SCREEN_DATA.navConvStatus |= CONV_STATUS_SPEAKER_FEDERATION;
                PAUSE_SCREEN_DATA.textBox = NAV_TEXT_BOX_TOP;
                PAUSE_SCREEN_DATA.textCursorOamIndex = PAUSE_OAM_IDX_TOP_TEXT_BOX_CURSOR;
                PAUSE_SCREEN_DATA.navSpeaker = NAV_SPEAKER_FEDERATION;
            }
            else // CHAR_SPEAKER_ADAM
            {
                PAUSE_SCREEN_DATA.navConvStatus |= CONV_STATUS_SPEAKER_ADAM;
                PAUSE_SCREEN_DATA.textBox = NAV_TEXT_BOX_BOTTOM;
                PAUSE_SCREEN_DATA.textCursorOamIndex = PAUSE_OAM_IDX_CURSOR;
                PAUSE_SCREEN_DATA.navSpeaker = NAV_SPEAKER_ADAM;
            }

            PAUSE_SCREEN_DATA.subMenuStage++;
            PAUSE_SCREEN_DATA.timer = 0;
            break;
        
        case 2:
            PAUSE_SCREEN_DATA.navPortrait = NAV_PORTRAIT_NONE;

            if (PAUSE_SCREEN_DATA.navConvMode == CONV_MODE_TEXT_END)
            {
                if ((gChangedInput & KEY_ADVANCE_TEXT) && !(PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_TARGET_SCROLL_PENDING) && !BSL_DIAGRAM_DATA.rotating)
                {
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_NONE;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].animationDurationCounter = 0;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].currentAnimationFrame = 0;

                    TextClearGraphics(0);
                    
                    PAUSE_SCREEN_DATA.subMenuStage = 3;
                    PAUSE_SCREEN_DATA.timer = 0;
                    break;
                }

                if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_TARGET_SCROLL_PENDING)
                {
                    if (!(PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_REVEALING_TARGET))
                        PAUSE_SCREEN_DATA.navConvStatus |= CONV_STATUS_REVEALING_TARGET;
                    break;
                }
            }
            else if (PAUSE_SCREEN_DATA.navConvMode == CONV_MODE_OBJECTIVE)
            {
                if (!(PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_REVEALING_TARGET))
                {
                    PAUSE_SCREEN_DATA.objectivePromptStage = 0;
                    PAUSE_SCREEN_DATA.objectivePromptSelection = OBJECTIVE_PROMPT_YES;
                    PAUSE_SCREEN_DATA.ignoreHeldInput = TRUE;
                    PAUSE_SCREEN_DATA.navPortrait = NAV_PORTRAIT_NONE;
                    PAUSE_SCREEN_DATA.subMenuStage = 8;
                    PAUSE_SCREEN_DATA.timer = 0;
                }
            }
            else if (PAUSE_SCREEN_DATA.navConvMode == CONV_MODE_FORCE_END)
            {
                finished = TRUE;
            }
            else
            {
                NavConversationProcessText();
            }

            if (PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId == PAUSE_OAM_ID_NAV_TEXT_ARROW)
            {
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].xPosition = 0x74;
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].yPosition =
                    sNavConversationTextBoxCursorYPositions[PAUSE_SCREEN_DATA.textBox][1];
            }
            else
            {
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].xPosition = 0;
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].yPosition = 0;

                length = PAUSE_SCREEN_TEXT_CURR_LENGTH;
                if (length >= TEXT_LINE_WIDTH)
                {
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].xPosition =
                        length - (TEXT_LINE_WIDTH - 8) + PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].xPosition;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].yPosition =
                        sNavConversationTextBoxCursorYPositions[PAUSE_SCREEN_DATA.textBox][0] + 0x10 +
                        PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].yPosition;
                }
                else
                {
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].xPosition =
                        length + 8 + PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].xPosition;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].yPosition =
                        PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].yPosition +
                        sNavConversationTextBoxCursorYPositions[PAUSE_SCREEN_DATA.textBox][0];
                }
            }
            break;
        
        case 3:
            PAUSE_SCREEN_DATA.navPortrait = NAV_PORTRAIT_NONE;

            if (PAUSE_SCREEN_DATA.conversationNumber != gPreviousNavConversation)
            {
                gPreviousNavConversation = PAUSE_SCREEN_DATA.conversationNumber;
                if (!PAUSE_SCREEN_DATA.conversationOnRepeat)
                    SoundEventUpdateForNavConversation();
            }

            PAUSE_SCREEN_DATA.subMenuStage++;
            PAUSE_SCREEN_DATA.timer = 0;
            break;
        
        case 4:
            if (PAUSE_SCREEN_DATA.timer > CONVERT_SECONDS(2/15.f))
            {
                PAUSE_SCREEN_DATA.subMenuStage++;
                PAUSE_SCREEN_DATA.timer = 0;
            }
            break;
        
        case 5:
            PAUSE_SCREEN_DATA.dispcnt ^= DCNT_BG0;
            
            if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_POP_UP_OPEN)
                PAUSE_SCREEN_DATA.navConvStatus ^= CONV_STATUS_POP_UP_OPEN;
            
            if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_BOTTOM_TEXT_BOX_OPEN)
                PAUSE_SCREEN_DATA.navConvStatus ^= CONV_STATUS_BOTTOM_TEXT_BOX_OPEN;
            
            if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_TOP_TEXT_BOX_OPEN)
                PAUSE_SCREEN_DATA.navConvStatus ^= CONV_STATUS_TOP_TEXT_BOX_OPEN;
            
            PAUSE_SCREEN_DATA.subMenuStage++;
            PAUSE_SCREEN_DATA.timer = 0;
            break;
        
        case 6:
            if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_SPEAKER_ADAM)
                return FALSE;
            if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_SPEAKER_SAMUS)
                return FALSE;
            if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_SPEAKER_FEDERATION)
                return FALSE;

            PAUSE_SCREEN_DATA.subMenuStage++;
            PAUSE_SCREEN_DATA.timer = 0;
            break;
        
        case 7:
            finished = TRUE;
            PAUSE_SCREEN_DATA.subMenuStage = 0;
            PAUSE_SCREEN_DATA.timer = 0;
            break;
        
        case 8:
            if (PAUSE_SCREEN_DATA.objectivePromptStage == 0)
            {
                if (gChangedInput & KEY_ADVANCE_TEXT)
                {
                    SoundPlay(SOUND_203);
                    
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_NONE;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].animationDurationCounter = 0;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].currentAnimationFrame = 0;
                    
                    TextClearGraphics(1);
                    
                    PAUSE_SCREEN_DATA.objectivePromptStage = 1;
                    PAUSE_SCREEN_DATA.navConvMode = CONV_MODE_OBJECTIVE_PROMPT;
                    PAUSE_SCREEN_DATA.objectiveCharTimer = 0;
                    PAUSE_SCREEN_DATA.objectiveCharIndex = 0;
                    PAUSE_SCREEN_DATA.navConvTextIndent = 0;
                }
            }
            else if (PAUSE_SCREEN_DATA.objectivePromptStage == 2)
            {
                PAUSE_SCREEN_DATA.subMenuStage = 9;
                PAUSE_SCREEN_DATA.timer = 0;
            }
            else if (NavConversationProcessObjectivePromptText(0))
            {
                PAUSE_SCREEN_DATA.objectivePromptStage = 2;
                PAUSE_SCREEN_DATA.ignoreHeldInput = TRUE;
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_YES_NO_CURSOR;
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].animationDurationCounter = 0;
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].currentAnimationFrame = 0;
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].yPosition = 0x8C;
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].xPosition = 0x34;
            }
            break;
        
        case 9:
            value = 0;
            PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].yPosition = 0x8C;

            if (gChangedInput & KEY_LEFT)
            {
                if (PAUSE_SCREEN_DATA.objectivePromptSelection != OBJECTIVE_PROMPT_YES)
                    value = 1;

                PAUSE_SCREEN_DATA.objectivePromptSelection = OBJECTIVE_PROMPT_YES;
            }
            else if (gChangedInput & KEY_RIGHT)
            {
                if (PAUSE_SCREEN_DATA.objectivePromptSelection != OBJECTIVE_PROMPT_NO)
                    value = 1;

                PAUSE_SCREEN_DATA.objectivePromptSelection = OBJECTIVE_PROMPT_NO;
            }
            else if (gChangedInput & KEY_A)
            {
                value = 2;
                PAUSE_SCREEN_DATA.subMenuStage = 10;
                PAUSE_SCREEN_DATA.timer = 0;
            }

            if (PAUSE_SCREEN_DATA.objectivePromptSelection != OBJECTIVE_PROMPT_NO)
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].xPosition = 0x34;
            else
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].xPosition = 0x84;

            if (value == 1)
            {
                // Cursor moved
                SoundPlay(SOUND_1FA);
            }
            else if (value == 2)
            {
                // A pressed
                if (PAUSE_SCREEN_DATA.objectivePromptSelection != OBJECTIVE_PROMPT_NO)
                    SoundPlay(SOUND_204);
                else
                    SoundPlay(SOUND_205);
            }
            break;
        
        case 10:
            if (!(PAUSE_SCREEN_DATA.navConvStatus & (CONV_STATUS_POP_UP_OPEN | CONV_STATUS_POP_UP_ACTIVE)))
            {
                PAUSE_SCREEN_DATA.subMenuStage = 16;

                if (PAUSE_SCREEN_DATA.objectivePromptSelection == OBJECTIVE_PROMPT_NO)
                {
                    PAUSE_SCREEN_DATA.mapX = gMinimapX;
                    PAUSE_SCREEN_DATA.mapY = gMinimapY;
                    
                    if (PAUSE_SCREEN_DATA.currentArea != gCurrentArea)
                    {
                        PAUSE_SCREEN_DATA.subMenuStage = 11;
                        PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BLINKING_SQUARE].oamId = PAUSE_OAM_ID_NONE;
                        PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BLINKING_SQUARE].animationDurationCounter = 0;
                        PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BLINKING_SQUARE].currentAnimationFrame = 0;
                    }
                    else if (PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].oamId != PAUSE_OAM_ID_NONE)
                    {
                        PAUSE_SCREEN_DATA.subMenuStage = 15;
                    }
                    
                    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].oamId = PAUSE_OAM_ID_NONE;
                    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].animationDurationCounter = 0;
                    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].currentAnimationFrame = 0;
                    PAUSE_SCREEN_DATA.textCharIndex = 0;
                    NAV_CONV_POP_UP_DATA.popUpSlot = 0;
                }
                
                TextClearGraphics(1);
                
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_NONE;
                PAUSE_SCREEN_DATA.ignoreHeldInput = TRUE;
                PAUSE_SCREEN_DATA.textWork[1][PAUSE_SCREEN_DATA.textBox] = 0;
                PAUSE_SCREEN_DATA.textWork[0][PAUSE_SCREEN_DATA.textBox] = 0;
                PAUSE_SCREEN_DATA.navConvMode = CONV_MODE_NORMAL;
                PAUSE_SCREEN_DATA.timer = 0;
            }
            else if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_POP_UP_OPEN)
            {
                PAUSE_SCREEN_DATA.navConvStatus ^= CONV_STATUS_POP_UP_OPEN;
            }
            break;
        
        case 11:
            PAUSE_SCREEN_DATA.transitionFlags |= 1;
            PAUSE_SCREEN_DATA.timer = 0;
            PAUSE_SCREEN_DATA.subMenuStage = 12;
            break;
        
        case 12:
            if (PAUSE_SCREEN_DATA.transitionFlags & 4)
            {
                PAUSE_SCREEN_DATA.currentArea = gCurrentArea;
                unk_75988(TRUE);
                PAUSE_SCREEN_DATA.timer = 0;
                PAUSE_SCREEN_DATA.subMenuStage = 13;
            }
            break;
        
        case 13:
            if (PAUSE_SCREEN_DATA.timer > CONVERT_SECONDS(1/15.f))
            {
                MinimapGetData(PAUSE_SCREEN_DATA.currentArea, EWRAM_BASE + 0x34000);
                MinimapSetVisitedTilesAndCollectedItems(PAUSE_SCREEN_DATA.currentArea);
                DMA3_COPY_16(EWRAM_BASE + 0x34000, VRAM_BASE + 0xE000, 0x400);

                PAUSE_SCREEN_DATA.subMenuStage = 14;
                PAUSE_SCREEN_DATA.timer = 0;
                PAUSE_SCREEN_DATA.transitionFlags |= 8;
            }
            break;
        
        case 14:
            if (PAUSE_SCREEN_DATA.transitionFlags == 0)
            {
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BLINKING_SQUARE].oamId = PAUSE_OAM_ID_BLINKING_SQUARE;
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BLINKING_SQUARE].animationDurationCounter = 0;
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BLINKING_SQUARE].currentAnimationFrame = 0;
                PAUSE_SCREEN_DATA.timer = 0;
                PAUSE_SCREEN_DATA.subMenuStage = 16;
            }
            break;
        
        case 15:
            if (NavConversationScrollMapToTarget(PAUSE_SCREEN_DATA.mapX, PAUSE_SCREEN_DATA.mapY))
            {
                PAUSE_SCREEN_DATA.timer = 0;
                PAUSE_SCREEN_DATA.subMenuStage = 16;
            }
            break;
        
        case 16:
            if (PAUSE_SCREEN_DATA.timer > CONVERT_SECONDS(4/15.f))
            {
                NavConversationUpdateTarget(FALSE);
                
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].xPosition = 8;
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].yPosition = sNavConversationTextBoxCursorYPositions[PAUSE_SCREEN_DATA.textBox][0];
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_NAV_TEXT_CURSOR;
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].animationDurationCounter = 0;
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].currentAnimationFrame = 0;
                
                PAUSE_SCREEN_DATA.subMenuStage = 1;
                PAUSE_SCREEN_DATA.timer = 0;
            }
            break;
        
        case 17:
            PAUSE_SCREEN_DATA.dispcnt |= DCNT_BG0;
            PAUSE_SCREEN_DATA.textSpeed = NAV_TEXT_SPEED;
            PAUSE_SCREEN_DATA.textColor = 0;
            PAUSE_SCREEN_DATA.textDelayTimer = 0;
            PAUSE_SCREEN_DATA.navConvStatus |= CONV_STATUS_SPEAKER_ADAM;
            PAUSE_SCREEN_DATA.textBox = NAV_TEXT_BOX_BOTTOM;
            PAUSE_SCREEN_DATA.textCursorOamIndex = PAUSE_OAM_IDX_CURSOR;
            PAUSE_SCREEN_DATA.navSpeaker = NAV_SPEAKER_ADAM;
            PAUSE_SCREEN_DATA.objectivePromptStage = 1;

            PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_NONE;
            PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].animationDurationCounter = 0;
            PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].currentAnimationFrame = 0;
            
            PAUSE_SCREEN_DATA.objectiveCharTimer = 0;
            PAUSE_SCREEN_DATA.objectiveCharIndex = 0;
            PAUSE_SCREEN_DATA.navConvTextIndent = 0;
            PAUSE_SCREEN_DATA.navConvMode = CONV_MODE_REPEAT_PROMPT;
            PAUSE_SCREEN_DATA.subMenuStage++;
            PAUSE_SCREEN_DATA.timer = 0;
            break;
        
        case 18:
            if (PAUSE_SCREEN_DATA.objectivePromptStage != 0)
            {
                if (PAUSE_SCREEN_DATA.objectivePromptStage == 2)
                {
                    PAUSE_SCREEN_DATA.subMenuStage = 19;
                    PAUSE_SCREEN_DATA.timer = 0;
                }
                else if (NavConversationProcessObjectivePromptText(1))
                {
                    PAUSE_SCREEN_DATA.objectivePromptStage = 2;
                    PAUSE_SCREEN_DATA.ignoreHeldInput = TRUE;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_YES_NO_CURSOR;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].animationDurationCounter = 0;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].currentAnimationFrame = 0;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].yPosition = 0x8C;
                    PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].xPosition = 0x84;
                    PAUSE_SCREEN_DATA.objectivePromptSelection = OBJECTIVE_PROMPT_NO;
                }
            }
            break;
        
        case 19:
            value = 0;
            PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].yPosition = 0x8C;

            if (gChangedInput & KEY_LEFT)
            {
                if (PAUSE_SCREEN_DATA.objectivePromptSelection != OBJECTIVE_PROMPT_YES)
                    value = 1;

                PAUSE_SCREEN_DATA.objectivePromptSelection = OBJECTIVE_PROMPT_YES;
            }
            else if (gChangedInput & KEY_RIGHT)
            {
                if (PAUSE_SCREEN_DATA.objectivePromptSelection != OBJECTIVE_PROMPT_NO)
                    value = 1;

                PAUSE_SCREEN_DATA.objectivePromptSelection = OBJECTIVE_PROMPT_NO;
            }
            else if (gChangedInput & KEY_A)
            {
                value = 2;
                PAUSE_SCREEN_DATA.subMenuStage = 20;
                PAUSE_SCREEN_DATA.timer = 0;
            }

            if (PAUSE_SCREEN_DATA.objectivePromptSelection != OBJECTIVE_PROMPT_NO)
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].xPosition = 0x34;
            else
                PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].xPosition = 0x84;
            
            if (value == 1)
            {
                // Cursor moved
                SoundPlay(SOUND_1FA);
            }
            else if (value == 2)
            {
                // A pressed
                if (PAUSE_SCREEN_DATA.objectivePromptSelection != OBJECTIVE_PROMPT_NO)
                    SoundPlay(SOUND_204);
                else
                    SoundPlay(SOUND_205);
            }
            break;
        
        case 20:
            PAUSE_SCREEN_DATA.subMenuStage = 21;

            if (PAUSE_SCREEN_DATA.objectivePromptSelection == OBJECTIVE_PROMPT_YES)
            {
                gPreviousNavConversation = UCHAR_MAX;
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].oamId = PAUSE_OAM_ID_NONE;
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].animationDurationCounter = 0;
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].currentAnimationFrame = 0;
                PAUSE_SCREEN_DATA.textCharIndex = 0;
                NAV_CONV_POP_UP_DATA.popUpSlot = 0;
            }

            TextClearGraphics(1);

            PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_NONE;
            PAUSE_SCREEN_DATA.ignoreHeldInput = TRUE;
            PAUSE_SCREEN_DATA.textWork[1][PAUSE_SCREEN_DATA.textBox] = 0;
            PAUSE_SCREEN_DATA.textWork[0][PAUSE_SCREEN_DATA.textBox] = 0;
            PAUSE_SCREEN_DATA.navConvMode = CONV_MODE_NORMAL;
            PAUSE_SCREEN_DATA.timer = 0;
            break;
        
        case 21:
            PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].xPosition = 8;
            PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].yPosition = sNavConversationTextBoxCursorYPositions[PAUSE_SCREEN_DATA.textBox][0];
            PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].oamId = PAUSE_OAM_ID_NAV_TEXT_CURSOR;
            PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].animationDurationCounter = 0;
            PAUSE_SCREEN_DATA.oam[PAUSE_SCREEN_DATA.textCursorOamIndex].currentAnimationFrame = 0;
            PAUSE_SCREEN_DATA.subMenuStage = 1;
            PAUSE_SCREEN_DATA.timer = 0;
            break;
    }

    return finished;
}

/**
 * @brief 7ae54 | 138 | Sets up OAM for navigation conversations
 * 
*/
void NavConversationSetupOam(void)
{
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_ADAM_TEXT_BOX_OUTLINE].xPosition = 0x7C;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_ADAM_TEXT_BOX_OUTLINE].yPosition = 0xCC;

    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_ADAM_TEXT_BOX_LIGHT].oamId = PAUSE_OAM_ID_ADAM_TEXT_BOX_LIGHT_OFF;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_ADAM_TEXT_BOX_LIGHT].animationDurationCounter = 0;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_ADAM_TEXT_BOX_LIGHT].currentAnimationFrame = 0;

    NavConversationSetBottomTextBoxOam(1);

    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_ADAM_TEXT_BOX_BACKGROUND].objMode = 1;
    
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_CURSOR].priority = 0;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_CURSOR].objMode = 0;
    
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_ADAM_TEXT_BOX_LIGHT].priority = 0;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_ADAM_TEXT_BOX_LIGHT].objMode = 0;
    
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_ADAM_TEXT_BOX_OUTLINE].priority = 0;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_ADAM_TEXT_BOX_OUTLINE].objMode = 0;

    NAV_CONV_POP_UP_DATA = sNavConversationPopUp_Empty;

    PAUSE_SCREEN_DATA.ignoreHeldInput = FALSE;
    PAUSE_SCREEN_DATA.navConvStatus = 0;

    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_TOP_TEXT_BOX_BACKGROUND].objMode = 1;

    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_TOP_TEXT_BOX_CURSOR].priority = 0;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_TOP_TEXT_BOX_CURSOR].objMode = 0;

    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_TOP_TEXT_BOX_OUTLINE].priority = 0;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_TOP_TEXT_BOX_OUTLINE].objMode = 0;

    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_PORTRAIT].priority = 0;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_PORTRAIT].objMode = 0;

    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_FED_PORTRAIT_FLICKERING].priority = 0;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_FED_PORTRAIT_FLICKERING].objMode = 0;

    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_PORTRAIT].xPosition = 0xD4;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_PORTRAIT].yPosition = 0x44;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_FED_PORTRAIT_FLICKERING].xPosition = 0xD4;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_FED_PORTRAIT_FLICKERING].yPosition = 0x44;

    if (PAUSE_SCREEN_DATA.screenType != PAUSE_SCREEN_TYPE_NORMAL)
    {
        PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_ADAM_TEXT_BOX_BACKGROUND].priority = 1;
        PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_TOP_TEXT_BOX_BACKGROUND].priority = 1;
    }
    else
    {
        PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_TOP_TEXT_BOX_BACKGROUND].priority = 2;
        PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_ADAM_TEXT_BOX_BACKGROUND].priority = 2;
    }
}

/**
 * @brief 7af8c | 70 | Finds and updates the target during a navigation conversation
 * 
 * @param updateOam Flag to update the target OAM
*/
void NavConversationUpdateTarget(boolu8 updateOam)
{
    u8 id;

    if (!NavigationConverstionFindTarget() || !updateOam)
        return;

    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].animationDurationCounter = 0;
    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].currentAnimationFrame = 0;

    if (PAUSE_SCREEN_DATA.navTargetState == 1)
    {
        id = sNavTargetOamIds[PAUSE_SCREEN_DATA.navTargetTextDirection];
    }
    else
    {
        if (PAUSE_SCREEN_DATA.currentArea == AREA_MAIN_DECK)
            id = PAUSE_OAM_ID_MAP_ELEVATOR_DOWN_ARROWS;
        else
            id = PAUSE_OAM_ID_MAP_ELEVATOR_UP_ARROWS;
    }

    PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].oamId = id;
}

/**
 * @brief 7affc | 15c | Finds the target during a navigation conversation
 * 
 * @return s32 bool, either target found or conversation is a repeat
*/
bools32 NavigationConverstionFindTarget(void)
{
    bools32 result;
    u32 i;
    u8 targetArea;
    u8 targetX;
    u8 targetY;

    PAUSE_SCREEN_DATA.navTargetState = 0;
    PAUSE_SCREEN_DATA.navTargetX = UCHAR_MAX;
    PAUSE_SCREEN_DATA.navTargetY = UCHAR_MAX;
    PAUSE_SCREEN_DATA.navTargetArea = 0;
    PAUSE_SCREEN_DATA.navTargetTextDirection = TARGET_DIR_ABOVE;

    if (gPauseScreenFlag == 4)
        return FALSE;

    gNavTargetLocation = NAV_TARGET_LOC_NONE;
    result = FALSE;

    for (i = 0; i < ARRAY_SIZE(sNavTargetLocationInfo); i++)
    {
        if (PAUSE_SCREEN_DATA.conversationNumber == sNavTargetLocationInfo[i].conversationNumber)
        {
            result = TRUE;
            PAUSE_SCREEN_DATA.navTargetTextDirection = sNavTargetLocationInfo[i].targetTextDirection;
            break;
        }
    }

    if (!result)
        return FALSE;

    gNavTargetLocation = sNavTargetLocationInfo[i].navTargetLocation;
    targetArea = sNavTargetLocationAreas[gNavTargetLocation];
    PAUSE_SCREEN_DATA.navTargetArea = targetArea;

    if (PAUSE_SCREEN_DATA.currentArea == PAUSE_SCREEN_DATA.navTargetArea)
    {
        // Already viewing the target area
        targetX = sNavTargetLocationInfo[i].mapX;
        targetY = sNavTargetLocationInfo[i].mapY;
        PAUSE_SCREEN_DATA.navTargetState = 1;
    }
    else
    {
        // Not viewing the target area
        if (PAUSE_SCREEN_DATA.currentArea == AREA_MAIN_DECK)
        {
            targetX = sMainDeckElevatorMapCoordinates[PAUSE_SCREEN_DATA.navTargetArea][0];
            targetY = sMainDeckElevatorMapCoordinates[PAUSE_SCREEN_DATA.navTargetArea][1];
            PAUSE_SCREEN_DATA.navTargetState = 2;
        }
        else
        {
            targetX = sSectorElevatorMapCoordinates[PAUSE_SCREEN_DATA.currentArea][0];
            targetY = sSectorElevatorMapCoordinates[PAUSE_SCREEN_DATA.currentArea][1];
            
            if (PAUSE_SCREEN_DATA.navTargetArea == AREA_MAIN_DECK)
                PAUSE_SCREEN_DATA.navTargetState = 2;
            else
                PAUSE_SCREEN_DATA.navTargetState = 3;
        }
    }

    PAUSE_SCREEN_DATA.navTargetX = targetX - 1;
    PAUSE_SCREEN_DATA.navTargetY = targetY - 1;

    result = FALSE;
    if (gPreviousNavConversation == PAUSE_SCREEN_DATA.conversationNumber)
        result = TRUE;

    return result;
}

/**
 * @brief 7b158 | 36c | Handles scrolling to the target during a navigation conversation
 * 
*/
void NavigationConversionScrollToTarget(void)
{
    s32 value;

    APPLY_DELTA_TIME_INC(PAUSE_SCREEN_DATA.scrollToTargetTimer);

    switch (PAUSE_SCREEN_DATA.scrollToTargetStage)
    {
        case 0:
            break;

        case 1:
            value = FALSE;

            if (PAUSE_SCREEN_DATA.navTargetX == UCHAR_MAX || PAUSE_SCREEN_DATA.navTargetY == UCHAR_MAX)
                value = TRUE;
            else if (PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].oamId == sNavTargetOamIds[TARGET_DIR_ABOVE] ||
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].oamId == sNavTargetOamIds[TARGET_DIR_BELOW] ||
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].oamId == sNavTargetOamIds[TARGET_DIR_LEFT] ||
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].oamId == sNavTargetOamIds[TARGET_DIR_RIGHT])
                value = TRUE;
            else if (PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].oamId == PAUSE_OAM_ID_MAP_ELEVATOR_UP_ARROWS)
                value = TRUE;
            else if (PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].oamId == PAUSE_OAM_ID_MAP_ELEVATOR_DOWN_ARROWS)
                value = TRUE;

            if (value)
            {
                PAUSE_SCREEN_DATA.scrollToTargetStage = 12;
            }
            else
            {
                PAUSE_SCREEN_DATA.scrollToTargetStage = 2;
                PAUSE_SCREEN_DATA.navConvStatus |= CONV_STATUS_UNK_100;
                PAUSE_SCREEN_DATA.navConvStatus |= CONV_STATUS_TARGET_SCROLL_PENDING;
            }
            break;
        
        case 2:
            if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_REVEALING_TARGET)
            {
                PAUSE_SCREEN_DATA.scrollToTargetTimer = 0;
                PAUSE_SCREEN_DATA.scrollToTargetStage++;
            }
            break;
        
        case 3:
            PAUSE_SCREEN_DATA.scrollToTargetTimer = 0;
            PAUSE_SCREEN_DATA.scrollToTargetStage = 4;
            break;
        
        case 5:
            if (NavConversationScrollMapToTarget(PAUSE_SCREEN_DATA.navTargetX, PAUSE_SCREEN_DATA.navTargetY))
            {
                if (PAUSE_SCREEN_DATA.navTargetState == 1)
                {
                    value = sNavTargetOamIds[PAUSE_SCREEN_DATA.navTargetTextDirection];
                }
                else
                {
                    if (PAUSE_SCREEN_DATA.currentArea == AREA_MAIN_DECK)
                        value = PAUSE_OAM_ID_MAP_ELEVATOR_DOWN_ARROWS;
                    else
                        value = PAUSE_OAM_ID_MAP_ELEVATOR_UP_ARROWS;
                }
                
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].oamId = value;
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].animationDurationCounter = 0;
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].currentAnimationFrame = 0;
                PAUSE_SCREEN_DATA.scrollToTargetTimer = 0;
                
                if (PAUSE_SCREEN_DATA.navTargetState == 1)
                    PAUSE_SCREEN_DATA.scrollToTargetStage = 12;
                else
                    PAUSE_SCREEN_DATA.scrollToTargetStage = 6;
    
                SoundStop(SOUND_119);
                PAUSE_SCREEN_DATA.mapViewX = PAUSE_SCREEN_DATA.navTargetX;
                PAUSE_SCREEN_DATA.mapViewY = PAUSE_SCREEN_DATA.navTargetY;
            }
            break;
        
        case 6:
            if (PAUSE_SCREEN_DATA.scrollToTargetTimer > CONVERT_SECONDS(1))
            {
                PAUSE_SCREEN_DATA.scrollToTargetTimer = 0;
                PAUSE_SCREEN_DATA.scrollToTargetStage++;
            }
            break;
        
        case 7:
            PAUSE_SCREEN_DATA.transitionFlags = 1;
            PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_MAP_TARGET].oamId = PAUSE_OAM_ID_NONE;
            PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BLINKING_SQUARE].oamId = PAUSE_OAM_ID_NONE;
            PAUSE_SCREEN_DATA.scrollToTargetTimer = 0;
            PAUSE_SCREEN_DATA.scrollToTargetStage++;
            break;
        
        case 8:
            if (PAUSE_SCREEN_DATA.transitionFlags & 4)
            {
                if (PAUSE_SCREEN_DATA.navTargetState == 3)
                    PAUSE_SCREEN_DATA.navTargetArea = AREA_MAIN_DECK;
                
                if (PAUSE_SCREEN_DATA.navTargetArea == AREA_MAIN_DECK)
                {
                    PAUSE_SCREEN_DATA.mapX = sMainDeckElevatorMapCoordinates[PAUSE_SCREEN_DATA.currentArea][0] - 1;
                    PAUSE_SCREEN_DATA.mapY = sMainDeckElevatorMapCoordinates[PAUSE_SCREEN_DATA.currentArea][1] - 1;
                }
                else
                {
                    PAUSE_SCREEN_DATA.mapX = sSectorElevatorMapCoordinates[PAUSE_SCREEN_DATA.navTargetArea][0] - 1;
                    PAUSE_SCREEN_DATA.mapY = sSectorElevatorMapCoordinates[PAUSE_SCREEN_DATA.navTargetArea][1] - 1;
                }
    
                PAUSE_SCREEN_DATA.currentArea = PAUSE_SCREEN_DATA.navTargetArea;
    
                MinimapGetData(PAUSE_SCREEN_DATA.currentArea, EWRAM_BASE + 0x34000);
                MinimapSetVisitedTilesAndCollectedItems(PAUSE_SCREEN_DATA.currentArea);
                
                DMA3_COPY_16(EWRAM_BASE + 0x34000, VRAM_BASE + 0xE000, 0x400);
                
                unk_75988(TRUE);
                NavConversationUpdateTarget(FALSE);
    
                PAUSE_SCREEN_DATA.scrollToTargetTimer = 0;
                PAUSE_SCREEN_DATA.scrollToTargetStage++;
            }
            break;
        
        case 9:
            if (PAUSE_SCREEN_DATA.scrollToTargetTimer > CONVERT_SECONDS(2/15.f))
            {
                PAUSE_SCREEN_DATA.scrollToTargetTimer = 0;
                PAUSE_SCREEN_DATA.scrollToTargetStage++;
                PAUSE_SCREEN_DATA.transitionFlags |= 8;
            }
            break;
        
        case 10:
            if (PAUSE_SCREEN_DATA.transitionFlags == 0)
            {
                if (PAUSE_SCREEN_DATA.navTargetArea == AREA_MAIN_DECK)
                    value = PAUSE_OAM_ID_MAP_ELEVATOR_UP_ARROWS;
                else if (PAUSE_SCREEN_DATA.currentArea == AREA_MAIN_DECK)
                    value = PAUSE_OAM_ID_MAP_ELEVATOR_UP_ARROWS;
                else
                    value = PAUSE_OAM_ID_MAP_ELEVATOR_DOWN_ARROWS;

                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BLINKING_SQUARE].oamId = value;
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BLINKING_SQUARE].animationDurationCounter = 0;
                PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_BLINKING_SQUARE].currentAnimationFrame = 0;
                PAUSE_SCREEN_DATA.scrollToTargetTimer = 0;
                PAUSE_SCREEN_DATA.scrollToTargetStage++;
            }
            break;
        
        case 4:
        case 11:
            if (PAUSE_SCREEN_DATA.scrollToTargetTimer > CONVERT_SECONDS(.5f))
            {
                PAUSE_SCREEN_DATA.scrollToTargetTimer = 0;
                PAUSE_SCREEN_DATA.scrollToTargetStage = 5;
                SoundPlay(SOUND_119);
            }
            break;
        
        case 12:
            if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_TARGET_SCROLL_PENDING)
                PAUSE_SCREEN_DATA.navConvStatus ^= CONV_STATUS_TARGET_SCROLL_PENDING;

            if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_REVEALING_TARGET)
                PAUSE_SCREEN_DATA.navConvStatus ^= CONV_STATUS_REVEALING_TARGET;

            PAUSE_SCREEN_DATA.scrollToTargetTimer = 0;
            PAUSE_SCREEN_DATA.scrollToTargetStage++;
            break;

        case 13:
            break;
    }
}

/**
 * @brief 7b4c4 | a8 | Handles scrolling the map to a target during a navigation conversation
 * 
 * @param xPosition Minimap tile X position
 * @param yPosition Minimap tile Y position
*/
bools32 NavConversationScrollMapToTarget(u8 xPosition, u8 yPosition)
{
    bools32 result;
    s32 tileX;
    s32 tileY;
    s32 xDiff;
    s32 yDiff;
    s32 ySpeed;
    s32 xSpeed;
    s32 diff;

    result = TRUE;

    tileX = 0x200 - ((SCREEN_SIZE_X_BLOCKS - xPosition) * TILE_DIM);
    tileY = 0x200 - ((SCREEN_SIZE_Y_BLOCKS - yPosition) * TILE_DIM);
    xDiff = gBackgroundPositions.bg[3].x - tileX;
    yDiff = gBackgroundPositions.bg[3].y - tileY;

    if (xDiff < 0)
        xDiff = -xDiff;
    
    if (yDiff < 0)
        yDiff = -yDiff;
    
    xSpeed = DIV_SHIFT(xDiff, 16) + 1;
    ySpeed = DIV_SHIFT(yDiff, 16) + 1;

    diff = gBackgroundPositions.bg[3].x - tileX;
    if (diff != 0)
    {
        result = FALSE;

        if (diff > 0)
        {
            gBackgroundPositions.bg[3].x -= xSpeed;
            if (gBackgroundPositions.bg[3].x < tileX)
                gBackgroundPositions.bg[3].x = tileX;
        }
        else if (diff < 0)
        {
            gBackgroundPositions.bg[3].x += xSpeed;
            if (gBackgroundPositions.bg[3].x > tileX)
            {
                gBackgroundPositions.bg[3].x = tileX;
            }
        }
    }

    diff = gBackgroundPositions.bg[3].y - tileY;
    if (diff != 0)
    {
        result = FALSE;
        if (diff > 0)
        {
            gBackgroundPositions.bg[3].y -= ySpeed;
            if (gBackgroundPositions.bg[3].y < tileY)
                gBackgroundPositions.bg[3].y = tileY;
        }
        else if (diff < 0)
        {
            gBackgroundPositions.bg[3].y += ySpeed;
            if (gBackgroundPositions.bg[3].y > tileY)
                gBackgroundPositions.bg[3].y = tileY;
        }
    }

    return result;
}

/**
 * @brief 7b56c | 108 | Handles displaying a pop-up during a navigation conversation
 * 
*/
void NavConversationPopUpHandler(void)
{
    APPLY_DELTA_TIME_INC(PAUSE_SCREEN_DATA.popUpTimer);

    switch (PAUSE_SCREEN_DATA.popUpStage)
    {
        case 0:
            break;

        case 1:
            PAUSE_SCREEN_DATA.popUpTimer = 0;
            PAUSE_SCREEN_DATA.popUpStage++;
            break;
    
        case 2:
            if (PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_POP_UP_OPEN)
            {
                PAUSE_SCREEN_DATA.popUpTimer = 0;
                PAUSE_SCREEN_DATA.popUpStage++;
            }
            break;
        
        case 3:
            PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_POP_UP_WINDOW].oamId = PAUSE_OAM_ID_POP_UP_WINDOW;
            PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_POP_UP_WINDOW].animationDurationCounter = 0;
            PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_POP_UP_WINDOW].currentAnimationFrame = 0;
            
            SoundPlay(SOUND_11C);
            
            PAUSE_SCREEN_DATA.popUpTimer = 0;
            PAUSE_SCREEN_DATA.popUpStage++;
            break;
        
        case 4:
            if (PAUSE_SCREEN_DATA.popUpTimer > CONVERT_SECONDS(0.5f))
            {
                NAV_CONV_POP_UP_DATA.stage = 1;
                PAUSE_SCREEN_DATA.popUpTimer = 0;
                PAUSE_SCREEN_DATA.popUpStage++;
                PAUSE_SCREEN_DATA.navConvStatus |= CONV_STATUS_POP_UP_ACTIVE;
            }
            break;
        
        case 5:
            if (!(PAUSE_SCREEN_DATA.navConvStatus & CONV_STATUS_POP_UP_OPEN))
            {
                PAUSE_SCREEN_DATA.popUpTimer = 0;
                PAUSE_SCREEN_DATA.popUpStage++;
            }
            break;
        
        case 6:
            NAV_CONV_POP_UP_DATA.stage = 3;

            PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_POP_UP_WINDOW].oamId = PAUSE_OAM_ID_POP_UP_WINDOW_CLOSING;
            PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_POP_UP_WINDOW].animationDurationCounter = 0;
            PAUSE_SCREEN_DATA.oam[PAUSE_OAM_IDX_POP_UP_WINDOW].currentAnimationFrame = 0;
            
            SoundPlay(SOUND_11D);
            
            PAUSE_SCREEN_DATA.popUpTimer = 0;
            PAUSE_SCREEN_DATA.popUpStage++;
            break;
        
        case 7:
            if (PAUSE_SCREEN_DATA.popUpTimer > CONVERT_SECONDS(0.5f))
            {
                PAUSE_SCREEN_DATA.navConvStatus &= ~CONV_STATUS_POP_UP_ACTIVE;
                PAUSE_SCREEN_DATA.popUpTimer = 0;
                PAUSE_SCREEN_DATA.popUpStage++;
            }
            break;

        case 9:
            break;
    }
}

/**
 * @brief 7b674 | 260 | Handles transitioning the map during a navigation conversation
 * 
*/
void NavConversationTransitionHandler(void)
{
    s32 size;

    if (!(PAUSE_SCREEN_DATA.transitionFlags & 3))
        return;

    APPLY_DELTA_TIME_INC(PAUSE_SCREEN_DATA.transitionTimer);

    switch (PAUSE_SCREEN_DATA.transitionStage)
    {
        case 0:
            if (PAUSE_SCREEN_DATA.transitionFlags & 1)
                PAUSE_SCREEN_DATA.transitionStage = 1;
            else if (PAUSE_SCREEN_DATA.transitionFlags & 2)
                PAUSE_SCREEN_DATA.transitionStage = 4;

            gPreviousArea = UCHAR_MAX;
            PAUSE_SCREEN_DATA.transitionTimer = 0;
            break;
        
        case 1:
            if (!(PAUSE_SCREEN_DATA.transitionTimer & 7))
                break;

            gWrittenToMosaic_L += 0x11;
            if (gWrittenToMosaic_L != sNavConversationMosaicTarget)
                break;

            PAUSE_SCREEN_DATA.transitionTimer = 0;
            PAUSE_SCREEN_DATA.transitionStage++;
            PAUSE_SCREEN_DATA.transitionFlags |= 4;
            break;

        case 2:
            if (PAUSE_SCREEN_DATA.transitionFlags & 8)
            {
                PAUSE_SCREEN_DATA.transitionStage++;
                PAUSE_SCREEN_DATA.transitionTimer = 0;
            }
            break;

        case 3:
            if (!(PAUSE_SCREEN_DATA.transitionTimer & 7))
                break;

            gWrittenToMosaic_L -= 0x11;
            if (gWrittenToMosaic_L > 0)
                break;

            PAUSE_SCREEN_DATA.transitionStage = 8;
            PAUSE_SCREEN_DATA.transitionTimer = 0;
            break;
        
        case 4:
            PAUSE_SCREEN_DATA.window1Size = 0;
            PAUSE_SCREEN_DATA.transitionStage = 5;
            PAUSE_SCREEN_DATA.transitionTimer = 0;
            break;
        
        case 5:
            size = (0x50 - PAUSE_SCREEN_DATA.window1Size) >> 4;
            if (size < 4)
                size = 4;

            PAUSE_SCREEN_DATA.window1Size += size;
            if (PAUSE_SCREEN_DATA.window1Size > 0x50)
            {
                PAUSE_SCREEN_DATA.window1Size = 0x50;
                PAUSE_SCREEN_DATA.transitionTimer = 0;
                PAUSE_SCREEN_DATA.transitionStage++;
                PAUSE_SCREEN_DATA.transitionFlags |= 4;
            }

            WRITE_16(REG_WIN1V, C_16_2_8(PAUSE_SCREEN_DATA.window1Size, 0xA0 - PAUSE_SCREEN_DATA.window1Size));
            break;
        
        case 6:
            if (PAUSE_SCREEN_DATA.transitionFlags & 8)
            {
                PAUSE_SCREEN_DATA.transitionStage++;
                PAUSE_SCREEN_DATA.transitionTimer = 0;
            }
            break;
        
        case 7:
            size = (0x50 - PAUSE_SCREEN_DATA.window1Size) >> 4;
            if (size < 4)
                size = 4;

            if (PAUSE_SCREEN_DATA.window1Size - size < 0)
            {
                PAUSE_SCREEN_DATA.window1Size = 0;
                PAUSE_SCREEN_DATA.transitionStage = 8;
                PAUSE_SCREEN_DATA.transitionTimer = 0;
            }
            else
            {
                PAUSE_SCREEN_DATA.window1Size = PAUSE_SCREEN_DATA.window1Size - size;
            }

            WRITE_16(REG_WIN1V, C_16_2_8(PAUSE_SCREEN_DATA.window1Size, 0xA0 - PAUSE_SCREEN_DATA.window1Size));
            break;
        
        case 8:
            PAUSE_SCREEN_DATA.transitionTimer = 0;
            PAUSE_SCREEN_DATA.transitionStage = 0;
            PAUSE_SCREEN_DATA.transitionFlags = 0;
            break;
    }
}
