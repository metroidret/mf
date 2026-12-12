#include "data/rooms/sector_3_rooms_data.h"
#include "macros.h"

const u8 sSector3_27_Clipdata[94] = {
    64, // Room width
    14, // Room height
    _INCBIN_U8("data/rooms/sector_3/sector_3_27_clipdata.rle")
};

const u8 sSector3_27_Bg2[42] = {
    64, // Room width
    14, // Room height
    _INCBIN_U8("data/rooms/sector_3/sector_3_27_bg2.rle")
};

const u8 sSector3_27_Spriteset1[ENEMY_ROOM_DATA_ARRAY_SIZE(14)] = {
    4, 22, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(2),
    4, 36, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(2),
    6, 30, SPRITESET_IDX(1),
    9, 9, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 13, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 16, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 23, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 27, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 33, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 40, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 44, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 49, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 53, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    ROOM_SPRITE_DATA_TERMINATOR
};

const u8 sSector3_27_Bg1[387] = {
    64, // Room width
    14, // Room height
    _INCBIN_U8("data/rooms/sector_3/sector_3_27_bg1.rle")
};

const u8 sSector3_27_Spriteset0[ENEMY_ROOM_DATA_ARRAY_SIZE(17)] = {
    6, 29, SPRITESET_IDX(1),
    9, 9, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 12, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 15, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 18, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 20, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 23, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 26, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 29, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 32, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 34, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 38, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 42, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 46, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 49, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    9, 53, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    ROOM_SPRITE_DATA_TERMINATOR
};

const u8 sSector3_27_Bg0[98] = {
    64, // Room width
    14, // Room height
    _INCBIN_U8("data/rooms/sector_3/sector_3_27_bg0.rle")
};

