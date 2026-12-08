#include "data/menus/pause_screen_misc_data.h"

#include "macros.h"
#include "constants/menus/pause_debug.h"
#include "constants/menus/pause_screen.h"
#include "constants/navigation.h"

const u8 sMainDeckNavTargetLocations[90] = {
    [0] = NAV_TARGET_LOC_MAIN_DECK,
    [1] = NAV_TARGET_LOC_DOCKING_BAYS,
    [2] = NAV_TARGET_LOC_DOCKING_BAYS,
    [3] = NAV_TARGET_LOC_DOCKING_BAYS,
    [4] = NAV_TARGET_LOC_DOCKING_BAYS,
    [5] = NAV_TARGET_LOC_DOCKING_BAYS,
    [6] = NAV_TARGET_LOC_DOCKING_BAYS,
    [7] = NAV_TARGET_LOC_MAIN_DECK,
    [8] = NAV_TARGET_LOC_MAIN_DECK,
    [9] = NAV_TARGET_LOC_MAIN_DECK,
    [10] = NAV_TARGET_LOC_MAIN_DECK,
    [11] = NAV_TARGET_LOC_MAIN_DECK,
    [12] = NAV_TARGET_LOC_OPERATIONS_DECK,
    [13] = NAV_TARGET_LOC_MAIN_DECK,
    [14] = NAV_TARGET_LOC_OPERATIONS_DECK,
    [15] = NAV_TARGET_LOC_MAIN_DECK,
    [16] = NAV_TARGET_LOC_HABITATION_DECK,
    [17] = NAV_TARGET_LOC_MAIN_DECK,
    [18] = NAV_TARGET_LOC_MAIN_DECK,
    [19] = NAV_TARGET_LOC_MAIN_DECK,
    [20] = NAV_TARGET_LOC_MAIN_DECK,
    [21] = NAV_TARGET_LOC_MAIN_DECK,
    [22] = NAV_TARGET_LOC_MAIN_DECK,
    [23] = NAV_TARGET_LOC_HABITATION_DECK,
    [24] = NAV_TARGET_LOC_MAIN_DECK,
    [25] = NAV_TARGET_LOC_MAIN_DECK,
    [26] = NAV_TARGET_LOC_MAIN_DECK,
    [27] = NAV_TARGET_LOC_MAIN_DECK,
    [28] = NAV_TARGET_LOC_MAIN_DECK,
    [29] = NAV_TARGET_LOC_MAIN_DECK,
    [30] = NAV_TARGET_LOC_MAIN_DECK,
    [31] = NAV_TARGET_LOC_MAIN_DECK,
    [32] = NAV_TARGET_LOC_MAIN_DECK,
    [33] = NAV_TARGET_LOC_OPERATIONS_DECK,
    [34] = NAV_TARGET_LOC_MAIN_DECK,
    [35] = NAV_TARGET_LOC_MAIN_DECK,
    [36] = NAV_TARGET_LOC_MAIN_DECK,
    [37] = NAV_TARGET_LOC_MAIN_DECK,
    [38] = NAV_TARGET_LOC_MAIN_DECK,
    [39] = NAV_TARGET_LOC_MAIN_DECK,
    [40] = NAV_TARGET_LOC_OPERATIONS_DECK,
    [41] = NAV_TARGET_LOC_MAIN_DECK,
    [42] = NAV_TARGET_LOC_MAIN_DECK,
    [43] = NAV_TARGET_LOC_MAIN_DECK,
    [44] = NAV_TARGET_LOC_MAIN_DECK,
    [45] = NAV_TARGET_LOC_OPERATIONS_DECK,
    [46] = NAV_TARGET_LOC_MAIN_DECK,
    [47] = NAV_TARGET_LOC_MAIN_DECK,
    [48] = NAV_TARGET_LOC_MAIN_DECK,
    [49] = NAV_TARGET_LOC_REACTOR_SILO,
    [50] = NAV_TARGET_LOC_REACTOR_SILO,
    [51] = NAV_TARGET_LOC_REACTOR_SILO,
    [52] = NAV_TARGET_LOC_REACTOR_SILO,
    [53] = NAV_TARGET_LOC_REACTOR_SILO,
    [54] = NAV_TARGET_LOC_REACTOR_SILO,
    [55] = NAV_TARGET_LOC_REACTOR_SILO,
    [56] = NAV_TARGET_LOC_REACTOR_SILO,
    [57] = NAV_TARGET_LOC_REACTOR_SILO,
    [58] = NAV_TARGET_LOC_REACTOR_SILO,
    [59] = NAV_TARGET_LOC_REACTOR_SILO,
    [60] = NAV_TARGET_LOC_REACTOR_SILO,
    [61] = NAV_TARGET_LOC_OPERATIONS_DECK,
    [62] = NAV_TARGET_LOC_MAIN_DECK,
    [63] = NAV_TARGET_LOC_RESTRICTED_LAB,
    [64] = NAV_TARGET_LOC_RESTRICTED_LAB,
    [65] = NAV_TARGET_LOC_RESTRICTED_LAB,
    [66] = NAV_TARGET_LOC_RESTRICTED_LAB,
    [67] = NAV_TARGET_LOC_RESTRICTED_LAB,
    [68] = NAV_TARGET_LOC_RESTRICTED_LAB,
    [69] = NAV_TARGET_LOC_REACTOR_SILO,
    [70] = NAV_TARGET_LOC_HABITATION_DECK,
    [71] = NAV_TARGET_LOC_MAIN_DECK,
    [72] = NAV_TARGET_LOC_MAIN_DECK,
    [73] = NAV_TARGET_LOC_MAIN_DECK,
    [74] = NAV_TARGET_LOC_MAIN_DECK,
    [75] = NAV_TARGET_LOC_OPERATIONS_DECK,
    [76] = NAV_TARGET_LOC_MAIN_DECK,
    [77] = NAV_TARGET_LOC_HABITATION_DECK,
    [78] = NAV_TARGET_LOC_RESTRICTED_LAB,
    [79] = NAV_TARGET_LOC_RESTRICTED_LAB,
    [80] = NAV_TARGET_LOC_RESTRICTED_LAB,
    [81] = NAV_TARGET_LOC_RESTRICTED_LAB,
    [82] = NAV_TARGET_LOC_MAIN_DECK,
    [83] = NAV_TARGET_LOC_OPERATIONS_DECK,
    [84] = NAV_TARGET_LOC_MAIN_DECK,
    [85] = NAV_TARGET_LOC_MAIN_DECK,
    [86] = NAV_TARGET_LOC_MAIN_DECK,
    [87] = NAV_TARGET_LOC_MAIN_DECK,
    [88] = NAV_TARGET_LOC_MAIN_DECK,
    [89] = NAV_TARGET_LOC_MAIN_DECK
};

