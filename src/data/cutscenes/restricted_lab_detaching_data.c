#include "data/cutscenes/restricted_lab_detaching_data.h"
#include "macros.h"
#include "oam.h"

#include "gba/memory.h"

const u32 sRestrictedLabDetachingBgGfx[4331] = INCBIN_U32("data/cutscene/restricted_lab_detaching/background.gfx.lz");
const u32 sRestrictedLabDetachingObjGfx[3128] = INCBIN_U32("data/cutscene/restricted_lab_detaching/object.gfx.lz");

static const u16 sOamFrame_6808ac[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-32, -32, OAM_DIMS_64x64, OAM_NO_FLIP, 0, 0, 0),
};

static const u16 sOamFrame_6808b4[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 332, 3, 0),
};

static const u16 sOamFrame_6808bc[OAM_DATA_SIZE(5)] = {
    5,
    OAM_ENTRY(-8, -8, OAM_DIMS_8x8, OAM_NO_FLIP, 333, 3, 0),
    OAM_ENTRY(-8, 0, OAM_DIMS_8x8, OAM_Y_FLIP, 333, 3, 0),
    OAM_ENTRY(0, -8, OAM_DIMS_8x8, OAM_X_FLIP, 333, 3, 0),
    OAM_ENTRY(0, 0, OAM_DIMS_8x8, OAM_XY_FLIP, 333, 3, 0),
    OAM_ENTRY(-8, -12, OAM_DIMS_8x8, OAM_NO_FLIP, 332, 3, 0),
};

static const u16 sOamFrame_6808dc[OAM_DATA_SIZE(9)] = {
    9,
    OAM_ENTRY(-12, -16, OAM_DIMS_8x8, OAM_NO_FLIP, 333, 3, 0),
    OAM_ENTRY(-12, -8, OAM_DIMS_8x8, OAM_Y_FLIP, 333, 3, 0),
    OAM_ENTRY(-4, -16, OAM_DIMS_8x8, OAM_X_FLIP, 333, 3, 0),
    OAM_ENTRY(-4, -8, OAM_DIMS_8x8, OAM_XY_FLIP, 333, 3, 0),
    OAM_ENTRY(-16, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 256, 3, 0),
    OAM_ENTRY(-16, 0, OAM_DIMS_16x16, OAM_Y_FLIP, 256, 3, 0),
    OAM_ENTRY(0, -16, OAM_DIMS_16x16, OAM_X_FLIP, 256, 3, 0),
    OAM_ENTRY(0, 0, OAM_DIMS_16x16, OAM_XY_FLIP, 256, 3, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x8, OAM_NO_FLIP, 332, 3, 0),
};

static const u16 sOamFrame_680914[OAM_DATA_SIZE(12)] = {
    12,
    OAM_ENTRY(0, -20, OAM_DIMS_8x8, OAM_NO_FLIP, 333, 3, 0),
    OAM_ENTRY(0, -12, OAM_DIMS_8x8, OAM_Y_FLIP, 333, 3, 0),
    OAM_ENTRY(8, -20, OAM_DIMS_8x8, OAM_X_FLIP, 333, 3, 0),
    OAM_ENTRY(8, -12, OAM_DIMS_8x8, OAM_XY_FLIP, 333, 3, 0),
    OAM_ENTRY(-20, -24, OAM_DIMS_16x16, OAM_NO_FLIP, 256, 3, 0),
    OAM_ENTRY(-20, -8, OAM_DIMS_16x16, OAM_Y_FLIP, 256, 3, 0),
    OAM_ENTRY(-4, -24, OAM_DIMS_16x16, OAM_X_FLIP, 256, 3, 0),
    OAM_ENTRY(-4, -8, OAM_DIMS_16x16, OAM_XY_FLIP, 256, 3, 0),
    OAM_ENTRY(-16, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 258, 3, 0),
    OAM_ENTRY(-16, 0, OAM_DIMS_16x16, OAM_Y_FLIP, 258, 3, 0),
    OAM_ENTRY(0, -16, OAM_DIMS_16x16, OAM_X_FLIP, 258, 3, 0),
    OAM_ENTRY(0, 0, OAM_DIMS_16x16, OAM_XY_FLIP, 258, 3, 0),
};

