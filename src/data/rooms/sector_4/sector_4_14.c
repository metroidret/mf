#include "data/rooms/sector_4_rooms_data.h"
#include "macros.h"

const u8 sSector4_14_Clipdata[355] = {
    19, // Room width
    54, // Room height
    _INCBIN_U8("data/rooms/sector_4/sector_4_14_clipdata.rle")
};

const u8 sSector4_14_Bg2[458] = {
    19, // Room width
    54, // Room height
    _INCBIN_U8("data/rooms/sector_4/sector_4_14_bg2.rle")
};

const u8 sSector4_14_Bg1[1142] = {
    19, // Room width
    54, // Room height
    _INCBIN_U8("data/rooms/sector_4/sector_4_14_bg1.rle")
};

const u8 sSector4_14_Spriteset0[ENEMY_ROOM_DATA_ARRAY_SIZE(19)] = {
    0, 8, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(1),
    4, 9, SSP_HIDDEN_ON_ROOM_LOAD | SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(2),
    6, 9, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(2),
    11, 14, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(0),
    12, 13, SSP_HIDDEN_ON_ROOM_LOAD | SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(2),
    14, 9, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(5),
    19, 4, SSP_HIDDEN_ON_ROOM_LOAD | SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(0),
    19, 9, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(2),
    22, 18, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(1),
    23, 12, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(5),
    26, 8, SPRITESET_IDX(1),
    26, 13, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(2),
    30, 12, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(5),
    32, 11, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(2),
    35, 12, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(2),
    37, 6, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(4),
    41, 5, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(5),
    41, 7, SSP_HIDDEN_ON_ROOM_LOAD | SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(2),
    ROOM_SPRITE_DATA_TERMINATOR
};