const u8 sPauseScreenAreaNameOamIds[AREA_NORMAL_COUNT][2] = {
    [AREA_MAIN_DECK] = { PAUSE_OAM_ID_MAIN_DECK_TEXT, PAUSE_OAM_ID_MAIN_DECK_TEXT_APPEARING },
    [AREA_SECTOR_1] = { PAUSE_OAM_ID_SECTOR_1_TEXT, PAUSE_OAM_ID_SECTOR_1_TEXT_APPEARING },
    [AREA_SECTOR_2] = { PAUSE_OAM_ID_SECTOR_2_TEXT, PAUSE_OAM_ID_SECTOR_2_TEXT_APPEARING },
    [AREA_SECTOR_3] = { PAUSE_OAM_ID_SECTOR_3_TEXT, PAUSE_OAM_ID_SECTOR_3_TEXT_APPEARING },
    [AREA_SECTOR_4] = { PAUSE_OAM_ID_SECTOR_4_TEXT, PAUSE_OAM_ID_SECTOR_4_TEXT_APPEARING },
    [AREA_SECTOR_5] = { PAUSE_OAM_ID_SECTOR_5_TEXT, PAUSE_OAM_ID_SECTOR_5_TEXT_APPEARING },
    [AREA_SECTOR_6] = { PAUSE_OAM_ID_SECTOR_6_TEXT, PAUSE_OAM_ID_SECTOR_6_TEXT_APPEARING }
};

const u8 sPauseScreenSecurityLevelOamInfo[SECURITY_LEVEL_COUNT - 1][2] = {
    [SECURITY_LEVEL_1 - 1] = { PAUSE_OAM_IDX_L1_STATUS, PAUSE_OAM_ID_L1_LOCK },
    [SECURITY_LEVEL_2 - 1] = { PAUSE_OAM_IDX_L2_STATUS, PAUSE_OAM_ID_L2_LOCK },
    [SECURITY_LEVEL_3 - 1] = { PAUSE_OAM_IDX_L3_STATUS, PAUSE_OAM_ID_L3_LOCK },
    [SECURITY_LEVEL_4 - 1] = { PAUSE_OAM_IDX_L4_STATUS, PAUSE_OAM_ID_L4_LOCK }
};

