#include "data/menus/erase_sram_data.h"

#include "macros.h"

#include "constants/audio.h"

const u16 sEraseSramMenuObjectPal[7 * PAL_ROW] = INCBIN_U16("data/menus/erase_sram_menu_obj.pal");
const u16 sEraseSramMenuBackgroundPal[16 * PAL_ROW] = INCBIN_U16("data/menus/erase_sram_menu_bg.pal");

const u16 sEraseSramOam_Unused_5825d0[OAM_DATA_SIZE(22)] = {
    22,
    OAM_ENTRY(-32, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x14b, 3, 0),
    OAM_ENTRY(0, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x14f, 3, 0),
    OAM_ENTRY(-104, 32, OAM_DIMS_8x16, OAM_NO_FLIP, 0x200, 3, 0),
    OAM_ENTRY(-104, -24, OAM_DIMS_8x32, OAM_NO_FLIP, 0x100, 3, 0),
    OAM_ENTRY(-104, 8, OAM_DIMS_8x32, OAM_NO_FLIP, 0x180, 3, 0),
    OAM_ENTRY(96, 32, OAM_DIMS_8x16, OAM_NO_FLIP, 0x20a, 3, 0),
    OAM_ENTRY(96, -24, OAM_DIMS_8x32, OAM_NO_FLIP, 0x10a, 3, 0),
    OAM_ENTRY(96, 8, OAM_DIMS_8x32, OAM_NO_FLIP, 0x18a, 3, 0),
    OAM_ENTRY(-96, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x10b, 3, 0),
    OAM_ENTRY(-64, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x10c, 3, 0),
    OAM_ENTRY(24, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x10c, 3, 0),
    OAM_ENTRY(-32, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x16b, 3, 0),
    OAM_ENTRY(0, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x16f, 3, 0),
    OAM_ENTRY(-96, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x12b, 3, 0),
    OAM_ENTRY(-64, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x12b, 3, 0),
    OAM_ENTRY(32, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x12b, 3, 0),
    OAM_ENTRY(64, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x12b, 3, 0),
    OAM_ENTRY(80, -24, OAM_DIMS_16x8, OAM_NO_FLIP, 0x108, 3, 0),
    OAM_ENTRY(48, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x10c, 3, 0),
    OAM_ENTRY(-96, -16, OAM_DIMS_64x64, OAM_NO_FLIP, 0x121, 3, 0),
    OAM_ENTRY(-32, -16, OAM_DIMS_64x64, OAM_NO_FLIP, 0x121, 3, 0),
    OAM_ENTRY(32, -16, OAM_DIMS_64x64, OAM_NO_FLIP, 0x121, 3, 0),
};

static const u16 sEraseSramOam_ConfirmWindowNoSelected_Frame0[OAM_DATA_SIZE(29)] = {
    29,
    OAM_ENTRY(-72, 24, OAM_DIMS_32x16, OAM_NO_FLIP, 0x98, 2, 0),
    OAM_ENTRY(-40, 24, OAM_DIMS_32x16, OAM_NO_FLIP, 0x9c, 2, 0),
    OAM_ENTRY(16, 24, OAM_DIMS_32x16, OAM_NO_FLIP, 0xd8, 5, 0),
    OAM_ENTRY(48, 24, OAM_DIMS_32x16, OAM_NO_FLIP, 0xdc, 5, 0),
    OAM_ENTRY(-96, -16, OAM_DIMS_64x32, OAM_NO_FLIP, 0x80, 2, 0),
    OAM_ENTRY(-32, -16, OAM_DIMS_64x32, OAM_NO_FLIP, 0x88, 2, 0),
    OAM_ENTRY(32, -16, OAM_DIMS_64x32, OAM_NO_FLIP, 0x90, 2, 0),
    OAM_ENTRY(-32, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x14b, 3, 0),
    OAM_ENTRY(0, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x14f, 3, 0),
    OAM_ENTRY(-104, 32, OAM_DIMS_8x16, OAM_NO_FLIP, 0x200, 3, 0),
    OAM_ENTRY(-104, -24, OAM_DIMS_8x32, OAM_NO_FLIP, 0x100, 3, 0),
    OAM_ENTRY(-104, 8, OAM_DIMS_8x32, OAM_NO_FLIP, 0x180, 3, 0),
    OAM_ENTRY(96, 32, OAM_DIMS_8x16, OAM_NO_FLIP, 0x20a, 3, 0),
    OAM_ENTRY(96, -24, OAM_DIMS_8x32, OAM_NO_FLIP, 0x10a, 3, 0),
    OAM_ENTRY(96, 8, OAM_DIMS_8x32, OAM_NO_FLIP, 0x18a, 3, 0),
    OAM_ENTRY(-96, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x10b, 3, 0),
    OAM_ENTRY(-64, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x10c, 3, 0),
    OAM_ENTRY(24, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x10c, 3, 0),
    OAM_ENTRY(-32, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x16b, 3, 0),
    OAM_ENTRY(0, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x16f, 3, 0),
    OAM_ENTRY(-96, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x12b, 3, 0),
    OAM_ENTRY(-64, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x12b, 3, 0),
    OAM_ENTRY(32, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x12b, 3, 0),
    OAM_ENTRY(64, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x12b, 3, 0),
    OAM_ENTRY(80, -24, OAM_DIMS_16x8, OAM_NO_FLIP, 0x108, 3, 0),
    OAM_ENTRY(48, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x10c, 3, 0),
    OAM_ENTRY(-96, -16, OAM_DIMS_64x64, OAM_NO_FLIP, 0x121, 3, 0),
    OAM_ENTRY(-32, -16, OAM_DIMS_64x64, OAM_NO_FLIP, 0x121, 3, 0),
    OAM_ENTRY(32, -16, OAM_DIMS_64x64, OAM_NO_FLIP, 0x121, 3, 0),
};

