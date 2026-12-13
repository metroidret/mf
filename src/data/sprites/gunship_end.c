#include "data/sprites/gunship_end.h"
#include "macros.h"

static const s16 sGunshipEnd_Unused_39aa34[81] = {
    0, 1, 0, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 1, 0, 1, 1,
    1, 1, 0, 1, 0, 1, 0, 1,
    0, 1, 0, 1, 0, 0, 1, 0,
    0, 0, 1, 0, 0, 0, 0, 0,
    0, -1, 0, 0, -1, 0, -1, 0,
    -1, 0, -1, 0, -1, 0, -1, -1,
    -1, -1, 0, -1, 0, -1, 0, -1,
    0, -1, 0, -1, 0, 0, -1, 0,
    0, -1, 0, 0, 0, 0, 0, 0,
    SHORT_MAX
};

static const s16 sGunshipEnd_Unused_39aad6[5] = {
    4, 0, -4, 0, SHORT_MAX
};

const s16 sGunshipEnd_WaitingToEnter_YVelocity[65] = {
    0, 0, 0, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 1, 0, 0, 1,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, -1, 0, -1, 0,
    -1, 0, -1, 0, -1, 0, 0, -1,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    SHORT_MAX
};

static const s16 sGunshipEnd_Unused_39ab62[49] = {
    0, 1, 0, 0, 1, 0, 1, 0,
    0, 1, 0, 1, 0, 0, 1, 0,
    0, 0, 1, 0, 0, 0, 0, 0,
    0, -1, 0, 0, -1, 0, -1, 0,
    0, -1, 0, -1, 0, 0, -1, 0,
    0, -1, 0, 0, 0, 0, 0, 0,
    SHORT_MAX
};

const s16 sGunshipEnd_VerticalHoverOffset[96] = {
    0, -1, 0, 0, -1, 0, -1, 0,
    -1, 0, -1, 0, -1, 0, -1, -1,
    -1, -1, 0, -1, 0, -1, 0, -1,
    0, -1, 0, -1, 0, 0, -1, 0,
    0, 1, 0, 0, 1, 0, 1, 0,
    1, 0, 1, 0, 1, 0, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1,
    2, 2, 2, 2, 2, 2, 2, 2,
    1, 1, 1, 1, 1, 1, 1, 1,
    0, 1, 0, 1, 0, 0, 1, 0,
    0, 0, 1, 0, 0, 1, 0, 0,
    1, 0, 0, 1, 0, 0, 0, SHORT_MAX
};

const u8 sGunshipEnd_Rotation[12] = {
    1, 1, 2, 2, 3, 3, 4, 4, 4, 4, 4, 4
};

const u16 sGunshipEnd_ApproachScaling[32] = {
    Q_8_8(0.5625f), Q_8_8(0.578125f), Q_8_8(0.59375f), Q_8_8(0.60546875f),
    Q_8_8(0.625f),  Q_8_8(0.640625f), Q_8_8(0.65625f), Q_8_8(0.66796875f),
    Q_8_8(0.6875f), Q_8_8(0.703125f), Q_8_8(0.71875f), Q_8_8(0.73046875f),
    Q_8_8(0.75f),   Q_8_8(0.765625f), Q_8_8(0.78125f), Q_8_8(0.79296875f),
    Q_8_8(0.8125f), Q_8_8(0.828125f), Q_8_8(0.84375f), Q_8_8(0.85546875f),
    Q_8_8(0.875f),  Q_8_8(0.890625f), Q_8_8(0.90625f), Q_8_8(0.91796875f),
    Q_8_8(0.9375f), Q_8_8(0.953125f), Q_8_8(0.96875f), Q_8_8(0.98046875f),
    Q_8_8(1.f),     Q_8_8(1.f),       Q_8_8(1.f),      Q_8_8(1.f)
};

