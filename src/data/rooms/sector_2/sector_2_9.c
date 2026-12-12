#include "data/rooms/sector_2_rooms_data.h"
#include "macros.h"

const u8 sSector2_9_Scrolls[SCROLL_DATA_SIZE(2)] = {
    9, // Room
    2, // Number of scrolls

    // Scroll 0
    2, 17, // X bounds
    2, 14, // Y bounds
    UCHAR_MAX, UCHAR_MAX, // Breakable block position
    UCHAR_MAX, // Breakable block direction
    UCHAR_MAX, // Breakable block Y bound extension

    // Scroll 1
    17, 31, // X bounds
    2, 61, // Y bounds
    UCHAR_MAX, UCHAR_MAX, // Breakable block position
    UCHAR_MAX, // Breakable block direction
    UCHAR_MAX, // Breakable block Y bound extension
};

const u8 sSector2_9_Clipdata[404] = {
    34, // Room width
    64, // Room height
    _INCBIN_U8("data/rooms/sector_2/sector_2_9_clipdata.rle")
};

const u8 sSector2_9_Spriteset2[ENEMY_ROOM_DATA_ARRAY_SIZE(17)] = {
    3, 14, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(1),
    6, 28, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(4),
    10, 26, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    13, 7, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(0),
    16, 19, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(0),
    27, 22, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(4),
    28, 24, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(4),
    29, 23, SPRITESET_IDX(0),
    33, 22, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    33, 24, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    33, 26, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(5),
    38, 21, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    38, 26, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    46, 23, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    55, 28, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    56, 27, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(4),
    ROOM_SPRITE_DATA_TERMINATOR
};

const u8 sSector2_9_Bg2[581] = {
    34, // Room width
    64, // Room height
    _INCBIN_U8("data/rooms/sector_2/sector_2_9_bg2.rle")
};

const u8 sSector2_9_Spriteset1[ENEMY_ROOM_DATA_ARRAY_SIZE(12)] = {
    3, 14, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(1),
    10, 26, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    13, 7, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(0),
    16, 19, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(0),
    30, 23, SPRITESET_IDX(0),
    33, 21, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    33, 23, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    38, 21, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    38, 26, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    46, 22, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    56, 28, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    ROOM_SPRITE_DATA_TERMINATOR
};

const u8 sSector2_9_Bg1[1142] = {
    34, // Room width
    64, // Room height
    _INCBIN_U8("data/rooms/sector_2/sector_2_9_bg1.rle")
};

const u8 sSector2_9_Spriteset0[ENEMY_ROOM_DATA_ARRAY_SIZE(12)] = {
    3, 14, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(1),
    10, 26, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(3),
    13, 7, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(0),
    16, 19, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(0),
    29, 23, SPRITESET_IDX(0),
    33, 21, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(3),
    33, 23, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(3),
    38, 21, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(3),
    38, 25, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(3),
    46, 22, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(3),
    56, 28, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(3),
    ROOM_SPRITE_DATA_TERMINATOR
};