static const u16 sEraseSramOam_ConfirmWindowYesSelected_Frame0[OAM_DATA_SIZE(29)] = {
    29,
    OAM_ENTRY(-72, 24, OAM_DIMS_32x16, OAM_NO_FLIP, 0x98, 5, 0),
    OAM_ENTRY(-40, 24, OAM_DIMS_32x16, OAM_NO_FLIP, 0x9c, 5, 0),
    OAM_ENTRY(16, 24, OAM_DIMS_32x16, OAM_NO_FLIP, 0xd8, 2, 0),
    OAM_ENTRY(48, 24, OAM_DIMS_32x16, OAM_NO_FLIP, 0xdc, 2, 0),
    OAM_ENTRY(-96, -16, OAM_DIMS_64x32, OAM_NO_FLIP, 0x80, 2, 0),
    OAM_ENTRY(-32, -16, OAM_DIMS_64x32, OAM_NO_FLIP, 0x88, 2, 0),
    OAM_ENTRY(32, -16, OAM_DIMS_64x32, OAM_NO_FLIP, 0x90, 2, 0),
    OAM_ENTRY(-32, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x14b, 3, 0),
    OAM_ENTRY(0, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x14f, 3, 0),
    OAM_ENTRY(-104, 32, OAM_DIMS_8x16, OAM_NO_FLIP, 0x200, 3, 0),
    OAM_ENTRY(-104, -24, OAM_DIMS_8x32, OAM_NO_FLIP, 0x100, 3, 0),
    OAM_ENTRY(-104, 8, OAM_DIMS_8x32, OAM_NO_FLIP, 0x180, 3, 0),
    OAM_ENTRY(96, 32, OAM_DIMS_8x16, OAM_NO_FLIP, 0x20a, 3, 0),
    OAM_ENTRY(96, -24, OAM_DIMS_8x32, OAM_NO_FLIP, 0x10a, 3, 0),
    OAM_ENTRY(96, 8, OAM_DIMS_8x32, OAM_NO_FLIP, 0x18a, 3, 0),
    OAM_ENTRY(-96, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x10b, 3, 0),
    OAM_ENTRY(-64, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x10c, 3, 0),
    OAM_ENTRY(24, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x10c, 3, 0),
    OAM_ENTRY(-32, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x16b, 3, 0),
    OAM_ENTRY(0, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x16f, 3, 0),
    OAM_ENTRY(-96, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x12b, 3, 0),
    OAM_ENTRY(-64, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x12b, 3, 0),
    OAM_ENTRY(32, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x12b, 3, 0),
    OAM_ENTRY(64, 40, OAM_DIMS_32x8, OAM_NO_FLIP, 0x12b, 3, 0),
    OAM_ENTRY(80, -24, OAM_DIMS_16x8, OAM_NO_FLIP, 0x108, 3, 0),
    OAM_ENTRY(48, -24, OAM_DIMS_32x8, OAM_NO_FLIP, 0x10c, 3, 0),
    OAM_ENTRY(-96, -16, OAM_DIMS_64x64, OAM_NO_FLIP, 0x121, 3, 0),
    OAM_ENTRY(-32, -16, OAM_DIMS_64x64, OAM_NO_FLIP, 0x121, 3, 0),
    OAM_ENTRY(32, -16, OAM_DIMS_64x64, OAM_NO_FLIP, 0x121, 3, 0),
};