const u8 sPauseScreenMapArrowOamInfo[4][PAUSE_OAM_INFO_COUNT] = {
    [0] = {
        [PAUSE_OAM_INDEX] = PAUSE_OAM_IDX_MAP_RIGHT_ARROW,
        [PAUSE_OAM_ID] = PAUSE_OAM_ID_MAP_RIGHT_ARROW,
        [PAUSE_OAM_X_POSITION] = 222,
        [PAUSE_OAM_Y_POSITION] = 76
    },
    [1] = {
        [PAUSE_OAM_INDEX] = PAUSE_OAM_IDX_MAP_LEFT_ARROW,
        [PAUSE_OAM_ID] = PAUSE_OAM_ID_MAP_LEFT_ARROW,
        [PAUSE_OAM_X_POSITION] = 10,
        [PAUSE_OAM_Y_POSITION] = 76
    },
    [2] = {
        [PAUSE_OAM_INDEX] = PAUSE_OAM_IDX_MAP_UP_ARROW,
        [PAUSE_OAM_ID] = PAUSE_OAM_ID_MAP_UP_ARROW,
        [PAUSE_OAM_X_POSITION] = 116,
        [PAUSE_OAM_Y_POSITION] = 14
    },
    [3] = {
        [PAUSE_OAM_INDEX] = PAUSE_OAM_IDX_MAP_DOWN_ARROW,
        [PAUSE_OAM_ID] = PAUSE_OAM_ID_MAP_DOWN_ARROW,
        [PAUSE_OAM_X_POSITION] = 116,
        [PAUSE_OAM_Y_POSITION] = 142
    }
};

const u8 sStatusScreenBeamFlags[5] = {
    [0] = BF_CHARGE_BEAM,
    [1] = BF_WIDE_BEAM,
    [2] = BF_PLASMA_BEAM,
    [3] = BF_WAVE_BEAM,
    [4] = BF_ICE_BEAM,
};

const u8 sStatusScreenMissileFlags[4] = {
    [0] = MBF_MISSILES,
    [1] = MBF_SUPER_MISSILES,
    [2] = MBF_ICE_MISSILES,
    [3] = MBF_DIFFUSION_MISSILES,
};

const u8 sStatusScreenBombFlags[2] = {
    [0] = MBF_BOMBS,
    [1] = MBF_POWER_BOMBS,
};

const u8 sStatusScreenSuitFlags[2] = {
    [0] = SMF_VARIA_SUIT,
    [1] = SMF_GRAVITY_SUIT,
};

const u8 sStatusScreenMiscFlags[5] = {
    [0] = SMF_MORPH_BALL,
    [1] = SMF_HIGH_JUMP,
    [2] = SMF_SPEED_BOOSTER,
    [3] = SMF_SPACE_JUMP,
    [4] = SMF_SCREW_ATTACK,
};

const u8 sStatusScreenSectionSizes[5] = {
    [0] = ARRAY_SIZE(sStatusScreenBeamFlags),
    [1] = ARRAY_SIZE(sStatusScreenMissileFlags),
    [2] = ARRAY_SIZE(sStatusScreenBombFlags),
    [3] = ARRAY_SIZE(sStatusScreenSuitFlags),
    [4] = ARRAY_SIZE(sStatusScreenMiscFlags),
};

const u16 sPauseDebugNumbersIncrementValues[5] = {
    1, 10, 100, 1000, 10000,
};

const u16 sPauseDebugNumbersMaxValues[3] = {
    [PAUSE_DEBUG_AMMO_TYPE_HEALTH] = MAX_ENERGY_AMOUNT,
    [PAUSE_DEBUG_AMMO_TYPE_MISSILES] = MAX_MISSILE_AMOUNT,
    [PAUSE_DEBUG_AMMO_TYPE_POWER_BOMBS] = MAX_POWER_BOMB_AMOUNT,
};

const u8 sMinimapHudColorMapping_Low[MINIMAP_TILE_TYPE_COUNT][PAL_ROW] = {
    [MINIMAP_TILE_TYPE_UNEXPLORED] = {
        0x00, 0x01, 0x01, 0x0C, 0x0E, 0x05, 0x0C, 0x07,
        0x01, 0x01, 0x01, 0x01, 0x0C, 0x0C, 0x0C, 0x0C,
    },
    [MINIMAP_TILE_TYPE_NORMAL] = {
        0x00, 0x01, 0x0D, 0x0D, 0x0E, 0x05, 0x01, 0x07,
        0x08, 0x02, 0x0A, 0x07, 0x08, 0x02, 0x0A, 0x07,
    },
    [MINIMAP_TILE_TYPE_HIDDEN] = {
        0x00, 0x01, 0x03, 0x03, 0x0E, 0x05, 0x01, 0x07,
        0x08, 0x02, 0x0A, 0x07, 0x08, 0x02, 0x0A, 0x07,
    }
};