static const u16 sOamFrame_68095e[OAM_DATA_SIZE(13)] = {
    13,
    OAM_ENTRY(-4, -28, OAM_DIMS_16x16, OAM_NO_FLIP, 272, 3, 0),
    OAM_ENTRY(-8, -28, OAM_DIMS_16x16, OAM_NO_FLIP, 256, 3, 0),
    OAM_ENTRY(-8, -12, OAM_DIMS_16x16, OAM_Y_FLIP, 256, 3, 0),
    OAM_ENTRY(8, -28, OAM_DIMS_16x16, OAM_X_FLIP, 256, 3, 0),
    OAM_ENTRY(8, -12, OAM_DIMS_16x16, OAM_XY_FLIP, 256, 3, 0),
    OAM_ENTRY(-20, -24, OAM_DIMS_16x16, OAM_NO_FLIP, 258, 3, 0),
    OAM_ENTRY(-20, -8, OAM_DIMS_16x16, OAM_Y_FLIP, 258, 3, 0),
    OAM_ENTRY(-4, -24, OAM_DIMS_16x16, OAM_X_FLIP, 258, 3, 0),
    OAM_ENTRY(-4, -8, OAM_DIMS_16x16, OAM_XY_FLIP, 258, 3, 0),
    OAM_ENTRY(-16, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 260, 3, 0),
    OAM_ENTRY(-16, 0, OAM_DIMS_16x16, OAM_Y_FLIP, 260, 3, 0),
    OAM_ENTRY(0, -16, OAM_DIMS_16x16, OAM_X_FLIP, 260, 3, 0),
    OAM_ENTRY(0, 0, OAM_DIMS_16x16, OAM_XY_FLIP, 260, 3, 0),
};

static const u16 sOamFrame_6809ae[OAM_DATA_SIZE(14)] = {
    14,
    OAM_ENTRY(-16, -32, OAM_DIMS_16x16, OAM_NO_FLIP, 264, 3, 0),
    OAM_ENTRY(-4, -30, OAM_DIMS_16x16, OAM_NO_FLIP, 274, 3, 0),
    OAM_ENTRY(-8, -28, OAM_DIMS_16x16, OAM_NO_FLIP, 258, 3, 0),
    OAM_ENTRY(-8, -12, OAM_DIMS_16x16, OAM_Y_FLIP, 258, 3, 0),
    OAM_ENTRY(8, -28, OAM_DIMS_16x16, OAM_X_FLIP, 258, 3, 0),
    OAM_ENTRY(8, -12, OAM_DIMS_16x16, OAM_XY_FLIP, 258, 3, 0),
    OAM_ENTRY(-20, -24, OAM_DIMS_16x16, OAM_NO_FLIP, 260, 3, 0),
    OAM_ENTRY(-20, -8, OAM_DIMS_16x16, OAM_Y_FLIP, 260, 3, 0),
    OAM_ENTRY(-4, -24, OAM_DIMS_16x16, OAM_X_FLIP, 260, 3, 0),
    OAM_ENTRY(-4, -8, OAM_DIMS_16x16, OAM_XY_FLIP, 260, 3, 0),
    OAM_ENTRY(-16, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 262, 3, 0),
    OAM_ENTRY(-16, 0, OAM_DIMS_16x16, OAM_Y_FLIP, 262, 3, 0),
    OAM_ENTRY(0, -16, OAM_DIMS_16x16, OAM_X_FLIP, 262, 3, 0),
    OAM_ENTRY(0, 0, OAM_DIMS_16x16, OAM_XY_FLIP, 262, 3, 0),
};

