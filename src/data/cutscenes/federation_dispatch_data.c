#include "data/cutscenes/federation_dispatch_data.h"
#include "macros.h"
#include "oam.h"

#include "gba/memory.h"

const u32 sFederationDispatchBgGfx[2551] = INCBIN_U32("data/cutscene/federation_dispatch/background.gfx.lz");
const u16 sFederationDispatchBgPal[5 * PAL_ROW] = INCBIN_U16("data/cutscene/federation_dispatch/background.pal");
const u32 sFederationDispatchTilemap_Foreground[191] = INCBIN_U32("data/cutscene/federation_dispatch/foreground.tm.lz");
const u16 sFederationDispatchAnimatedBgPal[4 * PAL_ROW] = INCBIN_U16("data/cutscene/federation_dispatch/animated_bg.pal");
const u32 sFederationDispatchTilemap_Background[307] = INCBIN_U32("data/cutscene/federation_dispatch/background.tm.lz");
const u32 sFederationDispatchObjGfx[467] = INCBIN_U32("data/cutscene/federation_dispatch/object.gfx.lz");
const u16 sFederationDispatchObjPal[2 * PAL_ROW] = INCBIN_U16("data/cutscene/federation_dispatch/object.pal");

static const u16 sOamFrame_6788e8[OAM_DATA_SIZE(6)] = {
    6,
    OAM_ENTRY(-40, -32, OAM_DIMS_32x32, OAM_NO_FLIP, 512, 8, 0),
    OAM_ENTRY(-8, -32, OAM_DIMS_8x32, OAM_NO_FLIP, 516, 8, 0),
    OAM_ENTRY(8, -32, OAM_DIMS_32x32, OAM_X_FLIP, 512, 8, 0),
    OAM_ENTRY(0, -32, OAM_DIMS_8x32, OAM_X_FLIP, 516, 8, 0),
    OAM_ENTRY(-32, -40, OAM_DIMS_16x8, OAM_NO_FLIP, 618, 8, 0),
    OAM_ENTRY(16, -40, OAM_DIMS_16x8, OAM_X_FLIP, 618, 8, 0),
};

static const u16 sOamFrame_67890e[OAM_DATA_SIZE(19)] = {
    19,
    OAM_ENTRY(-24, 0, OAM_DIMS_16x8, OAM_NO_FLIP, 538, 9, 0),
    OAM_ENTRY(-8, 0, OAM_DIMS_8x8, OAM_NO_FLIP, 540, 9, 0),
    OAM_ENTRY(8, 0, OAM_DIMS_16x8, OAM_X_FLIP, 538, 9, 0),
    OAM_ENTRY(0, 0, OAM_DIMS_8x8, OAM_X_FLIP, 540, 9, 0),
    OAM_ENTRY(-23, 8, OAM_DIMS_8x16, OAM_NO_FLIP, 581, 9, 0),
    OAM_ENTRY(-18, 8, OAM_DIMS_16x16, OAM_NO_FLIP, 582, 9, 0),
    OAM_ENTRY(-8, 8, OAM_DIMS_16x16, OAM_NO_FLIP, 584, 9, 0),
    OAM_ENTRY(2, 8, OAM_DIMS_16x16, OAM_X_FLIP, 582, 9, 0),
    OAM_ENTRY(15, 8, OAM_DIMS_8x16, OAM_X_FLIP, 581, 9, 0),
    OAM_ENTRY(-16, -8, OAM_DIMS_16x8, OAM_NO_FLIP, 586, 9, 0),
    OAM_ENTRY(0, -8, OAM_DIMS_16x8, OAM_X_FLIP, 586, 9, 0),
    OAM_ENTRY(-24, 8, OAM_DIMS_16x16, OAM_NO_FLIP, 517, 9, 0),
    OAM_ENTRY(-8, 8, OAM_DIMS_8x16, OAM_NO_FLIP, 519, 9, 0),
    OAM_ENTRY(8, 8, OAM_DIMS_16x16, OAM_X_FLIP, 517, 9, 0),
    OAM_ENTRY(0, 8, OAM_DIMS_8x16, OAM_X_FLIP, 519, 9, 0),
    OAM_ENTRY(-24, 24, OAM_DIMS_16x16, OAM_NO_FLIP, 590, 9, 0),
    OAM_ENTRY(-8, 24, OAM_DIMS_8x16, OAM_NO_FLIP, 592, 9, 0),
    OAM_ENTRY(8, 24, OAM_DIMS_16x16, OAM_X_FLIP, 590, 9, 0),
    OAM_ENTRY(0, 24, OAM_DIMS_8x16, OAM_X_FLIP, 592, 9, 0),
};