const u16 sGunshipEnd_TakeoffScaling[68] = {
    Q_8_8(1.f),         Q_8_8(1.015625f),   Q_8_8(1.03125f),    Q_8_8(1.04296875f),
    Q_8_8(1.0625f),     Q_8_8(1.078125f),   Q_8_8(1.09375f),    Q_8_8(1.10546875f),
    Q_8_8(1.125f),      Q_8_8(1.140625f),   Q_8_8(1.15625f),    Q_8_8(1.16796875f),
    Q_8_8(1.1875f),     Q_8_8(1.203125f),   Q_8_8(1.21875f),    Q_8_8(1.23046875f),
    Q_8_8(1.25f),       Q_8_8(1.265625f),   Q_8_8(1.28125f),    Q_8_8(1.29296875f),
    Q_8_8(1.3125f),     Q_8_8(1.328125f),   Q_8_8(1.34375f),    Q_8_8(1.35546875f),
    Q_8_8(1.375f),      Q_8_8(1.390625f),   Q_8_8(1.40625f),    Q_8_8(1.41796875f),
    Q_8_8(1.4375f),     Q_8_8(1.453125f),   Q_8_8(1.46875f),    Q_8_8(1.48046875f),
    Q_8_8(1.5f),        Q_8_8(1.515625f),   Q_8_8(1.53125f),    Q_8_8(1.54296875f),
    Q_8_8(1.5625f),     Q_8_8(1.578125f),   Q_8_8(1.59375f),    Q_8_8(1.60546875f),
    Q_8_8(1.625f),      Q_8_8(1.640625f),   Q_8_8(1.65625f),    Q_8_8(1.66796875f),
    Q_8_8(1.6875f),     Q_8_8(1.703125f),   Q_8_8(1.71875f),    Q_8_8(1.73046875f),
    Q_8_8(1.75f),       Q_8_8(1.765625f),   Q_8_8(1.78125f),    Q_8_8(1.79296875f),
    Q_8_8(1.8125f),     Q_8_8(1.828125f),   Q_8_8(1.84375f),    Q_8_8(1.85546875f),
    Q_8_8(1.875f),      Q_8_8(1.890625f),   Q_8_8(1.90625f),    Q_8_8(1.91796875f),
    Q_8_8(1.91796875f), Q_8_8(1.91796875f), Q_8_8(1.91796875f), Q_8_8(1.91796875f),
    Q_8_8(1.91796875f), Q_8_8(1.91796875f), Q_8_8(1.91796875f), Q_8_8(1.91796875f),
};

const u32 sGunshipEndGfx[7 * 512] = INCBIN_U32("data/sprites/gunship_end.gfx");
const u16 sGunshipEndPal[7 * 16] = INCBIN_U16("data/sprites/gunship_end.pal");

static const u16 sGunshipEnd_Unused_39e638[OAM_DATA_SIZE(13)] = {
    13,
    OAM_ENTRY(-32, -36, OAM_DIMS_64x64, OAM_NO_FLIP, 0x248, 8, 0),
    OAM_ENTRY(-96, -36, OAM_DIMS_64x64, OAM_NO_FLIP, 0x240, 8, 0),
    OAM_ENTRY(-88, 28, OAM_DIMS_32x32, OAM_NO_FLIP, 0x341, 8, 0),
    OAM_ENTRY(32, -36, OAM_DIMS_64x64, OAM_X_FLIP, 0x240, 8, 0),
    OAM_ENTRY(56, 28, OAM_DIMS_32x32, OAM_X_FLIP, 0x341, 8, 0),
    OAM_ENTRY(-32, 7, OAM_DIMS_32x32, OAM_NO_FLIP, 0x368, 9, 0),
    OAM_ENTRY(-48, 7, OAM_DIMS_16x16, OAM_NO_FLIP, 0x366, 9, 0),
    OAM_ENTRY(-48, 23, OAM_DIMS_16x16, OAM_NO_FLIP, 0x3a6, 9, 0),
    OAM_ENTRY(-16, 39, OAM_DIMS_16x16, OAM_NO_FLIP, 0x386, 9, 0),
    OAM_ENTRY(0, 7, OAM_DIMS_32x32, OAM_X_FLIP, 0x368, 9, 0),
    OAM_ENTRY(32, 7, OAM_DIMS_16x16, OAM_X_FLIP, 0x366, 9, 0),
    OAM_ENTRY(32, 23, OAM_DIMS_16x16, OAM_X_FLIP, 0x3a6, 9, 0),
    OAM_ENTRY(0, 39, OAM_DIMS_16x16, OAM_X_FLIP, 0x386, 9, 0),
};

