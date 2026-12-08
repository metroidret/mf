#include "data/nav_conversation_data.h"

#include "macros.h"
#include "constants/event.h"

const struct NavConversationPopUp sNavConversationPopUp_Empty = {
    .pGraphics = NULL,
    .stage = 0,
    .popUpSlot = 0,
    .popUpId = NAV_POP_UP_NONE,
    .timer = 0,
    .animation = 0,
    .paletteFade = 0
};

const u8 sNavConversationTextBoxCursorYPositions[NAV_TEXT_BOX_COUNT][2] = {
    [NAV_TEXT_BOX_BOTTOM] = { 128, 150 },
    [NAV_TEXT_BOX_TOP] = { 25, 47 }
};

const struct NavTargetLocationInfo sNavTargetLocationInfo[33] = {
    {
        .conversationNumber = NAV_CONV_GO_TO_QUARANTINE_BAY,
        .navTargetLocation = NAV_TARGET_LOC_MAIN_DECK,
        .mapX = 9,
        .mapY = 10,
        .targetTextDirection = TARGET_DIR_LEFT
    },
    {
        .conversationNumber = NAV_CONV_QUARANTINE_BAY_IS_AHEAD,
        .navTargetLocation = NAV_TARGET_LOC_MAIN_DECK,
        .mapX = 9,
        .mapY = 10,
        .targetTextDirection = TARGET_DIR_LEFT
    },
    {
        .conversationNumber = NAV_CONV_3,
        .navTargetLocation = NAV_TARGET_LOC_NONE,
        .mapX = 9,
        .mapY = 10,
        .targetTextDirection = TARGET_DIR_ABOVE
    },
    {
        .conversationNumber = NAV_CONV_UNLOCKED_LEVEL_0_HATCHES,
        .navTargetLocation = NAV_TARGET_LOC_MAIN_DECK,
        .mapX = 25,
        .mapY = 9,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_MISSILES_DATA_ROOM,
        .navTargetLocation = NAV_TARGET_LOC_OPERATIONS_DECK,
        .mapX = 16,
        .mapY = 2,
        .targetTextDirection = TARGET_DIR_LEFT
    },
    {
        .conversationNumber = NAV_CONV_MISSILES_DATA_ROOM_JUST_AHEAD,
        .navTargetLocation = NAV_TARGET_LOC_OPERATIONS_DECK,
        .mapX = 16,
        .mapY = 2,
        .targetTextDirection = TARGET_DIR_LEFT
    },
    {
        .conversationNumber = NAV_CONV_FIND_WAY_TO_ARACHNUS,
        .navTargetLocation = NAV_TARGET_LOC_MAIN_DECK,
        .mapX = 25,
        .mapY = 9,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_SRX1,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_1,
        .mapX = 3,
        .mapY = 2,
        .targetTextDirection = TARGET_DIR_RIGHT
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_TRO1,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_2,
        .mapX = 4,
        .mapY = 3,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_FIND_SECURITY_ROOM_AND_DOWNLOAD_BOMBS,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_2,
        .mapX = 2,
        .mapY = 5,
        .targetTextDirection = TARGET_DIR_LEFT
    },
    {
        .conversationNumber = NAV_CONV_LEVEL_1_UNLOCKED_GO_DOWNLOAD_BOMBS,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_2,
        .mapX = 2,
        .mapY = 5,
        .targetTextDirection = TARGET_DIR_LEFT
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_AQA1,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_4,
        .mapX = 20,
        .mapY = 5,
        .targetTextDirection = TARGET_DIR_LEFT
    },
    {
        .conversationNumber = NAV_CONV_GO_DEFEAT_SERRIS,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_4,
        .mapX = 8,
        .mapY = 3,
        .targetTextDirection = TARGET_DIR_ABOVE
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_PYR1,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_3,
        .mapX = 6,
        .mapY = 3,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_FIND_SECURITY_ROOM_AND_DOWNLOAD_SUPER_MISSILES,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_3,
        .mapX = 19,
        .mapY = 4,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_LEVEL_2_UNLOCKED_GO_DOWNLOAD_SUPER_MISSILES,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_3,
        .mapX = 19,
        .mapY = 4,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_NOC1,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_6,
        .mapX = 2,
        .mapY = 3,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_FEDERATION_MONITOR_SAMUS,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_6,
        .mapX = 2,
        .mapY = 3,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_NOC1_AFTER_FEDERATION,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_6,
        .mapX = 2,
        .mapY = 3,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_GO_DOWNLOAD_VARIA_SUIT,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_6,
        .mapX = 10,
        .mapY = 12,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_ARC1,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_5,
        .mapX = 2,
        .mapY = 3,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_FIND_SECURITY_ROOM_AND_DOWNLOAD_ICE_MISSILES,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_5,
        .mapX = 13,
        .mapY = 6,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_LEVEL_3_UNLOCKED_GO_DOWNLOAD_ICE_MISSILES,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_5,
        .mapX = 13,
        .mapY = 6,
        .targetTextDirection = TARGET_DIR_RIGHT
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_THE_MAIN_BOILER,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_3,
        .mapX = 4,
        .mapY = 9,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_THE_HABITATION_DECK,
        .navTargetLocation = NAV_TARGET_LOC_HABITATION_DECK,
        .mapX = 10,
        .mapY = 3,
        .targetTextDirection = TARGET_DIR_ABOVE
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_ARC2,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_5,
        .mapX = 13,
        .mapY = 6,
        .targetTextDirection = TARGET_DIR_RIGHT
    },
    {
        .conversationNumber = NAV_CONV_GO_DOWNLOAD_POWER_BOMBS,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_5,
        .mapX = 13,
        .mapY = 6,
        .targetTextDirection = TARGET_DIR_RIGHT
    },
    {
        .conversationNumber = NAV_CONV_RETURN_TO_YOUR_SHIP,
        .navTargetLocation = NAV_TARGET_LOC_DOCKING_BAYS,
        .mapX = 21,
        .mapY = 14,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_REACTIVATE_THE_AUXILIARY_POWER_SYSTEM,
        .navTargetLocation = NAV_TARGET_LOC_REACTOR_SILO,
        .mapX = 21,
        .mapY = 20,
        .targetTextDirection = TARGET_DIR_ABOVE
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_ARC3,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_5,
        .mapX = 2,
        .mapY = 3,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_NOC2,
        .navTargetLocation = NAV_TARGET_LOC_SECTOR_6,
        .mapX = 2,
        .mapY = 3,
        .targetTextDirection = TARGET_DIR_BELOW
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_OPERATIONS_ROOM,
        .navTargetLocation = NAV_TARGET_LOC_OPERATIONS_DECK,
        .mapX = 16,
        .mapY = 1,
        .targetTextDirection = TARGET_DIR_LEFT
    },
    {
        .conversationNumber = NAV_CONV_GO_TO_OPERATIONS_ROOM_2,
        .navTargetLocation = NAV_TARGET_LOC_OPERATIONS_DECK,
        .mapX = 16,
        .mapY = 1,
        .targetTextDirection = TARGET_DIR_LEFT
    }
};