static const u16 sOamFrame_678982[OAM_DATA_SIZE(19)] = {
    19,
    OAM_ENTRY(-8, 8, OAM_DIMS_16x16, OAM_NO_FLIP, 584, 9, 0),
    OAM_ENTRY(-24, 0, OAM_DIMS_16x8, OAM_NO_FLIP, 538, 9, 0),
    OAM_ENTRY(-8, 0, OAM_DIMS_8x8, OAM_NO_FLIP, 540, 9, 0),
    OAM_ENTRY(8, 0, OAM_DIMS_16x8, OAM_X_FLIP, 538, 9, 0),
    OAM_ENTRY(0, 0, OAM_DIMS_8x8, OAM_X_FLIP, 540, 9, 0),
    OAM_ENTRY(-23, 8, OAM_DIMS_8x16, OAM_NO_FLIP, 581, 9, 0),
    OAM_ENTRY(-18, 8, OAM_DIMS_16x16, OAM_NO_FLIP, 582, 9, 0),
    OAM_ENTRY(2, 8, OAM_DIMS_16x16, OAM_X_FLIP, 582, 9, 0),
    OAM_ENTRY(15, 8, OAM_DIMS_8x16, OAM_X_FLIP, 581, 9, 0),
    OAM_ENTRY(-16, -7, OAM_DIMS_16x8, OAM_NO_FLIP, 586, 9, 0),
    OAM_ENTRY(0, -7, OAM_DIMS_16x8, OAM_X_FLIP, 586, 9, 0),
    OAM_ENTRY(-24, 8, OAM_DIMS_16x16, OAM_NO_FLIP, 517, 9, 0),
    OAM_ENTRY(-8, 8, OAM_DIMS_8x16, OAM_NO_FLIP, 519, 9, 0),
    OAM_ENTRY(8, 8, OAM_DIMS_16x16, OAM_X_FLIP, 517, 9, 0),
    OAM_ENTRY(0, 8, OAM_DIMS_8x16, OAM_X_FLIP, 519, 9, 0),
    OAM_ENTRY(-24, 24, OAM_DIMS_16x16, OAM_NO_FLIP, 590, 9, 0),
    OAM_ENTRY(-8, 24, OAM_DIMS_8x16, OAM_NO_FLIP, 592, 9, 0),
    OAM_ENTRY(8, 24, OAM_DIMS_16x16, OAM_X_FLIP, 590, 9, 0),
    OAM_ENTRY(0, 24, OAM_DIMS_8x16, OAM_X_FLIP, 592, 9, 0),
};