static const u16 sOamFrame_680a04[OAM_DATA_SIZE(12)] = {
    12,
    OAM_ENTRY(-16, -34, OAM_DIMS_16x16, OAM_NO_FLIP, 266, 3, 0),
    OAM_ENTRY(0, -32, OAM_DIMS_16x16, OAM_NO_FLIP, 264, 3, 0),
    OAM_ENTRY(-8, -24, OAM_DIMS_16x16, OAM_NO_FLIP, 272, 3, 0),
    OAM_ENTRY(-4, -32, OAM_DIMS_16x16, OAM_NO_FLIP, 276, 3, 0),
    OAM_ENTRY(-8, -28, OAM_DIMS_16x16, OAM_NO_FLIP, 260, 3, 0),
    OAM_ENTRY(-8, -12, OAM_DIMS_16x16, OAM_Y_FLIP, 260, 3, 0),
    OAM_ENTRY(8, -28, OAM_DIMS_16x16, OAM_X_FLIP, 260, 3, 0),
    OAM_ENTRY(8, -12, OAM_DIMS_16x16, OAM_XY_FLIP, 260, 3, 0),
    OAM_ENTRY(-20, -24, OAM_DIMS_16x16, OAM_NO_FLIP, 262, 3, 0),
    OAM_ENTRY(-20, -8, OAM_DIMS_16x16, OAM_Y_FLIP, 262, 3, 0),
    OAM_ENTRY(-4, -24, OAM_DIMS_16x16, OAM_X_FLIP, 262, 3, 0),
    OAM_ENTRY(-4, -8, OAM_DIMS_16x16, OAM_XY_FLIP, 262, 3, 0),
};

static const u16 sOamFrame_680a4e[OAM_DATA_SIZE(9)] = {
    9,
    OAM_ENTRY(-8, -40, OAM_DIMS_16x16, OAM_NO_FLIP, 264, 3, 0),
    OAM_ENTRY(-16, -36, OAM_DIMS_16x16, OAM_NO_FLIP, 268, 3, 0),
    OAM_ENTRY(0, -34, OAM_DIMS_16x16, OAM_NO_FLIP, 266, 3, 0),
    OAM_ENTRY(-8, -26, OAM_DIMS_16x16, OAM_NO_FLIP, 274, 3, 0),
    OAM_ENTRY(-4, -36, OAM_DIMS_16x16, OAM_NO_FLIP, 278, 3, 0),
    OAM_ENTRY(-8, -28, OAM_DIMS_16x16, OAM_NO_FLIP, 262, 3, 0),
    OAM_ENTRY(-8, -12, OAM_DIMS_16x16, OAM_Y_FLIP, 262, 3, 0),
    OAM_ENTRY(8, -28, OAM_DIMS_16x16, OAM_X_FLIP, 262, 3, 0),
    OAM_ENTRY(8, -12, OAM_DIMS_16x16, OAM_XY_FLIP, 262, 3, 0),
};

static const u16 sOamFrame_680a86[OAM_DATA_SIZE(4)] = {
    4,
    OAM_ENTRY(-8, -42, OAM_DIMS_16x16, OAM_NO_FLIP, 266, 3, 0),
    OAM_ENTRY(-16, -38, OAM_DIMS_16x16, OAM_NO_FLIP, 270, 3, 0),
    OAM_ENTRY(0, -36, OAM_DIMS_16x16, OAM_NO_FLIP, 268, 3, 0),
    OAM_ENTRY(-8, -28, OAM_DIMS_16x16, OAM_NO_FLIP, 276, 3, 0),
};

static const u16 sOamFrame_680aa0[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-8, -44, OAM_DIMS_16x16, OAM_NO_FLIP, 268, 3, 0),
    OAM_ENTRY(0, -38, OAM_DIMS_16x16, OAM_NO_FLIP, 270, 3, 0),
    OAM_ENTRY(-8, -30, OAM_DIMS_16x16, OAM_NO_FLIP, 278, 3, 0),
};