static const u16 sEraseSramOam_CursorSelecting_Frame0[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x15a, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x15c, 4, 0),
    OAM_ENTRY(6, -17, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11d, 4, 0),
};

static const u16 sEraseSramOam_CursorSelecting_Frame1[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x15a, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x15c, 4, 0),
    OAM_ENTRY(8, -17, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11d, 4, 0),
};

static const u16 sEraseSramOam_CursorSelecting_Frame2[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x15a, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x15c, 4, 0),
    OAM_ENTRY(9, -17, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11d, 4, 0),
};

static const u16 sEraseSramOam_CursorSelecting_Frame3[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x117, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x119, 4, 0),
    OAM_ENTRY(9, -17, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11d, 4, 0),
};

static const u16 sEraseSramOam_CursorSelecting_Frame4[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x117, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x119, 4, 0),
    OAM_ENTRY(10, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x11e, 4, 0),
};

static const u16 sEraseSramOam_CursorSelecting_Frame5[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x117, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x119, 4, 0),
    OAM_ENTRY(11, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x13e, 4, 0),
};

static const u16 sEraseSramOam_CursorSelecting_Frame6[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x157, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x159, 4, 0),
    OAM_ENTRY(12, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x15d, 4, 0),
};

static const u16 sEraseSramOam_CursorSelecting_Frame7[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x157, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x159, 4, 0),
    OAM_ENTRY(13, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x15e, 4, 0),
};

static const u16 sEraseSramOam_CursorSelecting_Frame8[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x157, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x159, 4, 0),
    OAM_ENTRY(10, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x15f, 4, 0),
};

static const u16 sEraseSramOam_CursorSelecting_Frame9[OAM_DATA_SIZE(2)] = {
    2,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x11a, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11c, 4, 0),
};

static const u16 sEraseSramOam_PromptWindowNoSelected_Frame0[OAM_DATA_SIZE(4)] = {
    4,
    OAM_ENTRY(-72, -16, OAM_DIMS_32x16, OAM_NO_FLIP, 0x18, 2, 0),
    OAM_ENTRY(-40, -16, OAM_DIMS_32x16, OAM_NO_FLIP, 0x1c, 2, 0),
    OAM_ENTRY(16, -16, OAM_DIMS_32x16, OAM_NO_FLIP, 0x58, 5, 0),
    OAM_ENTRY(48, -16, OAM_DIMS_32x16, OAM_NO_FLIP, 0x5c, 5, 0),
};