static const u16 sOamFrame_6789f6[OAM_DATA_SIZE(19)] = {
    19,
    OAM_ENTRY(-24, 0, OAM_DIMS_16x8, OAM_NO_FLIP, 570, 9, 0),
    OAM_ENTRY(-8, 0, OAM_DIMS_8x8, OAM_NO_FLIP, 572, 9, 0),
    OAM_ENTRY(8, 0, OAM_DIMS_16x8, OAM_X_FLIP, 570, 9, 0),
    OAM_ENTRY(0, 0, OAM_DIMS_8x8, OAM_X_FLIP, 572, 9, 0),
    OAM_ENTRY(-23, 9, OAM_DIMS_8x16, OAM_NO_FLIP, 581, 9, 0),
    OAM_ENTRY(-18, 9, OAM_DIMS_16x16, OAM_NO_FLIP, 582, 9, 0),
    OAM_ENTRY(-8, 9, OAM_DIMS_16x16, OAM_NO_FLIP, 584, 9, 0),
    OAM_ENTRY(2, 9, OAM_DIMS_16x16, OAM_X_FLIP, 582, 9, 0),
    OAM_ENTRY(15, 9, OAM_DIMS_8x16, OAM_X_FLIP, 581, 9, 0),
    OAM_ENTRY(-16, -5, OAM_DIMS_16x8, OAM_NO_FLIP, 586, 9, 0),
    OAM_ENTRY(0, -5, OAM_DIMS_16x8, OAM_X_FLIP, 586, 9, 0),
    OAM_ENTRY(-24, 8, OAM_DIMS_16x16, OAM_NO_FLIP, 517, 9, 0),
    OAM_ENTRY(-8, 8, OAM_DIMS_8x16, OAM_NO_FLIP, 519, 9, 0),
    OAM_ENTRY(8, 8, OAM_DIMS_16x16, OAM_X_FLIP, 517, 9, 0),
    OAM_ENTRY(0, 8, OAM_DIMS_8x16, OAM_X_FLIP, 519, 9, 0),
    OAM_ENTRY(-24, 24, OAM_DIMS_16x16, OAM_NO_FLIP, 590, 9, 0),
    OAM_ENTRY(-8, 24, OAM_DIMS_8x16, OAM_NO_FLIP, 592, 9, 0),
    OAM_ENTRY(8, 24, OAM_DIMS_16x16, OAM_X_FLIP, 590, 9, 0),
    OAM_ENTRY(0, 24, OAM_DIMS_8x16, OAM_X_FLIP, 592, 9, 0),
};

static const u16 sOamFrame_678a6a[OAM_DATA_SIZE(17)] = {
    17,
    OAM_ENTRY(-24, 0, OAM_DIMS_16x8, OAM_NO_FLIP, 541, 9, 0),
    OAM_ENTRY(-8, 0, OAM_DIMS_8x8, OAM_NO_FLIP, 543, 9, 0),
    OAM_ENTRY(0, 0, OAM_DIMS_8x8, OAM_X_FLIP, 543, 9, 0),
    OAM_ENTRY(8, 0, OAM_DIMS_16x8, OAM_X_FLIP, 541, 9, 0),
    OAM_ENTRY(-24, 9, OAM_DIMS_8x16, OAM_NO_FLIP, 581, 9, 0),
    OAM_ENTRY(-19, 9, OAM_DIMS_16x16, OAM_NO_FLIP, 582, 9, 0),
    OAM_ENTRY(-8, 9, OAM_DIMS_16x16, OAM_NO_FLIP, 584, 9, 0),
    OAM_ENTRY(3, 9, OAM_DIMS_16x16, OAM_X_FLIP, 582, 9, 0),
    OAM_ENTRY(16, 9, OAM_DIMS_8x16, OAM_X_FLIP, 581, 9, 0),
    OAM_ENTRY(-24, 8, OAM_DIMS_16x16, OAM_NO_FLIP, 517, 9, 0),
    OAM_ENTRY(-8, 8, OAM_DIMS_8x16, OAM_NO_FLIP, 519, 9, 0),
    OAM_ENTRY(8, 8, OAM_DIMS_16x16, OAM_X_FLIP, 517, 9, 0),
    OAM_ENTRY(0, 8, OAM_DIMS_8x16, OAM_X_FLIP, 519, 9, 0),
    OAM_ENTRY(-24, 24, OAM_DIMS_16x16, OAM_NO_FLIP, 590, 9, 0),
    OAM_ENTRY(-8, 24, OAM_DIMS_8x16, OAM_NO_FLIP, 592, 9, 0),
    OAM_ENTRY(8, 24, OAM_DIMS_16x16, OAM_X_FLIP, 590, 9, 0),
    OAM_ENTRY(0, 24, OAM_DIMS_8x16, OAM_X_FLIP, 592, 9, 0),
};