const u8 sNavTargetOamIds[TARGET_DIR_COUNT] = {
    [TARGET_DIR_ABOVE] = PAUSE_OAM_ID_MAP_TARGET_ABOVE,
    [TARGET_DIR_BELOW] = PAUSE_OAM_ID_MAP_TARGET_BELOW,
    [TARGET_DIR_LEFT] = PAUSE_OAM_ID_MAP_TARGET_LEFT,
    [TARGET_DIR_RIGHT] = PAUSE_OAM_ID_MAP_TARGET_RIGHT
};

const u8 sNavConversationPortraitOamIds[6][3] = {
    [0] = {
        PAUSE_OAM_ID_SAMUS_TEXT_BOX_EDGE,
        PAUSE_OAM_ID_UNK_81,
        PAUSE_OAM_ID_SAMUS_PORTRAIT_STILL
    },
    [1] = {
        PAUSE_OAM_ID_SAMUS_TEXT_BOX,
        PAUSE_OAM_ID_SAMUS_TEXT_BOX_BACKGROUND,
        PAUSE_OAM_ID_SAMUS_PORTRAIT_OPENING
    },
    [2] = {
        PAUSE_OAM_ID_SAMUS_TEXT_BOX_CLOSING,
        PAUSE_OAM_ID_SAMUS_TEXT_BOX_BACKGROUND_CLOSING,
        PAUSE_OAM_ID_SAMUS_PORTRAIT_CLOSING
    },
    [3] = {
        PAUSE_OAM_ID_FED_TEXT_BOX_EDGE,
        PAUSE_OAM_ID_UNK_87,
        PAUSE_OAM_ID_FEDERATION_PORTRAIT_STILL
    },
    [4] = {
        PAUSE_OAM_ID_FED_TEXT_BOX_OUTLINE,
        PAUSE_OAM_ID_FED_TEXT_BOX_BACKGROUND,
        PAUSE_OAM_ID_FEDERATION_PORTRAIT_OPENING
    },
    [5] = {
        PAUSE_OAM_ID_FED_TEXT_BOX_CLOSING,
        PAUSE_OAM_ID_FED_TEXT_BOX_BACKGROUND_CLOSING,
        PAUSE_OAM_ID_FEDERATION_PORTRAIT_CLOSING
    }
};