static const u16 sOamFrame_680ab4[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -46, OAM_DIMS_16x16, OAM_NO_FLIP, 270, 3, 0),
};

static const u16 sOamFrame_680abc[OAM_DATA_SIZE(8)] = {
    8,
    OAM_ENTRY(0, 0, OAM_DIMS_64x64, OAM_NO_FLIP, 648, 7, 1),
    OAM_ENTRY(-8, 16, OAM_DIMS_8x16, OAM_NO_FLIP, 711, 7, 1),
    OAM_ENTRY(-8, 32, OAM_DIMS_8x8, OAM_NO_FLIP, 775, 7, 1),
    OAM_ENTRY(0, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 584, 7, 1),
    OAM_ENTRY(-40, -16, OAM_DIMS_64x64, OAM_NO_FLIP, 768, 7, 1),
    OAM_ENTRY(-64, -64, OAM_DIMS_64x64, OAM_NO_FLIP, 384, 7, 1),
    OAM_ENTRY(0, -64, OAM_DIMS_64x64, OAM_NO_FLIP, 392, 7, 1),
    OAM_ENTRY(-32, 0, OAM_DIMS_32x16, OAM_NO_FLIP, 644, 7, 1),
};

static const u16 sOamFrame_680aee[OAM_DATA_SIZE(4)] = {
    4,
    OAM_ENTRY(0, 0, OAM_DIMS_64x64, OAM_NO_FLIP, 648, 7, 0),
    OAM_ENTRY(-8, 16, OAM_DIMS_8x16, OAM_NO_FLIP, 711, 7, 0),
    OAM_ENTRY(-8, 32, OAM_DIMS_8x8, OAM_NO_FLIP, 775, 7, 0),
    OAM_ENTRY(0, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 584, 7, 0),
};

static const u16 sOamFrame_680b08[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-64, -64, OAM_DIMS_64x64, OAM_NO_FLIP, 384, 7, 0),
    OAM_ENTRY(0, -64, OAM_DIMS_64x64, OAM_NO_FLIP, 392, 7, 0),
    OAM_ENTRY(-32, 0, OAM_DIMS_32x16, OAM_NO_FLIP, 644, 7, 0),
};

static const u16 sOamFrame_680b1c[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-40, -16, OAM_DIMS_64x64, OAM_NO_FLIP, 768, 7, 0),
};

static const u16 sOamFrame_680b24[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-32, -32, OAM_DIMS_64x64, OAM_NO_FLIP, 8, 4, 0),
};

static const u16 sOamFrame_680b2c[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-32, -32, OAM_DIMS_64x64, OAM_NO_FLIP, 16, 5, 0),
};

static const u16 sOamFrame_680b34[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-32, 8, OAM_DIMS_64x32, OAM_NO_FLIP, 720, 3, 0),
};

static const u16 sOamFrame_680b3c[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-32, 8, OAM_DIMS_64x32, OAM_NO_FLIP, 592, 3, 0),
};

static const u16 sOamFrame_680b44[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-32, 8, OAM_DIMS_64x32, OAM_NO_FLIP, 464, 3, 0),
};

static const u16 sOamFrame_680b4c[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-32, 8, OAM_DIMS_64x32, OAM_NO_FLIP, 336, 3, 0),
};

static const u16 sOamFrame_680b54[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 982, 3, 0),
};

static const u16 sOamFrame_680b5c[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 984, 0, 0),
};

static const u16 sOamFrame_680b64[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 986, 0, 0),
};

static const u16 sOamFrame_680b6c[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 988, 0, 0),
};

static const u16 sOamFrame_680b74[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 990, 0, 0),
};

static const u16 sOamFrame_680b7c[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 955, 1, 0),
};

static const u16 sOamFrame_680b84[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 956, 1, 0),
};

static const u16 sOamFrame_680b8c[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 957, 1, 0),
};

static const u16 sOamFrame_680b94[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 958, 0, 0),
};

static const u16 sOamFrame_680b9c[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 959, 1, 0),
};