static const u16 sOamFrame_678ad2[OAM_DATA_SIZE(17)] = {
    17,
    OAM_ENTRY(-24, 0, OAM_DIMS_16x8, OAM_NO_FLIP, 541, 9, 0),
    OAM_ENTRY(-8, 0, OAM_DIMS_8x8, OAM_NO_FLIP, 543, 9, 0),
    OAM_ENTRY(0, 0, OAM_DIMS_8x8, OAM_X_FLIP, 543, 9, 0),
    OAM_ENTRY(-8, 9, OAM_DIMS_16x16, OAM_NO_FLIP, 584, 9, 0),
    OAM_ENTRY(8, 0, OAM_DIMS_16x8, OAM_X_FLIP, 541, 9, 0),
    OAM_ENTRY(-25, 9, OAM_DIMS_8x16, OAM_NO_FLIP, 581, 9, 0),
    OAM_ENTRY(-19, 9, OAM_DIMS_16x16, OAM_NO_FLIP, 582, 9, 0),
    OAM_ENTRY(3, 9, OAM_DIMS_16x16, OAM_X_FLIP, 582, 9, 0),
    OAM_ENTRY(17, 9, OAM_DIMS_8x16, OAM_X_FLIP, 581, 9, 0),
    OAM_ENTRY(-24, 8, OAM_DIMS_16x16, OAM_NO_FLIP, 517, 9, 0),
    OAM_ENTRY(-8, 8, OAM_DIMS_8x16, OAM_NO_FLIP, 519, 9, 0),
    OAM_ENTRY(8, 8, OAM_DIMS_16x16, OAM_X_FLIP, 517, 9, 0),
    OAM_ENTRY(0, 8, OAM_DIMS_8x16, OAM_X_FLIP, 519, 9, 0),
    OAM_ENTRY(-24, 24, OAM_DIMS_16x16, OAM_NO_FLIP, 590, 9, 0),
    OAM_ENTRY(-8, 24, OAM_DIMS_8x16, OAM_NO_FLIP, 592, 9, 0),
    OAM_ENTRY(8, 24, OAM_DIMS_16x16, OAM_X_FLIP, 590, 9, 0),
    OAM_ENTRY(0, 24, OAM_DIMS_8x16, OAM_X_FLIP, 592, 9, 0),
};

static const u16 sOamFrame_678b3a[OAM_DATA_SIZE(4)] = {
    4,
    OAM_ENTRY(-24, -32, OAM_DIMS_16x16, OAM_NO_FLIP, 520, 8, 0),
    OAM_ENTRY(-8, -32, OAM_DIMS_8x16, OAM_NO_FLIP, 522, 8, 0),
    OAM_ENTRY(8, -32, OAM_DIMS_16x16, OAM_X_FLIP, 520, 8, 0),
    OAM_ENTRY(0, -32, OAM_DIMS_8x16, OAM_X_FLIP, 522, 8, 0),
};

static const u16 sOamFrame_678b54[OAM_DATA_SIZE(4)] = {
    4,
    OAM_ENTRY(-24, -32, OAM_DIMS_16x16, OAM_NO_FLIP, 523, 8, 0),
    OAM_ENTRY(-8, -32, OAM_DIMS_8x16, OAM_NO_FLIP, 525, 8, 0),
    OAM_ENTRY(8, -32, OAM_DIMS_16x16, OAM_X_FLIP, 523, 8, 0),
    OAM_ENTRY(0, -32, OAM_DIMS_8x16, OAM_X_FLIP, 525, 8, 0),
};

static const u16 sOamFrame_678b6e[OAM_DATA_SIZE(4)] = {
    4,
    OAM_ENTRY(-24, -32, OAM_DIMS_16x16, OAM_NO_FLIP, 526, 8, 0),
    OAM_ENTRY(-8, -32, OAM_DIMS_8x16, OAM_NO_FLIP, 528, 8, 0),
    OAM_ENTRY(8, -32, OAM_DIMS_16x16, OAM_X_FLIP, 526, 8, 0),
    OAM_ENTRY(0, -32, OAM_DIMS_8x16, OAM_X_FLIP, 528, 8, 0),
};