static const u16 sEraseSramOam_PromptWindowYesSelected_Frame0[OAM_DATA_SIZE(4)] = {
    4,
    OAM_ENTRY(-72, -16, OAM_DIMS_32x16, OAM_NO_FLIP, 0x18, 5, 0),
    OAM_ENTRY(-40, -16, OAM_DIMS_32x16, OAM_NO_FLIP, 0x1c, 5, 0),
    OAM_ENTRY(16, -16, OAM_DIMS_32x16, OAM_NO_FLIP, 0x58, 2, 0),
    OAM_ENTRY(48, -16, OAM_DIMS_32x16, OAM_NO_FLIP, 0x5c, 2, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame12[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x18b, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x18d, 4, 0),
    OAM_ENTRY(10, -17, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11d, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame13[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x18e, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x190, 4, 0),
    OAM_ENTRY(11, -17, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11d, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame14[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x191, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x193, 4, 0),
    OAM_ENTRY(12, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x11e, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame15[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x194, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x196, 4, 0),
    OAM_ENTRY(11, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x11e, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame0[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x11a, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11c, 4, 0),
    OAM_ENTRY(10, -17, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11d, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame1[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x11a, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11c, 4, 0),
    OAM_ENTRY(11, -17, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11d, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame2[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x11a, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11c, 4, 0),
    OAM_ENTRY(12, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x11e, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame3[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x11a, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11c, 4, 0),
    OAM_ENTRY(11, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x11e, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame4[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x11a, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11c, 4, 0),
    OAM_ENTRY(10, -17, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11d, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame5[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x11a, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11c, 4, 0),
    OAM_ENTRY(11, -17, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11d, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame6[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x11a, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11c, 4, 0),
    OAM_ENTRY(12, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x11e, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame7[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(11, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x11e, 4, 0),
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x11a, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11c, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame8[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(10, -17, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11d, 4, 0),
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x11a, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11c, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame9[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(11, -17, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11d, 4, 0),
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x157, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x159, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame10[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(12, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x11e, 4, 0),
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x117, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x119, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame11[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(11, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x11e, 4, 0),
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x117, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x119, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame24[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x117, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x119, 4, 0),
    OAM_ENTRY(10, -17, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11d, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame25[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x117, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x119, 4, 0),
    OAM_ENTRY(11, -17, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11d, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame26[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x157, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x159, 4, 0),
    OAM_ENTRY(12, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x11e, 4, 0),
};

static const u16 sEraseSramOam_CursorIdle_Frame27[OAM_DATA_SIZE(3)] = {
    3,
    OAM_ENTRY(11, -9, OAM_DIMS_8x8, OAM_NO_FLIP, 0x11e, 4, 0),
    OAM_ENTRY(-12, -16, OAM_DIMS_16x16, OAM_NO_FLIP, 0x11a, 4, 0),
    OAM_ENTRY(4, -16, OAM_DIMS_8x16, OAM_NO_FLIP, 0x11c, 4, 0),
};

const struct FrameData sEraseSramOam_CursorIdle[29] = {
    [0] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame0,
        .timer = 4
    },
    [1] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame1,
        .timer = 4
    },
    [2] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame2,
        .timer = 4
    },
    [3] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame3,
        .timer = 4
    },
    [4] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame4,
        .timer = 4
    },
    [5] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame5,
        .timer = 4
    },
    [6] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame6,
        .timer = 4
    },
    [7] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame7,
        .timer = 4
    },
    [8] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame8,
        .timer = 4
    },
    [9] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame9,
        .timer = 4
    },
    [10] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame10,
        .timer = 4
    },
    [11] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame11,
        .timer = 4
    },
    [12] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame12,
        .timer = 4
    },
    [13] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame13,
        .timer = 4
    },
    [14] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame14,
        .timer = 4
    },
    [15] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame15,
        .timer = 4
    },
    [16] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame12,
        .timer = 4
    },
    [17] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame13,
        .timer = 4
    },
    [18] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame14,
        .timer = 4
    },
    [19] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame15,
        .timer = 4
    },
    [20] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame12,
        .timer = 4
    },
    [21] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame13,
        .timer = 4
    },
    [22] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame14,
        .timer = 4
    },
    [23] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame15,
        .timer = 4
    },
    [24] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame24,
        .timer = 4
    },
    [25] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame25,
        .timer = 4
    },
    [26] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame26,
        .timer = 4
    },
    [27] = {
        .pFrame = sEraseSramOam_CursorIdle_Frame27,
        .timer = 4
    },
    [28] = FRAME_DATA_TERMINATOR
};

const struct FrameData sEraseSramOam_CursorSelecting[11] = {
    [0] = {
        .pFrame = sEraseSramOam_CursorSelecting_Frame0,
        .timer = 2
    },
    [1] = {
        .pFrame = sEraseSramOam_CursorSelecting_Frame1,
        .timer = 2
    },
    [2] = {
        .pFrame = sEraseSramOam_CursorSelecting_Frame2,
        .timer = 1
    },
    [3] = {
        .pFrame = sEraseSramOam_CursorSelecting_Frame3,
        .timer = 1
    },
    [4] = {
        .pFrame = sEraseSramOam_CursorSelecting_Frame4,
        .timer = 2
    },
    [5] = {
        .pFrame = sEraseSramOam_CursorSelecting_Frame5,
        .timer = 2
    },
    [6] = {
        .pFrame = sEraseSramOam_CursorSelecting_Frame6,
        .timer = 2
    },
    [7] = {
        .pFrame = sEraseSramOam_CursorSelecting_Frame7,
        .timer = 2
    },
    [8] = {
        .pFrame = sEraseSramOam_CursorSelecting_Frame8,
        .timer = 1
    },
    [9] = {
        .pFrame = sEraseSramOam_CursorSelecting_Frame9,
        .timer = 4
    },
    [10] = FRAME_DATA_TERMINATOR
};