static const u16 sOamFrame_680ba4[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 923, 0, 0),
};

static const u16 sOamFrame_680bac[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 924, 0, 0),
};

static const u16 sOamFrame_680bb4[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 925, 0, 0),
};

static const u16 sOamFrame_680bbc[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 926, 0, 0),
};

static const u16 sOamFrame_680bc4[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 891, 3, 0),
};

static const u16 sOamFrame_680bcc[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 927, 0, 0),
};

static const u16 sOamFrame_680bd4[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 892, 3, 0),
};

static const u16 sOamFrame_680bdc[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 893, 3, 0),
};

static const u16 sOamFrame_680be4[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 894, 3, 0),
};

static const u16 sOamFrame_680bec[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 895, 3, 0),
};

static const u16 sOamFrame_680bf4[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-16, -16, OAM_DIMS_32x32, OAM_NO_FLIP, 24, 6, 0),
};

static const u16 sOamFrame_680bfc[OAM_DATA_SIZE(8)] = {
    8,
    OAM_ENTRY(-16, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 320, 3, 0),
    OAM_ENTRY(0, -16, OAM_DIMS_16x16, OAM_X_FLIP, 320, 3, 0),
    OAM_ENTRY(0, 0, OAM_DIMS_16x16, OAM_XY_FLIP, 320, 3, 0),
    OAM_ENTRY(-16, 0, OAM_DIMS_16x16, OAM_Y_FLIP, 320, 3, 0),
    OAM_ENTRY(-4, -24, OAM_DIMS_8x8, OAM_NO_FLIP, 322, 3, 0),
    OAM_ENTRY(-24, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 354, 3, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_8x8, OAM_X_FLIP, 354, 3, 0),
    OAM_ENTRY(-4, 16, OAM_DIMS_8x8, OAM_Y_FLIP, 322, 3, 0),
};

static const u16 sOamFrame_680c2e[OAM_DATA_SIZE(8)] = {
    8,
    OAM_ENTRY(-16, -24, OAM_DIMS_16x16, OAM_NO_FLIP, 323, 3, 0),
    OAM_ENTRY(-24, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 325, 3, 0),
    OAM_ENTRY(0, -24, OAM_DIMS_16x16, OAM_X_FLIP, 323, 3, 0),
    OAM_ENTRY(8, -16, OAM_DIMS_16x16, OAM_X_FLIP, 325, 3, 0),
    OAM_ENTRY(-16, 8, OAM_DIMS_16x16, OAM_Y_FLIP, 323, 3, 0),
    OAM_ENTRY(-24, 0, OAM_DIMS_16x16, OAM_Y_FLIP, 325, 3, 0),
    OAM_ENTRY(0, 8, OAM_DIMS_16x16, OAM_XY_FLIP, 323, 3, 0),
    OAM_ENTRY(8, 0, OAM_DIMS_16x16, OAM_XY_FLIP, 325, 3, 0),
};

static const u16 sOamFrame_680c60[OAM_DATA_SIZE(8)] = {
    8,
    OAM_ENTRY(-24, -24, OAM_DIMS_16x16, OAM_NO_FLIP, 327, 3, 0),
    OAM_ENTRY(-24, -8, OAM_DIMS_8x16, OAM_NO_FLIP, 329, 3, 0),
    OAM_ENTRY(-8, -24, OAM_DIMS_16x8, OAM_NO_FLIP, 362, 3, 0),
    OAM_ENTRY(8, 8, OAM_DIMS_16x16, OAM_XY_FLIP, 327, 3, 0),
    OAM_ENTRY(8, -24, OAM_DIMS_16x16, OAM_X_FLIP, 327, 3, 0),
    OAM_ENTRY(-24, 8, OAM_DIMS_16x16, OAM_Y_FLIP, 327, 3, 0),
    OAM_ENTRY(16, -8, OAM_DIMS_8x16, OAM_X_FLIP, 329, 3, 0),
    OAM_ENTRY(-8, 16, OAM_DIMS_16x8, OAM_Y_FLIP, 362, 3, 0),
};