static const u16 sOamFrame_678b88[OAM_DATA_SIZE(4)] = {
    4,
    OAM_ENTRY(-24, -32, OAM_DIMS_16x16, OAM_NO_FLIP, 529, 8, 0),
    OAM_ENTRY(-8, -32, OAM_DIMS_8x16, OAM_NO_FLIP, 531, 8, 0),
    OAM_ENTRY(8, -32, OAM_DIMS_16x16, OAM_X_FLIP, 529, 8, 0),
    OAM_ENTRY(0, -32, OAM_DIMS_8x16, OAM_X_FLIP, 531, 8, 0),
};

static const u16 sOamFrame_678ba2[OAM_DATA_SIZE(4)] = {
    4,
    OAM_ENTRY(-24, -32, OAM_DIMS_16x16, OAM_NO_FLIP, 532, 8, 0),
    OAM_ENTRY(-8, -32, OAM_DIMS_8x16, OAM_NO_FLIP, 534, 8, 0),
    OAM_ENTRY(8, -32, OAM_DIMS_16x16, OAM_X_FLIP, 532, 8, 0),
    OAM_ENTRY(0, -32, OAM_DIMS_8x16, OAM_X_FLIP, 534, 8, 0),
};

static const u16 sOamFrame_678bbc[OAM_DATA_SIZE(4)] = {
    4,
    OAM_ENTRY(-24, -32, OAM_DIMS_16x16, OAM_NO_FLIP, 535, 8, 0),
    OAM_ENTRY(-8, -32, OAM_DIMS_8x16, OAM_NO_FLIP, 537, 8, 0),
    OAM_ENTRY(8, -32, OAM_DIMS_16x16, OAM_X_FLIP, 535, 8, 0),
    OAM_ENTRY(0, -32, OAM_DIMS_8x16, OAM_X_FLIP, 537, 8, 0),
};

static const u16 sOamFrame_678bd6[OAM_DATA_SIZE(12)] = {
    12,
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
};

static const u16 sOamFrame_678c20[OAM_DATA_SIZE(12)] = {
    12,
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
};

static const u16 sOamFrame_678c6a[OAM_DATA_SIZE(12)] = {
    12,
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
};

static const u16 sOamFrame_678cb4[OAM_DATA_SIZE(15)] = {
    15,
    OAM_ENTRY(-4, -20, OAM_DIMS_8x16, OAM_NO_FLIP, 598, 8, 0),
    OAM_ENTRY(-4, -4, OAM_DIMS_8x16, OAM_NO_FLIP, 598, 8, 0),
    OAM_ENTRY(-4, 4, OAM_DIMS_8x16, OAM_NO_FLIP, 598, 8, 0),
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
};

static const u16 sOamFrame_678d10[OAM_DATA_SIZE(14)] = {
    14,
    OAM_ENTRY(-16, -4, OAM_DIMS_16x8, OAM_NO_FLIP, 599, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x8, OAM_NO_FLIP, 599, 8, 0),
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
};

