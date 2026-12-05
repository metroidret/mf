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
 * @brief Forces a navigation conversation to end (even if the map is scrolling to the target)
 */
#define CHAR_FORCE_END C_16_2_8(0xC0, 0)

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

enum NavConversationTextId {
    NCT_0,
    NCT_1,
    NCT_2,
    NCT_3,
    NCT_4,
    NCT_5,
    NCT_6,
    NCT_7,
    NCT_8,
    NCT_9,
    NCT_10,
    NCT_11,
    NCT_12,
    NCT_13,
    NCT_14,
    NCT_15,
    NCT_16,
    NCT_17,
    NCT_18,
    NCT_19,
    NCT_20,
    NCT_21,
    NCT_22,
    NCT_23,
    NCT_24,
    NCT_25,
    NCT_26,
    NCT_27,
    NCT_28,
    NCT_29,
    NCT_30,
    NCT_31,
    NCT_32,
    NCT_33,
    NCT_34,
    NCT_35,
    NCT_36,
    NCT_37,
    NCT_38,
    NCT_39,
    NCT_40,
    NCT_41,
    NCT_42,
    NCT_43,
    NCT_44,
    NCT_45,
    NCT_46,
    NCT_47,
    NCT_48,
    NCT_49,
    NCT_50,
    NCT_51,
    NCT_52,
    NCT_53,
    NCT_54,
    NCT_55,
    NCT_56,
    NCT_57,
    NCT_58,
    NCT_59,
    NCT_60,
    NCT_61,
    NCT_62,
    NCT_63,
    NCT_64,
    NCT_65,
    NCT_66,
    NCT_67,
    NCT_68,
    NCT_69,
    NCT_70,
    NCT_71,
    NCT_72,
    NCT_73,
    NCT_74,
    NCT_75,
    NCT_76,
    NCT_77,
    NCT_78,
    NCT_79,
    NCT_80,
    NCT_81,
    NCT_82,
    NCT_83,
    NCT_84,
    NCT_85,
    NCT_86,
    NCT_87,
    NCT_88,
    NCT_89,
    NCT_90,
    NCT_91,
    NCT_92,
    NCT_93,
    NCT_94,
    NCT_95,
    NCT_96,
    NCT_97,
    NCT_98,
    NCT_99,
    NCT_100,
    NCT_101,
    NCT_102,
    NCT_103,
    NCT_104,
    NCT_105,
    NCT_106,
    NCT_107,
    NCT_108,
    NCT_109,
    NCT_110,
    NCT_111,
    NCT_112,
    NCT_113,

    NCT_COUNT
};

enum PauseScreenTextId {
    PST_0,
    PST_1,
    PST_2,
    PST_3,
    PST_4,
    PST_5,
    PST_6,
    PST_7,
    PST_8,
    PST_9,
    PST_10,
    PST_11,
    PST_12,
    PST_13,
    PST_14,
    PST_15,
    PST_16,
    PST_17,
    PST_18,
    PST_19,
    PST_20,
    PST_21,
    PST_22,
    PST_23,
    PST_24,
    PST_25,
    PST_26,
    PST_27,
    PST_28,
    PST_29,
    PST_30,
    PST_31,
    PST_32,
    PST_33,
    PST_34,
    PST_35,
    PST_36,
    PST_37,
    PST_38,
    PST_39,
    PST_40,
    PST_41,
    PST_42,
    PST_43,
    PST_44,
    PST_45,
    PST_46,
    PST_47,
    PST_48,
    PST_49,
    PST_50,
    PST_51,
    PST_52,
    PST_53,
    PST_54,
    PST_55,
    PST_56,
    PST_57,
    PST_58,
    PST_59,
    PST_60,
    PST_61,
    PST_62,
    PST_63,
    PST_64,
    PST_65,
    PST_66,
    PST_67,
    PST_68,
    PST_69,
    PST_70,
    PST_71,
    PST_72,
    PST_73,
    PST_74,
    PST_75,
    PST_76,
    PST_77,
    PST_78,
    PST_79,
    PST_80,
    PST_81,
    PST_82,
    PST_83,
    PST_84,
    PST_85,
    PST_86,
    PST_87,
    PST_88,
    PST_89,
    PST_90,
    PST_91,
    PST_92,
    PST_93,
    PST_94,
    PST_95,
    PST_96,
    PST_97,
    PST_98,
    PST_99,
    PST_100,
    PST_101,
    PST_102,
    PST_103,
    PST_104,
    PST_105,
    PST_106,
    PST_107,
    PST_108,
    PST_109,
    PST_110,

    PST_COUNT
};

enum MonologueTextId {
    MONOLOGUE_INTRO_12,
    MONOLOGUE_ELEVATOR_1,
    MONOLOGUE_ELEVATOR_2,
    MONOLOGUE_ELEVATOR_3,
    MONOLOGUE_ELEVATOR_4,
    MONOLOGUE_ELEVATOR_5,
    MONOLOGUE_NAV_ROOM,
    MONOLOGUE_ENDING,
    MONOLOGUE_INTRO_1,
    MONOLOGUE_INTRO_2,
    MONOLOGUE_INTRO_3,
    MONOLOGUE_INTRO_4,
    MONOLOGUE_INTRO_5,
    MONOLOGUE_INTRO_6,
    MONOLOGUE_INTRO_7,
    MONOLOGUE_INTRO_8,
    MONOLOGUE_INTRO_9,
    MONOLOGUE_INTRO_10,
    MONOLOGUE_INTRO_11,