static const u16 sOamFrame_680c92[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 971, 3, 0),
};

static const u16 sOamFrame_680c9a[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 972, 3, 0),
};

static const u16 sOamFrame_680ca2[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 974, 3, 0),
};

static const u16 sOamFrame_680caa[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 976, 3, 0),
};

static const u16 sOamFrame_680cb2[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 978, 3, 0),
};

static const u16 sOamFrame_680cba[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 980, 3, 0),
};

static const u16 sOamFrame_680cc2[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 264, 3, 0),
};

static const u16 sOamFrame_680cca[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 266, 3, 0),
};

static const u16 sOamFrame_680cd2[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 268, 3, 0),
};

static const u16 sOamFrame_680cda[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 270, 3, 0),
};

static const u16 sOamFrame_680ce2[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 272, 3, 0),
};

static const u16 sOamFrame_680cea[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 274, 3, 0),
};

static const u16 sOamFrame_680cf2[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 276, 3, 0),
};

static const u16 sOamFrame_680cfa[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-8, -8, OAM_DIMS_16x16, OAM_NO_FLIP, 278, 3, 0),
};

static const u16 sOamFrame_680d02[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-16, -16, OAM_DIMS_32x32, OAM_NO_FLIP, 152, 3, 0),
};

static const u16 sOamFrame_680d0a[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-16, -16, OAM_DIMS_32x32, OAM_NO_FLIP, 280, 3, 0),
};

static const u16 sOamFrame_680d12[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-16, -16, OAM_DIMS_32x32, OAM_NO_FLIP, 408, 3, 0),
};

static const u16 sOamFrame_680d1a[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-16, -16, OAM_DIMS_32x32, OAM_NO_FLIP, 536, 3, 0),
};

static const u16 sOamFrame_680d22[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-16, -16, OAM_DIMS_32x32, OAM_NO_FLIP, 24, 6, 0),
};

static const u16 sOamFrame_680d2a[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-32, -32, OAM_DIMS_64x64, OAM_NO_FLIP, 336, 8, 1),
};

static const u16 sOamFrame_680d32[OAM_DATA_SIZE(5)] = {
    5,
    OAM_ENTRY(0, 0, OAM_DIMS_64x64, OAM_NO_FLIP, 648, 7, 1),
    OAM_ENTRY(0, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 584, 7, 1),
    OAM_ENTRY(-40, -16, OAM_DIMS_64x64, OAM_NO_FLIP, 768, 7, 1),
    OAM_ENTRY(-64, -64, OAM_DIMS_64x64, OAM_NO_FLIP, 384, 7, 1),
    OAM_ENTRY(0, -64, OAM_DIMS_64x64, OAM_NO_FLIP, 392, 7, 1),
};