static const u16 sOamFrame_678d66[OAM_DATA_SIZE(16)] = {
    16,
    OAM_ENTRY(-16, -5, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-32, -5, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(0, -5, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(16, -5, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
};

static const u16 sOamFrame_678dc8[OAM_DATA_SIZE(20)] = {
    20,
    OAM_ENTRY(-16, -7, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-32, -7, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(0, -7, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(16, -7, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-16, -1, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-32, -1, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(0, -1, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(16, -1, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
};

static const u16 sOamFrame_678e42[OAM_DATA_SIZE(28)] = {
    28,
    OAM_ENTRY(-16, -7, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-32, -7, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(0, -7, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(16, -7, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-16, -1, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-32, -1, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(0, -1, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(16, -1, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-16, -13, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-32, -13, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(0, -13, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(16, -13, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-16, 5, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-32, 5, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(0, 5, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(16, 5, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
};

static const u16 sOamFrame_678eec[OAM_DATA_SIZE(36)] = {
    36,
    OAM_ENTRY(-16, -7, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-32, -7, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(0, -7, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(16, -7, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-16, -1, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-32, -1, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(0, -1, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(16, -1, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-16, -13, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-32, -13, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(0, -13, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(16, -13, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-16, 5, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-32, 5, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(0, 5, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(16, 5, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-16, -19, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-32, -19, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(0, -19, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(16, -19, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-16, 11, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-32, 11, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(0, 11, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(16, 11, OAM_DIMS_16x8, OAM_NO_FLIP, 631, 8, 0),
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 596, 8, 0),
};

static const u16 sOamFrame_678fc6[OAM_DATA_SIZE(19)] = {
    19,
    OAM_ENTRY(-17, -16, OAM_DIMS_32x8, OAM_NO_FLIP, 601, 8, 0),
    OAM_ENTRY(15, -16, OAM_DIMS_8x8, OAM_NO_FLIP, 605, 8, 0),
    OAM_ENTRY(-18, -8, OAM_DIMS_32x8, OAM_NO_FLIP, 633, 8, 0),
    OAM_ENTRY(14, -8, OAM_DIMS_8x8, OAM_NO_FLIP, 637, 8, 0),
    OAM_ENTRY(-8, 0, OAM_DIMS_16x16, OAM_NO_FLIP, 606, 8, 0),
    OAM_ENTRY(5, 4, OAM_DIMS_8x8, OAM_NO_FLIP, 573, 8, 0),
    OAM_ENTRY(-13, 4, OAM_DIMS_8x8, OAM_X_FLIP, 573, 8, 0),
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
};

static const u16 sOamFrame_67903a[OAM_DATA_SIZE(19)] = {
    19,
    OAM_ENTRY(-17, -16, OAM_DIMS_32x8, OAM_NO_FLIP, 601, 8, 0),
    OAM_ENTRY(15, -16, OAM_DIMS_8x8, OAM_NO_FLIP, 605, 8, 0),
    OAM_ENTRY(-18, -8, OAM_DIMS_32x8, OAM_NO_FLIP, 633, 8, 0),
    OAM_ENTRY(14, -8, OAM_DIMS_8x8, OAM_NO_FLIP, 637, 8, 0),
    OAM_ENTRY(-8, 0, OAM_DIMS_16x16, OAM_NO_FLIP, 606, 8, 0),
    OAM_ENTRY(5, 4, OAM_DIMS_8x8, OAM_NO_FLIP, 574, 8, 0),
    OAM_ENTRY(-13, 4, OAM_DIMS_8x8, OAM_X_FLIP, 574, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
};

static const u16 sOamFrame_6790ae[OAM_DATA_SIZE(19)] = {
    19,
    OAM_ENTRY(-17, -16, OAM_DIMS_32x8, OAM_NO_FLIP, 601, 8, 0),
    OAM_ENTRY(15, -16, OAM_DIMS_8x8, OAM_NO_FLIP, 605, 8, 0),
    OAM_ENTRY(-18, -8, OAM_DIMS_32x8, OAM_NO_FLIP, 633, 8, 0),
    OAM_ENTRY(14, -8, OAM_DIMS_8x8, OAM_NO_FLIP, 637, 8, 0),
    OAM_ENTRY(-8, 0, OAM_DIMS_16x16, OAM_NO_FLIP, 606, 8, 0),
    OAM_ENTRY(5, 4, OAM_DIMS_8x8, OAM_NO_FLIP, 575, 8, 0),
    OAM_ENTRY(-13, 4, OAM_DIMS_8x8, OAM_X_FLIP, 575, 8, 0),
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
};

static const u16 sOamFrame_679122[OAM_DATA_SIZE(19)] = {
    19,
    OAM_ENTRY(-17, -16, OAM_DIMS_32x8, OAM_NO_FLIP, 601, 8, 0),
    OAM_ENTRY(15, -16, OAM_DIMS_8x8, OAM_NO_FLIP, 605, 8, 0),
    OAM_ENTRY(-18, -8, OAM_DIMS_32x8, OAM_NO_FLIP, 633, 8, 0),
    OAM_ENTRY(14, -8, OAM_DIMS_8x8, OAM_NO_FLIP, 637, 8, 0),
    OAM_ENTRY(-8, 0, OAM_DIMS_16x16, OAM_NO_FLIP, 606, 8, 0),
    OAM_ENTRY(5, 4, OAM_DIMS_8x8, OAM_NO_FLIP, 573, 8, 0),
    OAM_ENTRY(-13, 4, OAM_DIMS_8x8, OAM_X_FLIP, 573, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
};

static const u16 sOamFrame_679196[OAM_DATA_SIZE(19)] = {
    19,
    OAM_ENTRY(-17, -16, OAM_DIMS_32x8, OAM_NO_FLIP, 601, 8, 0),
    OAM_ENTRY(15, -16, OAM_DIMS_8x8, OAM_NO_FLIP, 605, 8, 0),
    OAM_ENTRY(-18, -8, OAM_DIMS_32x8, OAM_NO_FLIP, 633, 8, 0),
    OAM_ENTRY(14, -8, OAM_DIMS_8x8, OAM_NO_FLIP, 637, 8, 0),
    OAM_ENTRY(-8, 0, OAM_DIMS_16x16, OAM_NO_FLIP, 606, 8, 0),
    OAM_ENTRY(5, 4, OAM_DIMS_8x8, OAM_NO_FLIP, 574, 8, 0),
    OAM_ENTRY(-13, 4, OAM_DIMS_8x8, OAM_X_FLIP, 574, 8, 0),
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 588, 8, 0),
};

static const u16 sOamFrame_67920a[OAM_DATA_SIZE(19)] = {
    19,
    OAM_ENTRY(-17, -16, OAM_DIMS_32x8, OAM_NO_FLIP, 601, 8, 0),
    OAM_ENTRY(15, -16, OAM_DIMS_8x8, OAM_NO_FLIP, 605, 8, 0),
    OAM_ENTRY(-18, -8, OAM_DIMS_32x8, OAM_NO_FLIP, 633, 8, 0),
    OAM_ENTRY(14, -8, OAM_DIMS_8x8, OAM_NO_FLIP, 637, 8, 0),
    OAM_ENTRY(-8, 0, OAM_DIMS_16x16, OAM_NO_FLIP, 606, 8, 0),
    OAM_ENTRY(5, 4, OAM_DIMS_8x8, OAM_NO_FLIP, 575, 8, 0),
    OAM_ENTRY(-13, 4, OAM_DIMS_8x8, OAM_X_FLIP, 575, 8, 0),
    OAM_ENTRY(-32, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-32, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-32, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(-16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(0, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(0, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(0, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(16, -4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(16, -20, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
    OAM_ENTRY(16, 4, OAM_DIMS_16x16, OAM_NO_FLIP, 594, 8, 0),
};

const struct FrameData sFederationDispatchNavigationPanelOam_BlueGlow[5] = {
    [0] = {
        .pFrame = sOamFrame_678b88,
        .timer = 16
    },
    [1] = {
        .pFrame = sOamFrame_678ba2,
        .timer = 16
    },
    [2] = {
        .pFrame = sOamFrame_678bbc,
        .timer = 16
    },
    [3] = {
        .pFrame = sOamFrame_678ba2,
        .timer = 16
    },
    [4] = FRAME_DATA_TERMINATOR
};

const struct FrameData sFederationDispatchNavigationPanelOam_GreenGlow[5] = {
    [0] = {
        .pFrame = sOamFrame_678b3a,
        .timer = 16
    },
    [1] = {
        .pFrame = sOamFrame_678b54,
        .timer = 16
    },
    [2] = {
        .pFrame = sOamFrame_678b6e,
        .timer = 16
    },
    [3] = {
        .pFrame = sOamFrame_678b54,
        .timer = 16
    },
    [4] = FRAME_DATA_TERMINATOR
};

const struct FrameData sFederationDispatchNavigationScreenOam_Activating[8] = {
    [0] = {
        .pFrame = sOamFrame_678c6a,
        .timer = 3
    },
    [1] = {
        .pFrame = sOamFrame_678cb4,
        .timer = 3
    },
    [2] = {
        .pFrame = sOamFrame_678d10,
        .timer = 2
    },
    [3] = {
        .pFrame = sOamFrame_678d66,
        .timer = 1
    },
    [4] = {
        .pFrame = sOamFrame_678dc8,
        .timer = 1
    },
    [5] = {
        .pFrame = sOamFrame_678e42,
        .timer = 1
    },
    [6] = {
        .pFrame = sOamFrame_678eec,
        .timer = 1
    },
    [7] = FRAME_DATA_TERMINATOR
};

const struct FrameData sOam_679310[8] = {
    [0] = {
        .pFrame = sOamFrame_678eec,
        .timer = 1
    },
    [1] = {
        .pFrame = sOamFrame_678e42,
        .timer = 1
    },
    [2] = {
        .pFrame = sOamFrame_678dc8,
        .timer = 1
    },
    [3] = {
        .pFrame = sOamFrame_678d66,
        .timer = 1
    },
    [4] = {
        .pFrame = sOamFrame_678d10,
        .timer = 2
    },
    [5] = {
        .pFrame = sOamFrame_678cb4,
        .timer = 3
    },
    [6] = {
        .pFrame = sOamFrame_678c6a,
        .timer = 3
    },
    [7] = FRAME_DATA_TERMINATOR
};

const struct FrameData sFederationDispatchNavigationScreenOam_DisplayingText[7] = {
    [0] = {
        .pFrame = sOamFrame_678fc6,
        .timer = 8
    },
    [1] = {
        .pFrame = sOamFrame_67903a,
        .timer = 8
    },
    [2] = {
        .pFrame = sOamFrame_6790ae,
        .timer = 8
    },
    [3] = {
        .pFrame = sOamFrame_679122,
        .timer = 8
    },
    [4] = {
        .pFrame = sOamFrame_679196,
        .timer = 8
    },
    [5] = {
        .pFrame = sOamFrame_67920a,
        .timer = 8
    },
    [6] = FRAME_DATA_TERMINATOR
};

const struct FrameData sOam_679388[3] = {
    [0] = {
        .pFrame = sOamFrame_678bd6,
        .timer = 8
    },
    [1] = {
        .pFrame = sOamFrame_678c20,
        .timer = 8
    },
    [2] = FRAME_DATA_TERMINATOR
};

const struct FrameData sFederationDispatchNavigationPanelOam[2] = {
    [0] = {
        .pFrame = sOamFrame_6788e8,
        .timer = 255
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sFederationDispatchNavigationPadOam[2] = {
    [0] = {
        .pFrame = sOamFrame_67890e,
        .timer = 255
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sOam_6793c0[2] = {
    [0] = {
        .pFrame = sOamFrame_678ad2,
        .timer = 255
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sOam_6793d0[5] = {
    [0] = {
        .pFrame = sOamFrame_678982,
        .timer = 4
    },
    [1] = {
        .pFrame = sOamFrame_6789f6,
        .timer = 4
    },
    [2] = {
        .pFrame = sOamFrame_678a6a,
        .timer = 4
    },
    [3] = {
        .pFrame = sOamFrame_678ad2,
        .timer = 4
    },
    [4] = FRAME_DATA_TERMINATOR
};

const struct FrameData sOam_6793f8[5] = {
    [0] = {
        .pFrame = sOamFrame_678ad2,
        .timer = 6
    },
    [1] = {
        .pFrame = sOamFrame_678a6a,
        .timer = 6
    },
    [2] = {
        .pFrame = sOamFrame_6789f6,
        .timer = 6
    },
    [3] = {
        .pFrame = sOamFrame_678982,
        .timer = 6
    },
    [4] = FRAME_DATA_TERMINATOR
};