    MONOLOGUE_COUNT
};

enum LocationTextId {
    LT_MAIN_DECK,
    LT_SECTOR_1,
    LT_SECTOR_2,
    LT_SECTOR_3,
    LT_SECTOR_4,
    LT_SECTOR_5,
    LT_SECTOR_6,
    LT_REACTOR_SILO,
    LT_RESTRICTED_ZONE,
    LT_OPERATIONS_DECK,
    LT_HABITATION_DECK,
    LT_DOCKING_BAYS,
    LT_NAVIGATION_ROOM,
    LT_DATA_ROOM,
    LT_SECURITY_ROOM,
    LT_RECHARGE_ROOM,
    LT_SAVE_ROOM,
    LT_OPERATIONS_ROOM,
    LT_QUARANTINE_BAY,
    LT_SUB_ZERO_CONTAINMENT,
    LT_CENTRAL_REACTOR_CORE,
    LT_AUXILIARY_POWER_STATION,
    LT_RESTRICTED_LABORATORY,
    LT_PUMP_CONTROL_UNIT,
    LT_MAIN_BOILER,
    LT_MAIN_BOILER_CONTROL_ROOM,

    LT_COUNT
};

enum MessageTextId {
    MESSAGE_LEVEL_1_UNLOCKED,
    MESSAGE_LEVEL_2_UNLOCKED,
    MESSAGE_LEVEL_3_UNLOCKED,
    MESSAGE_LEVEL_4_UNLOCKED,
    MESSAGE_MISSILE_DATA_DOWNLOADED,
    MESSAGE_SUPER_MISSILE_DATA_DOWNLOADED,
    MESSAGE_BOMB_DATA_DOWNLOADED,
    MESSAGE_POWER_BOMB_DATA_DOWNLOADED,
    MESSAGE_ICE_MISSILES_DOWNLOADED,
    MESSAGE_DIFFUSION_MISSILES_DOWNLOADED,
    MESSAGE_MORPH_BALL_RECOVERED,
    MESSAGE_HI_JUMP_RECOVERED,
    MESSAGE_SCREW_ATTACK_RECOVERED,
    MESSAGE_SPACE_JUMP_RECOVERED,
    MESSAGE_SPEED_BOOSTER_RECOVERED,
    MESSAGE_VARIA_SUIT_RECOVERED,
    MESSAGE_GRAVITY_SUIT_RECOVERED,
    MESSAGE_CHARGE_BEAM_RECOVERED,
    MESSAGE_WIDE_BEAM_RECOVERED,
    MESSAGE_WAVE_BEAM_RECOVERED,
    MESSAGE_PLASMA_BEAM_RECOVERED,
    MESSAGE_ICE_BEAM_RECOVERED,
    MESSAGE_ATMOSPHERIC_STABILIZER_4_LEFT,
    MESSAGE_ATMOSPHERIC_STABILIZER_3_LEFT,
    MESSAGE_ATMOSPHERIC_STABILIZER_2_LEFT,
    MESSAGE_ATMOSPHERIC_STABILIZER_1_LEFT,
    MESSAGE_ATMOSPHERIC_STABILIZER_ALL_ONLINE,
    MESSAGE_WATER_LEVEL_LOWERED,
    MESSAGE_COOLING_UNIT_OPERATIONAL,
    MESSAGE_HABITATION_GATE_OPENING,
    MESSAGE_AUXILIARY_POWER_ENGAGED,
    MESSAGE_RESTRICTED_LAB_DETACHMENT,
    MESSAGE_ORBIT_CHANGE_IMPLEMENTED,
    MESSAGE_SAVE_PROMPT,
    MESSAGE_SAVE_COMPLETE,
    MESSAGE_UPLINK_TO_ADAM,
    MESSAGE_WEAPON_RESUPPLY_COMPLETE,
    MESSAGE_ENERGY_RECHARGE_COMPLETE,
    MESSAGE_WEAPONS_AND_ENERGY_RESTORED,
    MESSAGE_ENERGY_TANK_ACQUIRED,
    MESSAGE_MISSILE_TANK_ACQUIRED,
    MESSAGE_POWER_BOMB_TANK_ACQUIRED,
    MESSAGE_ENEMY_LOCATION_ABNORMAL,
    MESSAGE_OBJECTIVE_CLEAR,
    MESSAGE_CONFIRM_OBJECTIVE,
    MESSAGE_ENGAGE_SLEEP_MODE_1,
    MESSAGE_ENGAGE_SLEEP_MODE_2,
    MESSAGE_ENGAGE_SLEEP_MODE_3,

    MESSAGE_COUNT
};

#endif /* TEXT_CONSTANTS_H */