const struct FrameData sEraseSramOam_PromptWindowNoSelected[2] = {
    [0] = {
        .pFrame = sEraseSramOam_PromptWindowNoSelected_Frame0,
        .timer = UCHAR_MAX
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sEraseSramOam_PromptWindowYesSelected[2] = {
    [0] = {
        .pFrame = sEraseSramOam_PromptWindowYesSelected_Frame0,
        .timer = UCHAR_MAX
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sEraseSramOam_ConfirmWindowNoSelected[2] = {
    [0] = {
        .pFrame = sEraseSramOam_ConfirmWindowNoSelected_Frame0,
        .timer = UCHAR_MAX
    },
    [1] = FRAME_DATA_TERMINATOR
};

const struct FrameData sEraseSramOam_ConfirmWindowYesSelected[2] = {
    [0] = {
        .pFrame = sEraseSramOam_ConfirmWindowYesSelected_Frame0,
        .timer = UCHAR_MAX
    },
    [1] = FRAME_DATA_TERMINATOR
};


const u32 sEraseSramMenuObjectGfx[532] = INCBIN_U32("data/menus/erase_sram_menu_obj.gfx.lz");
const u32 sEraseSramMenuBackgroundGfx[5147] = INCBIN_U32("data/menus/erase_sram_menu_bg.gfx.lz");

const u32 sEraseSramMenuPromptEnglishGfx[185] = INCBIN_U32("data/menus/erase_sram_menu_prompt_english.gfx.lz");
const u32 sEraseSramMenuPromptFrenchGfx[187] = INCBIN_U32("data/menus/erase_sram_menu_prompt_french.gfx.lz");
const u32 sEraseSramMenuPromptGermanGfx[205] = INCBIN_U32("data/menus/erase_sram_menu_prompt_german.gfx.lz");
const u32 sEraseSramMenuPromptItalianGfx[221] = INCBIN_U32("data/menus/erase_sram_menu_prompt_italian.gfx.lz");
const u32 sEraseSramMenuPromptJapaneseGfx[245] = INCBIN_U32("data/menus/erase_sram_menu_prompt_japanese.gfx.lz");
const u32 sEraseSramMenuPromptSpanishGfx[208] = INCBIN_U32("data/menus/erase_sram_menu_prompt_spanish.gfx.lz");

const u32 sEraseSramMenuConfirmEnglishGfx[191] = INCBIN_U32("data/menus/erase_sram_menu_confirm_english.gfx.lz");
const u32 sEraseSramMenuConfirmFrenchGfx[209] = INCBIN_U32("data/menus/erase_sram_menu_confirm_french.gfx.lz");
const u32 sEraseSramMenuConfirmGermanGfx[222] = INCBIN_U32("data/menus/erase_sram_menu_confirm_german.gfx.lz");
const u32 sEraseSramMenuConfirmItalianGfx[201] = INCBIN_U32("data/menus/erase_sram_menu_confirm_italian.gfx.lz");
const u32 sEraseSramMenuConfirmJapaneseGfx[245] = INCBIN_U32("data/menus/erase_sram_menu_confirm_japanese.gfx.lz");
const u32 sEraseSramMenuConfirmSpanishGfx[204] = INCBIN_U32("data/menus/erase_sram_menu_confirm_spanish.gfx.lz");

const u32 sEraseSramMenuBoxTilemap[131] = INCBIN_U32("data/menus/erase_sram_menu_box.tm.lz");
const u32 sEraseSramMenuBackgroundTilemap[368] = INCBIN_U32("data/menus/erase_sram_menu_bg.tm.lz");

const u8 sEraseSramQuestionWindowNoSelectedOamId = ERASE_SRAM_OAM_ID_PROMPT_WINDOW_NO_SELECTED;
const u8 sEraseSramQuestionWindowYesSelectedOamId = ERASE_SRAM_OAM_ID_PROMPT_WINDOW_YES_SELECTED;
const u8 sEraseSramConfirmWindowNoSelectedOamId = ERASE_SRAM_OAM_ID_CONFIRM_WINDOW_NO_SELECTED;
const u8 sEraseSramConfirmWindowYesSelectedOamId = ERASE_SRAM_OAM_ID_CONFIRM_WINDOW_YES_SELECTED;

const u16 sEraseSramMenuSoundIds[ERASE_SRAM_SOUND_COUNT] = {
    [ERASE_SRAM_SOUND_NONE] = 0,
    [ERASE_SRAM_SOUND_CONFIRM] = SOUND_1FB,
    [ERASE_SRAM_SOUND_SELECT_YES] = SOUND_209,
    [ERASE_SRAM_SOUND_REFUSE] = 0,
    [ERASE_SRAM_SOUND_CURSOR] = SOUND_1FA
};

const u8 sEraseSramMenuCursorPosition[2][2] = {
    { 128, 96 },
    { 132, 92 }
};

const s8 sEraseSramMenuCursorPositionOffset[ERASE_SRAM_OPTION_COUNT][2] = {
    [ERASE_SRAM_OPTION_QUESTION_NO] = { -84, -2 },
    [ERASE_SRAM_OPTION_QUESTION_YES] = { 4, -2 },
    [ERASE_SRAM_OPTION_CONFIRM_NO] = { -84, 38 },
    [ERASE_SRAM_OPTION_CONFIRM_YES] = { 4, 38 }
};