static const u16 sGunshipEndOam_WaitingForSamus_Frame0[OAM_DATA_SIZE(12)] = {
    12,
    OAM_ENTRY(-32, -55, OAM_DIMS_64x64, OAM_NO_FLIP, 0x208, 8, 0),
    OAM_ENTRY(-16, 9, OAM_DIMS_32x32, OAM_NO_FLIP, 0x39c, 8, 0),
    OAM_ENTRY(-24, 9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(16, 9, OAM_DIMS_8x8, OAM_X_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(-96, -55, OAM_DIMS_64x64, OAM_NO_FLIP, 0x200, 8, 0),
    OAM_ENTRY(-88, -7, OAM_DIMS_32x32, OAM_NO_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(-88, 25, OAM_DIMS_32x32, OAM_NO_FLIP, 0x341, 8, 0),
    OAM_ENTRY(-56, 9, OAM_DIMS_32x32, OAM_NO_FLIP, 0x398, 8, 0),
    OAM_ENTRY(32, -55, OAM_DIMS_64x64, OAM_X_FLIP, 0x200, 8, 0),
    OAM_ENTRY(56, -7, OAM_DIMS_32x32, OAM_X_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(56, 25, OAM_DIMS_32x32, OAM_X_FLIP, 0x341, 8, 0),
    OAM_ENTRY(24, 9, OAM_DIMS_32x32, OAM_X_FLIP, 0x398, 8, 0),
};

static const u16 sGunshipEndOam_WaitingForSamus_Frame1[OAM_DATA_SIZE(12)] = {
    12,
    OAM_ENTRY(-32, -54, OAM_DIMS_64x64, OAM_NO_FLIP, 0x208, 8, 0),
    OAM_ENTRY(-16, 10, OAM_DIMS_32x32, OAM_NO_FLIP, 0x39c, 8, 0),
    OAM_ENTRY(-24, 10, OAM_DIMS_8x8, OAM_NO_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(16, 10, OAM_DIMS_8x8, OAM_X_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(-96, -54, OAM_DIMS_64x64, OAM_NO_FLIP, 0x200, 8, 0),
    OAM_ENTRY(-88, -6, OAM_DIMS_32x32, OAM_NO_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(-88, 26, OAM_DIMS_32x32, OAM_NO_FLIP, 0x341, 8, 0),
    OAM_ENTRY(-56, 10, OAM_DIMS_32x32, OAM_NO_FLIP, 0x398, 8, 0),
    OAM_ENTRY(32, -54, OAM_DIMS_64x64, OAM_X_FLIP, 0x200, 8, 0),
    OAM_ENTRY(56, -6, OAM_DIMS_32x32, OAM_X_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(56, 26, OAM_DIMS_32x32, OAM_X_FLIP, 0x341, 8, 0),
    OAM_ENTRY(24, 10, OAM_DIMS_32x32, OAM_X_FLIP, 0x398, 8, 0),
};

static const u16 sGunshipEndOam_WaitingForSamus_Frame2[OAM_DATA_SIZE(12)] = {
    12,
    OAM_ENTRY(-32, -53, OAM_DIMS_64x64, OAM_NO_FLIP, 0x208, 8, 0),
    OAM_ENTRY(-16, 11, OAM_DIMS_32x32, OAM_NO_FLIP, 0x39c, 8, 0),
    OAM_ENTRY(-24, 11, OAM_DIMS_8x8, OAM_NO_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(16, 11, OAM_DIMS_8x8, OAM_X_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(-96, -53, OAM_DIMS_64x64, OAM_NO_FLIP, 0x200, 8, 0),
    OAM_ENTRY(-88, -5, OAM_DIMS_32x32, OAM_NO_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(-88, 27, OAM_DIMS_32x32, OAM_NO_FLIP, 0x341, 8, 0),
    OAM_ENTRY(-56, 11, OAM_DIMS_32x32, OAM_NO_FLIP, 0x398, 8, 0),
    OAM_ENTRY(32, -53, OAM_DIMS_64x64, OAM_X_FLIP, 0x200, 8, 0),
    OAM_ENTRY(56, -5, OAM_DIMS_32x32, OAM_X_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(56, 27, OAM_DIMS_32x32, OAM_X_FLIP, 0x341, 8, 0),
    OAM_ENTRY(24, 11, OAM_DIMS_32x32, OAM_X_FLIP, 0x398, 8, 0),
};

static const u16 sGunshipEndOam_WaitingForSamus_Frame3[OAM_DATA_SIZE(12)] = {
    12,
    OAM_ENTRY(-32, -52, OAM_DIMS_64x64, OAM_NO_FLIP, 0x208, 8, 0),
    OAM_ENTRY(-16, 12, OAM_DIMS_32x32, OAM_NO_FLIP, 0x39c, 8, 0),
    OAM_ENTRY(-24, 12, OAM_DIMS_8x8, OAM_NO_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(16, 12, OAM_DIMS_8x8, OAM_X_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(-96, -52, OAM_DIMS_64x64, OAM_NO_FLIP, 0x200, 8, 0),
    OAM_ENTRY(-88, -4, OAM_DIMS_32x32, OAM_NO_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(-88, 28, OAM_DIMS_32x32, OAM_NO_FLIP, 0x341, 8, 0),
    OAM_ENTRY(-56, 12, OAM_DIMS_32x32, OAM_NO_FLIP, 0x398, 8, 0),
    OAM_ENTRY(32, -52, OAM_DIMS_64x64, OAM_X_FLIP, 0x200, 8, 0),
    OAM_ENTRY(56, -4, OAM_DIMS_32x32, OAM_X_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(56, 28, OAM_DIMS_32x32, OAM_X_FLIP, 0x341, 8, 0),
    OAM_ENTRY(24, 12, OAM_DIMS_32x32, OAM_X_FLIP, 0x398, 8, 0),
};

static const u16 sGunshipEndOam_Unused_39e7b0[OAM_DATA_SIZE(18)] = {
    18,
    OAM_ENTRY(-32, -52, OAM_DIMS_64x64, OAM_NO_FLIP, 0x208, 8, 0),
    OAM_ENTRY(-16, 12, OAM_DIMS_32x32, OAM_NO_FLIP, 0x39c, 8, 0),
    OAM_ENTRY(-24, 12, OAM_DIMS_8x8, OAM_NO_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(16, 12, OAM_DIMS_8x8, OAM_X_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(-96, -52, OAM_DIMS_64x64, OAM_NO_FLIP, 0x200, 8, 0),
    OAM_ENTRY(-88, -4, OAM_DIMS_32x32, OAM_NO_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(-88, 28, OAM_DIMS_32x32, OAM_NO_FLIP, 0x341, 8, 0),
    OAM_ENTRY(-56, 12, OAM_DIMS_32x32, OAM_NO_FLIP, 0x398, 8, 0),
    OAM_ENTRY(32, -52, OAM_DIMS_64x64, OAM_X_FLIP, 0x200, 8, 0),
    OAM_ENTRY(56, -4, OAM_DIMS_32x32, OAM_X_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(56, 28, OAM_DIMS_32x32, OAM_X_FLIP, 0x341, 8, 0),
    OAM_ENTRY(24, 12, OAM_DIMS_32x32, OAM_X_FLIP, 0x398, 8, 0),
    OAM_ENTRY(-56, 7, OAM_DIMS_32x32, OAM_NO_FLIP, 0x391, 9, 0),
    OAM_ENTRY(-32, 7, OAM_DIMS_32x32, OAM_NO_FLIP, 0x394, 9, 0),
    OAM_ENTRY(-16, 39, OAM_DIMS_16x16, OAM_NO_FLIP, 0x386, 9, 0),
    OAM_ENTRY(24, 7, OAM_DIMS_32x32, OAM_X_FLIP, 0x391, 9, 0),
    OAM_ENTRY(0, 7, OAM_DIMS_32x32, OAM_X_FLIP, 0x394, 9, 0),
    OAM_ENTRY(0, 39, OAM_DIMS_16x16, OAM_X_FLIP, 0x386, 9, 0),
};

static const u16 sGunshipEndOam_Unused_39e81e[OAM_DATA_SIZE(18)] = {
    18,
    OAM_ENTRY(-32, -51, OAM_DIMS_64x64, OAM_NO_FLIP, 0x208, 8, 0),
    OAM_ENTRY(-16, 13, OAM_DIMS_32x32, OAM_NO_FLIP, 0x39c, 8, 0),
    OAM_ENTRY(-24, 13, OAM_DIMS_8x8, OAM_NO_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(16, 13, OAM_DIMS_8x8, OAM_X_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(-96, -51, OAM_DIMS_64x64, OAM_NO_FLIP, 0x200, 8, 0),
    OAM_ENTRY(-88, -3, OAM_DIMS_32x32, OAM_NO_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(-88, 29, OAM_DIMS_32x32, OAM_NO_FLIP, 0x341, 8, 0),
    OAM_ENTRY(-56, 13, OAM_DIMS_32x32, OAM_NO_FLIP, 0x398, 8, 0),
    OAM_ENTRY(32, -51, OAM_DIMS_64x64, OAM_X_FLIP, 0x200, 8, 0),
    OAM_ENTRY(56, -3, OAM_DIMS_32x32, OAM_X_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(56, 29, OAM_DIMS_32x32, OAM_X_FLIP, 0x341, 8, 0),
    OAM_ENTRY(24, 13, OAM_DIMS_32x32, OAM_X_FLIP, 0x398, 8, 0),
    OAM_ENTRY(-56, 6, OAM_DIMS_32x32, OAM_NO_FLIP, 0x391, 9, 0),
    OAM_ENTRY(-32, 6, OAM_DIMS_32x32, OAM_NO_FLIP, 0x394, 9, 0),
    OAM_ENTRY(-16, 38, OAM_DIMS_16x16, OAM_NO_FLIP, 0x386, 9, 0),
    OAM_ENTRY(24, 6, OAM_DIMS_32x32, OAM_X_FLIP, 0x391, 9, 0),
    OAM_ENTRY(0, 6, OAM_DIMS_32x32, OAM_X_FLIP, 0x394, 9, 0),
    OAM_ENTRY(0, 38, OAM_DIMS_16x16, OAM_X_FLIP, 0x386, 9, 0),
};

static const u16 sGunshipEndOam_Unused_39e88c[OAM_DATA_SIZE(18)] = {
    18,
    OAM_ENTRY(-32, -50, OAM_DIMS_64x64, OAM_NO_FLIP, 0x208, 8, 0),
    OAM_ENTRY(-16, 14, OAM_DIMS_32x32, OAM_NO_FLIP, 0x39c, 8, 0),
    OAM_ENTRY(-24, 14, OAM_DIMS_8x8, OAM_NO_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(16, 14, OAM_DIMS_8x8, OAM_X_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(-96, -50, OAM_DIMS_64x64, OAM_NO_FLIP, 0x200, 8, 0),
    OAM_ENTRY(-88, -2, OAM_DIMS_32x32, OAM_NO_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(-88, 30, OAM_DIMS_32x32, OAM_NO_FLIP, 0x341, 8, 0),
    OAM_ENTRY(-56, 14, OAM_DIMS_32x32, OAM_NO_FLIP, 0x398, 8, 0),
    OAM_ENTRY(32, -50, OAM_DIMS_64x64, OAM_X_FLIP, 0x200, 8, 0),
    OAM_ENTRY(56, -2, OAM_DIMS_32x32, OAM_X_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(56, 30, OAM_DIMS_32x32, OAM_X_FLIP, 0x341, 8, 0),
    OAM_ENTRY(24, 14, OAM_DIMS_32x32, OAM_X_FLIP, 0x398, 8, 0),
    OAM_ENTRY(-56, 5, OAM_DIMS_32x32, OAM_NO_FLIP, 0x391, 9, 0),
    OAM_ENTRY(-32, 5, OAM_DIMS_32x32, OAM_NO_FLIP, 0x394, 9, 0),
    OAM_ENTRY(-16, 37, OAM_DIMS_16x16, OAM_NO_FLIP, 0x386, 9, 0),
    OAM_ENTRY(24, 5, OAM_DIMS_32x32, OAM_X_FLIP, 0x391, 9, 0),
    OAM_ENTRY(0, 5, OAM_DIMS_32x32, OAM_X_FLIP, 0x394, 9, 0),
    OAM_ENTRY(0, 37, OAM_DIMS_16x16, OAM_X_FLIP, 0x386, 9, 0),
};

static const u16 sGunshipEndOam_Unused_39e8fa[OAM_DATA_SIZE(18)] = {
    18,
    OAM_ENTRY(-32, -49, OAM_DIMS_64x64, OAM_NO_FLIP, 0x208, 8, 0),
    OAM_ENTRY(-16, 15, OAM_DIMS_32x32, OAM_NO_FLIP, 0x39c, 8, 0),
    OAM_ENTRY(-24, 15, OAM_DIMS_8x8, OAM_NO_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(16, 15, OAM_DIMS_8x8, OAM_X_FLIP, 0x3a0, 8, 0),
    OAM_ENTRY(-96, -49, OAM_DIMS_64x64, OAM_NO_FLIP, 0x200, 8, 0),
    OAM_ENTRY(-88, -1, OAM_DIMS_32x32, OAM_NO_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(-88, 31, OAM_DIMS_32x32, OAM_NO_FLIP, 0x341, 8, 0),
    OAM_ENTRY(-56, 15, OAM_DIMS_32x32, OAM_NO_FLIP, 0x398, 8, 0),
    OAM_ENTRY(32, -49, OAM_DIMS_64x64, OAM_X_FLIP, 0x200, 8, 0),
    OAM_ENTRY(56, -1, OAM_DIMS_32x32, OAM_X_FLIP, 0x2c1, 8, 0),
    OAM_ENTRY(56, 31, OAM_DIMS_32x32, OAM_X_FLIP, 0x341, 8, 0),
    OAM_ENTRY(24, 15, OAM_DIMS_32x32, OAM_X_FLIP, 0x398, 8, 0),
    OAM_ENTRY(-56, 4, OAM_DIMS_32x32, OAM_NO_FLIP, 0x391, 9, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_32x32, OAM_NO_FLIP, 0x394, 9, 0),
    OAM_ENTRY(-16, 36, OAM_DIMS_16x16, OAM_NO_FLIP, 0x386, 9, 0),
    OAM_ENTRY(24, 4, OAM_DIMS_32x32, OAM_X_FLIP, 0x391, 9, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_32x32, OAM_X_FLIP, 0x394, 9, 0),
    OAM_ENTRY(0, 36, OAM_DIMS_16x16, OAM_X_FLIP, 0x386, 9, 0),
};

static const u16 sGunshipEndBeamOam_Idle_Frame0[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-16, -4, OAM_DIMS_32x8, OAM_NO_FLIP, 0x3cb, 10, 0),
};

static const u16 sGunshipEndBeamOam_Idle_Frame1[OAM_DATA_SIZE(2)] = {
    2,
    OAM_ENTRY(-15, -4, OAM_DIMS_16x8, OAM_NO_FLIP, 0x3cb, 10, 0),
    OAM_ENTRY(-1, -4, OAM_DIMS_16x8, OAM_NO_FLIP, 0x3cd, 10, 0),
};

static const u16 sGunshipEndBeamOam_Idle_Frame2[OAM_DATA_SIZE(2)] = {
    2,
    OAM_ENTRY(-14, -4, OAM_DIMS_16x8, OAM_NO_FLIP, 0x3cb, 10, 0),
    OAM_ENTRY(-2, -4, OAM_DIMS_16x8, OAM_NO_FLIP, 0x3cd, 10, 0),
};

static const u16 sGunshipEndOam_Unused_39e98c[OAM_DATA_SIZE(8)] = {
    8,
    OAM_ENTRY(-32, -25, OAM_DIMS_32x16, OAM_Y_FLIP, 0x391, 8, 0),
    OAM_ENTRY(-32, -41, OAM_DIMS_32x16, OAM_Y_FLIP, 0x39c, 8, 0),
    OAM_ENTRY(0, -25, OAM_DIMS_32x16, OAM_XY_FLIP, 0x391, 8, 0),
    OAM_ENTRY(0, -41, OAM_DIMS_32x16, OAM_XY_FLIP, 0x39c, 8, 0),
    OAM_ENTRY(-32, 13, OAM_DIMS_32x16, OAM_NO_FLIP, 0x391, 8, 0),
    OAM_ENTRY(-32, 29, OAM_DIMS_32x16, OAM_NO_FLIP, 0x39c, 8, 0),
    OAM_ENTRY(0, 13, OAM_DIMS_32x16, OAM_X_FLIP, 0x391, 8, 0),
    OAM_ENTRY(0, 29, OAM_DIMS_32x16, OAM_X_FLIP, 0x39c, 8, 0),
};

static const u16 sGunshipEndOam_Unused_39e9be[OAM_DATA_SIZE(8)] = {
    8,
    OAM_ENTRY(-24, -37, OAM_DIMS_32x16, OAM_NO_FLIP, 0x395, 8, 0),
    OAM_ENTRY(8, -37, OAM_DIMS_16x16, OAM_X_FLIP, 0x395, 8, 0),
    OAM_ENTRY(-24, -21, OAM_DIMS_32x16, OAM_NO_FLIP, 0x3cb, 8, 0),
    OAM_ENTRY(8, -21, OAM_DIMS_16x16, OAM_X_FLIP, 0x3cb, 8, 0),
    OAM_ENTRY(-24, 19, OAM_DIMS_32x16, OAM_Y_FLIP, 0x395, 8, 0),
    OAM_ENTRY(8, 19, OAM_DIMS_16x16, OAM_XY_FLIP, 0x395, 8, 0),
    OAM_ENTRY(-24, 3, OAM_DIMS_32x16, OAM_Y_FLIP, 0x3cb, 8, 0),
    OAM_ENTRY(8, 3, OAM_DIMS_16x16, OAM_XY_FLIP, 0x3cb, 8, 0),
};

static const u16 sGunshipEndOam_Unused_39e9f0[OAM_DATA_SIZE(1)] = {
    1,
    OAM_ENTRY(-4, -4, OAM_DIMS_8x8, OAM_NO_FLIP, 0x2a0, 8, 0),
};

static const u16 sGunshipEndOam_StartingEngine1_Frame0[OAM_DATA_SIZE(9)] = {
    9,
    OAM_ENTRY(-32, -36, OAM_DIMS_32x32, OAM_NO_FLIP, 0x210, 8, 0),
    OAM_ENTRY(0, -36, OAM_DIMS_32x32, OAM_NO_FLIP, 0x214, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_64x64, OAM_NO_FLIP, 0x290, 8, 0),
    OAM_ENTRY(-96, -36, OAM_DIMS_64x64, OAM_NO_FLIP, 0x240, 8, 0),
    OAM_ENTRY(-88, 28, OAM_DIMS_32x32, OAM_NO_FLIP, 0x341, 8, 0),
    OAM_ENTRY(32, -36, OAM_DIMS_64x64, OAM_X_FLIP, 0x240, 8, 0),
    OAM_ENTRY(56, 28, OAM_DIMS_32x32, OAM_X_FLIP, 0x341, 8, 0),
    OAM_ENTRY(-48, 23, OAM_DIMS_16x16, OAM_NO_FLIP, 0x3d2, 9, 0),
    OAM_ENTRY(32, 23, OAM_DIMS_16x16, OAM_X_FLIP, 0x3d2, 9, 0),
};

static const u16 sGunshipEndOam_StartingEngine1_Frame1[OAM_DATA_SIZE(9)] = {
    9,
    OAM_ENTRY(-32, -44, OAM_DIMS_32x32, OAM_NO_FLIP, 0x218, 8, 0),
    OAM_ENTRY(0, -44, OAM_DIMS_32x32, OAM_NO_FLIP, 0x21c, 8, 0),
    OAM_ENTRY(-32, -12, OAM_DIMS_64x64, OAM_NO_FLIP, 0x298, 8, 0),
    OAM_ENTRY(-96, -36, OAM_DIMS_64x64, OAM_NO_FLIP, 0x240, 8, 0),
    OAM_ENTRY(-88, 28, OAM_DIMS_32x32, OAM_NO_FLIP, 0x341, 8, 0),
    OAM_ENTRY(32, -36, OAM_DIMS_64x64, OAM_X_FLIP, 0x240, 8, 0),
    OAM_ENTRY(56, 28, OAM_DIMS_32x32, OAM_X_FLIP, 0x341, 8, 0),
    OAM_ENTRY(-48, 23, OAM_DIMS_16x16, OAM_NO_FLIP, 0x3d2, 9, 0),
    OAM_ENTRY(32, 23, OAM_DIMS_16x16, OAM_X_FLIP, 0x3d2, 9, 0),
};

static const u16 sGunshipEndBottomOam_Idle_Frame0[OAM_DATA_SIZE(6)] = {
    6,
    OAM_ENTRY(-56, 10, OAM_DIMS_32x32, OAM_NO_FLIP, 0x391, 9, 0),
    OAM_ENTRY(-32, 10, OAM_DIMS_32x32, OAM_NO_FLIP, 0x394, 9, 0),
    OAM_ENTRY(-16, 42, OAM_DIMS_16x16, OAM_NO_FLIP, 0x386, 9, 0),
    OAM_ENTRY(24, 10, OAM_DIMS_32x32, OAM_X_FLIP, 0x391, 9, 0),
    OAM_ENTRY(0, 10, OAM_DIMS_32x32, OAM_X_FLIP, 0x394, 9, 0),
    OAM_ENTRY(0, 42, OAM_DIMS_16x16, OAM_X_FLIP, 0x386, 9, 0),
};

static const u16 sGunshipEndBottomOam_Idle_Frame1[OAM_DATA_SIZE(6)] = {
    6,
    OAM_ENTRY(-56, 9, OAM_DIMS_32x32, OAM_NO_FLIP, 0x391, 9, 0),
    OAM_ENTRY(-32, 9, OAM_DIMS_32x32, OAM_NO_FLIP, 0x394, 9, 0),
    OAM_ENTRY(-16, 41, OAM_DIMS_16x16, OAM_NO_FLIP, 0x386, 9, 0),
    OAM_ENTRY(24, 9, OAM_DIMS_32x32, OAM_X_FLIP, 0x391, 9, 0),
    OAM_ENTRY(0, 9, OAM_DIMS_32x32, OAM_X_FLIP, 0x394, 9, 0),
    OAM_ENTRY(0, 41, OAM_DIMS_16x16, OAM_X_FLIP, 0x386, 9, 0),
};

static const u16 sGunshipEndBottomOam_Idle_Frame2[OAM_DATA_SIZE(6)] = {
    6,
    OAM_ENTRY(-56, 8, OAM_DIMS_32x32, OAM_NO_FLIP, 0x391, 9, 0),
    OAM_ENTRY(-32, 8, OAM_DIMS_32x32, OAM_NO_FLIP, 0x394, 9, 0),
    OAM_ENTRY(-16, 40, OAM_DIMS_16x16, OAM_NO_FLIP, 0x386, 9, 0),
    OAM_ENTRY(24, 8, OAM_DIMS_32x32, OAM_X_FLIP, 0x391, 9, 0),
    OAM_ENTRY(0, 8, OAM_DIMS_32x32, OAM_X_FLIP, 0x394, 9, 0),
    OAM_ENTRY(0, 40, OAM_DIMS_16x16, OAM_X_FLIP, 0x386, 9, 0),
};

static const u16 sGunshipEndBottomOam_Idle_Frame3[OAM_DATA_SIZE(6)] = {
    6,
    OAM_ENTRY(-56, 7, OAM_DIMS_32x32, OAM_NO_FLIP, 0x391, 9, 0),
    OAM_ENTRY(-32, 7, OAM_DIMS_32x32, OAM_NO_FLIP, 0x394, 9, 0),
    OAM_ENTRY(-16, 39, OAM_DIMS_16x16, OAM_NO_FLIP, 0x386, 9, 0),
    OAM_ENTRY(24, 7, OAM_DIMS_32x32, OAM_X_FLIP, 0x391, 9, 0),
    OAM_ENTRY(0, 7, OAM_DIMS_32x32, OAM_X_FLIP, 0x394, 9, 0),
    OAM_ENTRY(0, 39, OAM_DIMS_16x16, OAM_X_FLIP, 0x386, 9, 0),
};

static const u16 sGunshipEndOam_Waiting_Frame0[OAM_DATA_SIZE(9)] = {
    9,
    OAM_ENTRY(-32, -36, OAM_DIMS_32x32, OAM_NO_FLIP, 0x248, 8, 0),
    OAM_ENTRY(0, -36, OAM_DIMS_32x32, OAM_NO_FLIP, 0x24c, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_64x64, OAM_NO_FLIP, 0x2c8, 8, 0),
    OAM_ENTRY(-48, 28, OAM_DIMS_16x16, OAM_NO_FLIP, 0x346, 8, 0),
    OAM_ENTRY(32, 28, OAM_DIMS_16x16, OAM_X_FLIP, 0x346, 8, 0),
    OAM_ENTRY(-96, -36, OAM_DIMS_64x64, OAM_NO_FLIP, 0x240, 8, 0),
    OAM_ENTRY(-88, 28, OAM_DIMS_32x32, OAM_NO_FLIP, 0x341, 8, 0),
    OAM_ENTRY(32, -36, OAM_DIMS_64x64, OAM_X_FLIP, 0x240, 8, 0),
    OAM_ENTRY(56, 28, OAM_DIMS_32x32, OAM_X_FLIP, 0x341, 8, 0),
};

const struct FrameData sGunshipEndOam_Unused_39eb38[2] = {
    [0] = {
        .pFrame = sGunshipEnd_Unused_39e638,
        .timer = UCHAR_MAX
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sGunshipEndOam_WaitingForSamus[7] = {
    [0] = {
        .pFrame = sGunshipEndOam_WaitingForSamus_Frame3,
        .timer = 16
    },
    [1] = {
        .pFrame = sGunshipEndOam_WaitingForSamus_Frame2,
        .timer = 16
    },
    [2] = {
        .pFrame = sGunshipEndOam_WaitingForSamus_Frame1,
        .timer = 16
    },
    [3] = {
        .pFrame = sGunshipEndOam_WaitingForSamus_Frame0,
        .timer = 16
    },
    [4] = {
        .pFrame = sGunshipEndOam_WaitingForSamus_Frame1,
        .timer = 16
    },
    [5] = {
        .pFrame = sGunshipEndOam_WaitingForSamus_Frame2,
        .timer = 16
    },
    [6] = FRAME_DATA_TERMINATOR
};

const struct FrameData sGunshipEndOam_Unused_39eb80[7] = {
    [0] = {
        .pFrame = sGunshipEndOam_Unused_39e7b0,
        .timer = 12
    },
    [1] = {
        .pFrame = sGunshipEndOam_Unused_39e81e,
        .timer = 12
    },
    [2] = {
        .pFrame = sGunshipEndOam_Unused_39e88c,
        .timer = 12
    },
    [3] = {
        .pFrame = sGunshipEndOam_Unused_39e8fa,
        .timer = 12
    },
    [4] = {
        .pFrame = sGunshipEndOam_Unused_39e88c,
        .timer = 12
    },
    [5] = {
        .pFrame = sGunshipEndOam_Unused_39e81e,
        .timer = 12
    },
    [6] = FRAME_DATA_TERMINATOR
};

const struct FrameData sGunshipEndBeamOam_Idle[5] = {
    [0] = {
        .pFrame = sGunshipEndBeamOam_Idle_Frame0,
        .timer = 3
    },
    [1] = {
        .pFrame = sGunshipEndBeamOam_Idle_Frame1,
        .timer = 3
    },
    [2] = {
        .pFrame = sGunshipEndBeamOam_Idle_Frame2,
        .timer = 3
    },
    [3] = {
        .pFrame = sGunshipEndBeamOam_Idle_Frame1,
        .timer = 3
    },
    [4] = FRAME_DATA_TERMINATOR
};

const struct FrameData sGunshipEndOam_Unused_39ebe0[5] = {
    [0] = {
        .pFrame = sGunshipEndOam_Unused_39e98c,
        .timer = 2
    },
    [1] = {
        .pFrame = sGunshipEndOam_Unused_39e9f0,
        .timer = 1
    },
    [2] = {
        .pFrame = sGunshipEndOam_Unused_39e9be,
        .timer = 2
    },
    [3] = {
        .pFrame = sGunshipEndOam_Unused_39e9f0,
        .timer = 3
    },
    [4] = FRAME_DATA_TERMINATOR
};

const struct FrameData sGunshipEndOam_StartingEngine2_A[5] = {
    [0] = {
        .pFrame = sGunshipEndOam_StartingEngine1_Frame0,
        .timer = 2
    },
    [1] = {
        .pFrame = sGunshipEndOam_Waiting_Frame0,
        .timer = 2
    },
    [2] = {
        .pFrame = sGunshipEndOam_StartingEngine1_Frame1,
        .timer = 2
    },
    [3] = {
        .pFrame = sGunshipEndOam_Waiting_Frame0,
        .timer = 6
    },
    [4] = FRAME_DATA_TERMINATOR

};

const struct FrameData sGunshipEndBottomOam_Idle[7] = {
    [0] = {
        .pFrame = sGunshipEndBottomOam_Idle_Frame3,
        .timer = 16
    },
    [1] = {
        .pFrame = sGunshipEndBottomOam_Idle_Frame2,
        .timer = 16
    },
    [2] = {
        .pFrame = sGunshipEndBottomOam_Idle_Frame1,
        .timer = 16
    },
    [3] = {
        .pFrame = sGunshipEndBottomOam_Idle_Frame0,
        .timer = 16
    },
    [4] = {
        .pFrame = sGunshipEndBottomOam_Idle_Frame1,
        .timer = 16
    },
    [5] = {
        .pFrame = sGunshipEndBottomOam_Idle_Frame2,
        .timer = 16
    },
    [6] = FRAME_DATA_TERMINATOR
};

const struct FrameData sGunshipEndOam_Waiting[2] = {
    [0] = {
        .pFrame = sGunshipEndOam_Waiting_Frame0,
        .timer = UCHAR_MAX
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sGunshipEndOam_StartingEngine2_B[3] = {
    [0] = {
        .pFrame = sGunshipEndOam_StartingEngine1_Frame0,
        .timer = 2
    },
    [1] = {
        .pFrame = sGunshipEndOam_StartingEngine1_Frame1,
        .timer = 2
    },
    [2] = FRAME_DATA_TERMINATOR
};