const struct FrameData sRestrictedLabDetachingBslOam_Side1[2] = {
    [0] = {
        .pFrame = sOamFrame_680aee,
        .timer = 255
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingBslOam_Side2[2] = {
    [0] = {
        .pFrame = sOamFrame_680b08,
        .timer = 255
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingLabOam_Detaching[2] = {
    [0] = {
        .pFrame = sOamFrame_680b1c,
        .timer = 255
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingBslOam_Below[2] = {
    [0] = {
        .pFrame = sOamFrame_680b24,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingLabOam_FallingBelow[2] = {
    [0] = {
        .pFrame = sOamFrame_680b2c,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingBslOam_FarFlashing[5] = {
    [0] = {
        .pFrame = sOamFrame_680b34,
        .timer = 2
    },
    [1] = {
        .pFrame = sOamFrame_680b3c,
        .timer = 2
    },
    [2] = {
        .pFrame = sOamFrame_680b44,
        .timer = 2
    },
    [3] = {
        .pFrame = sOamFrame_680b4c,
        .timer = 2
    },
    [4] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingBslLightOam[6] = {
    [0] = {
        .pFrame = sOamFrame_680bc4,
        .timer = 8
    },
    [1] = {
        .pFrame = sOamFrame_680bd4,
        .timer = 8
    },
    [2] = {
        .pFrame = sOamFrame_680bdc,
        .timer = 8
    },
    [3] = {
        .pFrame = sOamFrame_680be4,
        .timer = 8
    },
    [4] = {
        .pFrame = sOamFrame_680bec,
        .timer = 8
    },
    [5] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingDebrisOam_1[6] = {
    [0] = {
        .pFrame = sOamFrame_680b7c,
        .timer = 4
    },
    [1] = {
        .pFrame = sOamFrame_680b84,
        .timer = 4
    },
    [2] = {
        .pFrame = sOamFrame_680b8c,
        .timer = 4
    },
    [3] = {
        .pFrame = sOamFrame_680b94,
        .timer = 4
    },
    [4] = {
        .pFrame = sOamFrame_680b9c,
        .timer = 4
    },
    [5] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingDebrisOam_2[2] = {
    [0] = {
        .pFrame = sOamFrame_680b54,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingDebrisOam_3[2] = {
    [0] = {
        .pFrame = sOamFrame_680b5c,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingDebrisOam_4[2] = {
    [0] = {
        .pFrame = sOamFrame_680b64,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingDebrisOam_5[2] = {
    [0] = {
        .pFrame = sOamFrame_680b6c,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingDebrisOam_6[2] = {
    [0] = {
        .pFrame = sOamFrame_680b74,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingDebrisOam_7[2] = {
    [0] = {
        .pFrame = sOamFrame_680ba4,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingDebrisOam_8[2] = {
    [0] = {
        .pFrame = sOamFrame_680bac,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingDebrisOam_9[2] = {
    [0] = {
        .pFrame = sOamFrame_680bb4,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingDebrisOam_10[2] = {
    [0] = {
        .pFrame = sOamFrame_680bbc,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingDebrisOam_11[2] = {
    [0] = {
        .pFrame = sOamFrame_680bcc,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sBslExplodingExplosionOam[12] = {
    [0] = {
        .pFrame = sOamFrame_6808b4,
        .timer = 4
    },
    [1] = {
        .pFrame = sOamFrame_6808bc,
        .timer = 4
    },
    [2] = {
        .pFrame = sOamFrame_6808dc,
        .timer = 4
    },
    [3] = {
        .pFrame = sOamFrame_680914,
        .timer = 4
    },
    [4] = {
        .pFrame = sOamFrame_68095e,
        .timer = 4
    },
    [5] = {
        .pFrame = sOamFrame_6809ae,
        .timer = 4
    },
    [6] = {
        .pFrame = sOamFrame_680a04,
        .timer = 6
    },
    [7] = {
        .pFrame = sOamFrame_680a4e,
        .timer = 7
    },
    [8] = {
        .pFrame = sOamFrame_680a86,
        .timer = 8
    },
    [9] = {
        .pFrame = sOamFrame_680aa0,
        .timer = 9
    },
    [10] = {
        .pFrame = sOamFrame_680ab4,
        .timer = 10
    },
    [11] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingBslOam_Above[2] = {
    [0] = {
        .pFrame = sOamFrame_6808ac,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingExplosionOam_Small[7] = {
    [0] = {
        .pFrame = sOamFrame_680c92,
        .timer = 5
    },
    [1] = {
        .pFrame = sOamFrame_680c9a,
        .timer = 5
    },
    [2] = {
        .pFrame = sOamFrame_680ca2,
        .timer = 5
    },
    [3] = {
        .pFrame = sOamFrame_680caa,
        .timer = 5
    },
    [4] = {
        .pFrame = sOamFrame_680cb2,
        .timer = 5
    },
    [5] = {
        .pFrame = sOamFrame_680cba,
        .timer = 5
    },
    [6] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingSmokeParticleOam[5] = {
    [0] = {
        .pFrame = sOamFrame_680cc2,
        .timer = 4
    },
    [1] = {
        .pFrame = sOamFrame_680cca,
        .timer = 4
    },
    [2] = {
        .pFrame = sOamFrame_680cd2,
        .timer = 4
    },
    [3] = {
        .pFrame = sOamFrame_680cda,
        .timer = 4
    },
    [4] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingExplosionParticleOam[5] = {
    [0] = {
        .pFrame = sOamFrame_680ce2,
        .timer = 4
    },
    [1] = {
        .pFrame = sOamFrame_680cea,
        .timer = 4
    },
    [2] = {
        .pFrame = sOamFrame_680cf2,
        .timer = 4
    },
    [3] = {
        .pFrame = sOamFrame_680cfa,
        .timer = 4
    },
    [4] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingFlamesOam[5] = {
    [0] = {
        .pFrame = sOamFrame_680d02,
        .timer = 4
    },
    [1] = {
        .pFrame = sOamFrame_680d0a,
        .timer = 4
    },
    [2] = {
        .pFrame = sOamFrame_680d12,
        .timer = 4
    },
    [3] = {
        .pFrame = sOamFrame_680d1a,
        .timer = 4
    },
    [4] = FRAME_DATA_TERMINATOR
};

const struct FrameData sRestrictedLabDetachingLabOam_FallingAbove[2] = {
    [0] = {
        .pFrame = sOamFrame_680d22,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sBslExplodingBslOam_CloseUp[2] = {
    [0] = {
        .pFrame = sOamFrame_680d32,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sBslExplodingBslOam_Far[2] = {
    [0] = {
        .pFrame = sOamFrame_680d2a,
        .timer = 4
    },
    [1] = FRAME_DATA_TERMINATOR
};

const u16 sRestrictedLabDetachingExplosionFlashPal[16 * PAL_ROW] = INCBIN_U16("data/cutscene/restricted_lab_detaching/explosion_flash.pal");
const u16 sRestrictedLabDetachingObjPal[16 * PAL_ROW] = INCBIN_U16("data/cutscene/restricted_lab_detaching/object.pal");
const u16 sRestrictedLabDetachingBslLightsPal_1[16 * PAL_ROW] = INCBIN_U16("data/cutscene/restricted_lab_detaching/bsl_lights_1.pal");
const u16 sRestrictedLabDetachingBslLightsPal_2[16 * PAL_ROW] = INCBIN_U16("data/cutscene/restricted_lab_detaching/bsl_lights_2.pal");
const u16 sRestrictedLabDetachingBslLightsPal_3[16 * PAL_ROW] = INCBIN_U16("data/cutscene/restricted_lab_detaching/bsl_lights_3.pal");

const u32 sRestrictedLabDetachingExplosionFlashTilemap[418] = INCBIN_U32("data/cutscene/restricted_lab_detaching/explosion_flash.tm.lz");
const u32 sRestrictedLabDetachingSpaceTilemap[318] = INCBIN_U32("data/cutscene/restricted_lab_detaching/space.tm.lz");

const u16 sRestrictedLabDetachingBgPal[16 * PAL_ROW] = INCBIN_U16("data/cutscene/restricted_lab_detaching/background.pal");

const u8 sMiscCutsceneOamXFlipOffsets[3][4] = {
    [0] = {
        1, 2, 4, 8
    },
    [1] = {
        2, 4, 4, 8
    },
    [2] = {
        1, 1, 2, 4
    }
};

const u32 sBslExplodingLightBeamsThroughCracksTilemap[277] = INCBIN_U32("data/cutscene/bsl_exploding/light_beams_through_cracks.tm.lz");
const u32 sBslExplodingBslCloseUpSpaceTilemap[236] = INCBIN_U32("data/cutscene/bsl_exploding/bsl_close_up_space.tm.lz");
