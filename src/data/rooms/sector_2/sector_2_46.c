#include "data/rooms/sector_2_rooms_data.h"
#include "macros.h"

const u8 sSector2_46_Clipdata[509] = {
    19, // Room width
    84, // Room height
    _INCBIN_U8("data/rooms/sector_2/sector_2_46_clipdata.rle")
};

const u8 sSector2_46_Bg2[953] = {
    19, // Room width
    84, // Room height
    _INCBIN_U8("data/rooms/sector_2/sector_2_46_bg2.rle")
};

const u8 sSector2_46_Spriteset1[ENEMY_ROOM_DATA_ARRAY_SIZE(15)] = {
    14, 13, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(4),
    18, 11, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    29, 5, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    35, 12, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(4),
    41, 14, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    43, 8, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(4),
    44, 3, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    58, 9, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    63, 12, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(4),
    65, 10, SPRITESET_IDX(1),
    67, 6, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(5),
    67, 7, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    80, 9, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    80, 10, SSP_X_ABSORBABLE_BY_SAMUS | SPRITESET_IDX(5),
    ROOM_SPRITE_DATA_TERMINATOR
};

const u8 sSector2_46_Bg1[1268] = {
    19, // Room width
    84, // Room height
    _INCBIN_U8("data/rooms/sector_2/sector_2_46_bg1.rle")
};

const u8 sSector2_46_Spriteset0[ENEMY_ROOM_DATA_ARRAY_SIZE(9)] = {
    18, 11, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    29, 5, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    40, 14, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    44, 3, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    58, 9, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    64, 11, SPRITESET_IDX(1),
    67, 8, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    80, 9, SSP_UNINFECTED_OR_BOSS | SPRITESET_IDX(3),
    ROOM_SPRITE_DATA_TERMINATOR
};