const u8 sMinimapHudColorMapping_High[MINIMAP_TILE_TYPE_COUNT][PAL_ROW] = {
    [MINIMAP_TILE_TYPE_UNEXPLORED] = {
        0x00, 0x10, 0x10, 0xC0, 0xE0, 0x50, 0xC0, 0x70,
        0x10, 0x10, 0x10, 0x10, 0xC0, 0xC0, 0xC0, 0xC0,
    },
    [MINIMAP_TILE_TYPE_NORMAL] = {
        0x00, 0x10, 0xD0, 0xD0, 0xE0, 0x50, 0x10, 0x70,
        0x80, 0x20, 0xA0, 0x70, 0x80, 0x20, 0xA0, 0x70,
    },
    [MINIMAP_TILE_TYPE_HIDDEN] = {
        0x00, 0x10, 0x30, 0x30, 0xE0, 0x50, 0x10, 0x70,
        0x80, 0x20, 0xA0, 0x70, 0x80, 0x20, 0xA0, 0x70,
    }
};

const void* const sMapScreenTimeTankVramAddresses[MAP_SCREEN_TANK_TIME_COUNT] = {
    [MAP_SCREEN_CURR_ENERGY_IDX] = VRAM_OBJ + 0x3700 + 0x60 * 1,
    [MAP_SCREEN_TOTAL_ENERGY_IDX] = VRAM_OBJ + 0x3700 + 0x60 * 2,
    [MAP_SCREEN_CURR_MISSILE_IDX] = VRAM_OBJ + 0x3B00 + 0x60 * 1,
    [MAP_SCREEN_TOTAL_MISSILE_IDX] = VRAM_OBJ + 0x3B00 + 0x60 * 2,
    [MAP_SCREEN_CURR_POWER_BOMB_IDX] = VRAM_OBJ + 0x3F00 + 0x60 * 1,
    [MAP_SCREEN_TOTAL_POWER_BOMB_IDX] = VRAM_OBJ + 0x3F00 + 0x60 * 2,
    [MAP_SCREEN_IGT_HOURS_IDX] = VRAM_OBJ + 0x3300 + 0x60 * 1,
    [MAP_SCREEN_IGT_MINUTES_IDX] = VRAM_OBJ + 0x3300 + 0x60 * 2,
};

const u8 sMaintainedInputDelays[7] = {
    15, 10, 6, 4, 4, 4, 2,
};

static const u8 sPadding_576217 = 0;

const u8 sMainDeckElevatorMapCoordinates[AREA_NORMAL_COUNT][2] = {
    [AREA_MAIN_DECK] = { 0, 0 },
    [AREA_SECTOR_1] = { 5, 16 },
    [AREA_SECTOR_2] = { 9, 16 },
    [AREA_SECTOR_3] = { 4, 16 },
    [AREA_SECTOR_4] = { 10, 16 },
    [AREA_SECTOR_5] = { 3, 16 },
    [AREA_SECTOR_6] = { 11, 16 }
};

const u8 sSectorElevatorMapCoordinates[AREA_NORMAL_COUNT][2] = {
    [AREA_MAIN_DECK] = { 0, 0 },
    [AREA_SECTOR_1] = { 2, 1 },
    [AREA_SECTOR_2] = { 3, 2 },
    [AREA_SECTOR_3] = { 5, 2 },
    [AREA_SECTOR_4] = { 21, 4 },
    [AREA_SECTOR_5] = { 1, 2 },
    [AREA_SECTOR_6] = { 1, 2 }
};

const u8 sCharacterWidths[1184] = {
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    6, 6, 7, 7, 7, 8, 8, 4, 5, 5, 7, 7, 4, 8, 4, 7,
    7, 5, 7, 7, 7, 7, 7, 7, 7, 7, 4, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 5, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 5, 7, 5, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 5, 6, 8, 4, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 5, 3, 5, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 5, 5, 5, 5,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 5, 5, 5, 5,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 7, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 5, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 5, 6, 8, 4, 8, 8, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8
};
