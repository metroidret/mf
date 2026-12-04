#ifndef TEXT_CONSTANTS_H
#define TEXT_CONSTANTS_H

#include "types.h"
#include "macros.h"

#include "constants/navigation.h"

/**
 * @brief The width of a single line of text in pixels
 */
#define TEXT_LINE_WIDTH 224

/**
 * @brief Represents a single space
 */
#define CHAR_SPACE 64

/**
 * @brief Mask to get the parameter type of special text parameters
 */
#define CHAR_MASK C_16_2_8(0xFF, 0)

/**
 * @brief Text parameter to add an arbitrary horizontal spacing
 */
#define CHAR_GAP_MASK C_16_2_8(0x80, 0)

/**
 * @brief Text parameter to change the current text color
 */
#define CHAR_COLOR_MASK C_16_2_8(0x81, 0)

/**
 * @brief Text parameter to change text display speed
 */
#define CHAR_SPEED_MASK C_16_2_8(0x82, 0)

/**
 * @brief Text parameter to change the current horizontal cursor position
 */
#define CHAR_INDENT_MASK C_16_2_8(0x83, 0)

/**
 * @brief Displays Samus's face during a navigation conversation
 */
#define CHAR_SAMUS_FACE C_16_2_8(0xB0, 1)

/**
 * @brief Displays the SA-X's face during a navigation conversation
 */
#define CHAR_SA_X_FACE C_16_2_8(0xB0, 2)

/**
 * @brief Used in the first navigation conversation at the start of the game
 */
#define CHAR_GAME_START C_16_2_8(0xB0, 3)

/**
 * @brief Shows the current target on the map during a navigation conversation
 */
#define CHAR_TARGET C_16_2_8(0xE0, 0)

/**
 * @brief Waits until the target is revealed during a navigation conversation
 */
#define CHAR_TARGET_WAIT C_16_2_8(0xE0, 1)

/**
 * @brief Text paramater to delay before showing the next character
 */
#define CHAR_DELAY_MASK C_16_2_8(0xE1, 0)

/**
 * @brief Text parameter to set the current speaker during a navigation conversation
 */
#define CHAR_SPEAKER_MASK C_16_2_8(0xE2, 0)

/**
 * @brief Sets the current speaker to Adam during a navigation conversation
 */
#define CHAR_SPEAKER_ADAM (CHAR_SPEAKER_MASK | NAV_SPEAKER_ADAM)

/**
 * @brief Sets the current speaker to Samus during a navigation conversation
 */
#define CHAR_SPEAKER_SAMUS (CHAR_SPEAKER_MASK | NAV_SPEAKER_SAMUS)

/**
 * @brief Sets the current speaker to the federation during a navigation conversation
 */
#define CHAR_SPEAKER_FEDERATION (CHAR_SPEAKER_MASK | NAV_SPEAKER_FEDERATION)

/**
 * @brief Text paramater to open or close a pop-up during a navigation conversation
 */
#define CHAR_POP_UP_MASK C_16_2_8(0xE3, 0)

/**
 * @brief Opens a pop-up during a navigation conversation
 */
#define CHAR_POP_UP_OPEN (CHAR_POP_UP_MASK | 0)

/**
 * @brief Closes a pop-up during a navigation conversation
 */
#define CHAR_POP_UP_CLOSE (CHAR_POP_UP_MASK | 1)

/**
 * @brief Displays the "Is your objective clear?" text
 */
#define CHAR_OBJECTIVE C_16_2_8(0xFB, 0)

/**
 * @brief Indicates that the next page arrow should be displayed
 */
#define CHAR_NEXT_PAGE_ARROW C_16_2_8(0xFC, 0)

/**
 * @brief Indicates that the text should change page
 */
#define CHAR_NEW_PAGE C_16_2_8(0xFD, 0)

/**
 * @brief Indicates that the text should change line
 */
#define CHAR_NEWLINE C_16_2_8(0xFE, 0)

/**
 * @brief Text terminator
 */
#define CHAR_TERMINATOR C_16_2_8(0xFF, 0)

#endif /* TEXT_CONSTANTS_H */