const u8 sNavConversationMosaicTarget = 0xEE;

static const u16 sNavPopUpGeronPal[1 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/nav_pop_up_geron.pal");
static const u16 sNavPopUpGeronAnimColors[1 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/nav_pop_up_geron_anim_colors.pal");
static const u16 sNavPopUpYellowXParasitePal[1 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/nav_pop_up_yellow_x_parasite.pal");
static const u16 sNavPopUpYellowXParasiteAnimColors[1 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/nav_pop_up_yellow_x_parasite_anim_colors.pal");
static const u16 sNavPopUpAnimalsPal[1 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/nav_pop_up_animals.pal");
static const u16 sNavPopUpAnimalsAnimColors[1 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/nav_pop_up_animals_anim_colors.pal");
static const u16 sNavPopUpBlueXParasitePal[1 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/nav_pop_up_blue_x_parasite.pal");
static const u16 sNavPopUpBlueXParasiteAnimColors[1 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/nav_pop_up_blue_x_parasite_anim_colors.pal");

static const u32 sNavPopUpGeronGfx[456] = INCBIN_U32("data/menus/pause_screen/nav_pop_up_geron.gfx.lz");
static const u32 sNavPopUpXParasiteGfx[1483] = INCBIN_U32("data/menus/pause_screen/nav_pop_up_x_parasite.gfx.lz");
static const u32 sNavPopUpAnimalsGfx[3357] = INCBIN_U32("data/menus/pause_screen/nav_pop_up_animals.gfx.lz");

static const u8 sNavPopUpGeronAnimation[6][2] = {
    // Frame, duration
    { 0, 20 },
    { 1, 10 },
    { 2, 10 },
    { 3, 13 },
    { 2, 13 },
    { 1, 13 },
};

static const u8 sNavPopUpXParasiteAnimation[16][2] = {
    // Frame, duration
    { 0, 3 },
    { 1, 3 },
    { 2, 3 },
    { 3, 3 },
    { 4, 3 },
    { 5, 3 },
    { 6, 3 },
    { 7, 3 },
    { 8, 3 },
    { 9, 3 },
    { 10, 3 },
    { 11, 3 },
    { 12, 3 },
    { 13, 3 },
    { 14, 3 },
    { 15, 3 },
};

static const u8 sNavPopUpAnimalsAnimation[48][2] = {
    // Frame, duration
    { 0, 8 },
    { 1, 8 },
    { 2, 8 },
    { 1, 8 },
    { 0, 8 },
    { 1, 8 },
    { 2, 8 },
    { 1, 8 },
    { 0, 8 },
    { 3, 8 },
    { 4, 8 },
    { 3, 8 },
    { 0, 8 },
    { 3, 8 },
    { 4, 8 },
    { 5, 8 },
    { 6, 8 },
    { 9, 8 },
    { 10, 8 },
    { 9, 8 },
    { 6, 8 },
    { 7, 8 },
    { 8, 8 },
    { 7, 8 },
    { 6, 8 },
    { 11, 8 },
    { 12, 8 },
    { 11, 8 },
    { 6, 8 },
    { 7, 8 },
    { 8, 8 },
    { 7, 8 },
    { 6, 8 },
    { 5, 8 },
    { 4, 8 },
    { 3, 8 },
    { 0, 8 },
    { 13, 8 },
    { 14, 8 },
    { 15, 8 },
    { 16, 8 },
    { 17, 8 },
    { 18, 8 },
    { 17, 8 },
    { 16, 8 },
    { 15, 8 },
    { 14, 8 },
    { 13, 8 },
};

const struct NavPopUpGraphicsInfo sNavPopUpGraphicsInfo[NAV_POP_UP_COUNT] = {
    [NAV_POP_UP_NONE] = {
        .pAnimation = sNavPopUpGeronAnimation,
        .frameCount = ARRAY_SIZE(sNavPopUpGeronAnimation),
        .pPalette = sNavPopUpGeronPal,
        .pAnimColors = sNavPopUpGeronAnimColors,
        .animColorDelay = 0,
        .tileRowCount = 6,
        .vramRowOffset = 0,
        .rowSize = 8,
        .unk_12_4 = 0x0,
        .pGraphics = sNavPopUpGeronGfx
    },
    [NAV_POP_UP_GERON] = {
        .pAnimation = sNavPopUpGeronAnimation,
        .frameCount = ARRAY_SIZE(sNavPopUpGeronAnimation),
        .pPalette = sNavPopUpGeronPal,
        .pAnimColors = sNavPopUpGeronAnimColors,
        .animColorDelay = 0,
        .tileRowCount = 6,
        .vramRowOffset = 0,
        .rowSize = 8,
        .unk_12_4 = 0x0,
        .pGraphics = sNavPopUpGeronGfx
    },
    [NAV_POP_UP_YELLOW_X_PARASITE] = {
        .pAnimation = sNavPopUpXParasiteAnimation,
        .frameCount = ARRAY_SIZE(sNavPopUpXParasiteAnimation),
        .pPalette = sNavPopUpYellowXParasitePal,
        .pAnimColors = sNavPopUpYellowXParasiteAnimColors,
        .animColorDelay = 0,
        .tileRowCount = 4,
        .vramRowOffset = 1,
        .rowSize = 4,
        .unk_12_4 = 0x2,
        .pGraphics = sNavPopUpXParasiteGfx
    },
    [NAV_POP_UP_ANIMALS] = {
        .pAnimation = sNavPopUpAnimalsAnimation,
        .frameCount = ARRAY_SIZE(sNavPopUpAnimalsAnimation),
        .pPalette = sNavPopUpAnimalsPal,
        .pAnimColors = sNavPopUpAnimalsAnimColors,
        .animColorDelay = 0,
        .tileRowCount = 6,
        .vramRowOffset = 0,
        .rowSize = 8,
        .unk_12_4 = 0x0,
        .pGraphics = sNavPopUpAnimalsGfx
    },
    [NAV_POP_UP_BLUE_X_PARASITE] = {
        .pAnimation = sNavPopUpXParasiteAnimation,
        .frameCount = ARRAY_SIZE(sNavPopUpXParasiteAnimation),
        .pPalette = sNavPopUpBlueXParasitePal,
        .pAnimColors = sNavPopUpBlueXParasiteAnimColors,
        .animColorDelay = 0,
        .tileRowCount = 4,
        .vramRowOffset = 1,
        .rowSize = 4,
        .unk_12_4 = 0x2,
        .pGraphics = sNavPopUpXParasiteGfx
    }
};

const struct NavConversationPopUpSet sNavConversationPopUpSets[NAV_POP_UP_CONV_COUNT] = {
    [NAV_POP_UP_CONV_UNLOCKED_LEVEL_0_HATCHES] = {
        .conversationNumber = NAV_CONV_UNLOCKED_LEVEL_0_HATCHES,
        .popUp1 = NAV_POP_UP_YELLOW_X_PARASITE,
        .popUp2 = NAV_POP_UP_GERON,
        .popUp3 = NAV_POP_UP_NONE
    },
    [NAV_POP_UP_CONV_GO_DOWNLOAD_VARIA_SUIT] = {
        .conversationNumber = NAV_CONV_GO_DOWNLOAD_VARIA_SUIT,
        .popUp1 = NAV_POP_UP_BLUE_X_PARASITE,
        .popUp2 = NAV_POP_UP_NONE,
        .popUp3 = NAV_POP_UP_NONE
    },
    [NAV_POP_UP_CONV_REACTIVATE_AUXILIARY_POWER_SYSTEM] = {
        .conversationNumber = NAV_CONV_REACTIVATE_THE_AUXILIARY_POWER_SYSTEM,
        .popUp1 = NAV_POP_UP_ANIMALS,
        .popUp2 = NAV_POP_UP_NONE,
        .popUp3 = NAV_POP_UP_NONE
    }
};

const u16 sMinimapNormalTileAnimatedColors[1 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/minimap_normal_tile_anim_colors.pal");
const u16 sMinimapHiddenTileAnimatedColors[1 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/minimap_hidden_tile_anim_colors.pal");
const u16 sMinimapUnusedTileAnimatedColors[1 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/minimap_unused_tile_anim_colors.pal");

const u16 sNavConversationRoomAnimatedPal[4 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/nav_conv_room_animated.pal");
const u16 sNavConversationShipAnimatedPal[8 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/nav_conv_ship_animated.pal");

const u8 sMinimapTileAnimatedColorDurations[4] = {
    CONVERT_SECONDS(8/15.f),
    CONVERT_SECONDS(4/15.f),
    CONVERT_SECONDS(4/15.f),
    CONVERT_SECONDS(4/15.f)
};

const u8 sNavConversationRoomAnimatedPalDurations[4] = {
    7, 7, 7, 7
};

const u8 sNavConversationShipAnimatedPalDurations[8] = {
    8, 8, 8, 8, 8, 8, 8, 8
};

const u16 sSamusCloseUpPal[16 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/samus_close_up.pal");

const u32 sSamusCloseUpGfx[3831] = INCBIN_U32("data/menus/pause_screen/samus_close_up.gfx.lz");

const u32 sSamusCloseUpTilemap1[358] = INCBIN_U32("data/menus/pause_screen/samus_close_up_1.tm.lz");
const u32 sSamusCloseUpTilemap2[358] = INCBIN_U32("data/menus/pause_screen/samus_close_up_2.tm.lz");
const u32 sSamusCloseUpTilemap3[358] = INCBIN_U32("data/menus/pause_screen/samus_close_up_3.tm.lz");
const u32 sSamusCloseUpTilemap4[358] = INCBIN_U32("data/menus/pause_screen/samus_close_up_4.tm.lz");

const u16 sBslDiagramTargetPal[16 * PAL_ROW] = INCBIN_U16("data/menus/pause_screen/bsl_diagram_target.pal");

const struct BslDiagram sBslDiagram_Empty = {
    .state = 0,
    .rotating = FALSE,
    .rotationTimer = 0,
    .unk_3 = 0,
    .angleIndex = 0,
    .targetAngle = 0,
    .rotationDirection = 0,
    .paletteRow = 0,
    .paletteTimer = 0,
    .targetLocation = NAV_TARGET_LOC_NONE,
    .targetMarkerState = 0,
    .unk_b = {0}
};
