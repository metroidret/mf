#include "data/sprites/gunship_end.h"
#include "macros.h"

const s16 sGunshipEnd_WaitingToEnter_YVelocity[114] = {
    0, 0, 0, 0,
    1, 0, 1, 0,
    1, 0, 1, 0,
    1, 0, 0, 1,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    -1, 0, -1, 0,
    -1, 0, -1, 0,
    -1, 0, 0, -1,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    0, 0, 0, 0,
    SHORT_MAX, 0, 1, 0,
    0, 1, 0, 1,
    0, 0, 1, 0,
    1, 0, 0, 1,
    0, 0, 0, 1,
    0, 0, 0, 0,
    0, 0, -1, 0,
    0, -1, 0, -1,
    0, 0, -1, 0,
    -1, 0, 0, -1,
    0, 0, -1, 0,
    0, 0, 0, 0,
    0, SHORT_MAX
};
const s16 sGunshipEnd_VerticalHoverOffset[96] = {
    0, -1, 0, 0,
    -1, 0, -1, 0,
    -1, 0, -1, 0,
    -1, 0, -1, -1,
    -1, -1, 0, -1,
    0, -1, 0, -1,
    0, -1, 0, -1,
    0, 0, -1, 0,
    0, 1, 0, 0,
    1, 0, 1, 0,
    1, 0, 1, 0,
    1, 0, 1, 1,
    1, 1, 1, 1,
    1, 1, 1, 1,
    2, 2, 2, 2,
    2, 2, 2, 2,
    1, 1, 1, 1,
    1, 1, 1, 1,
    0, 1, 0, 1,
    0, 0, 1, 0,
    0, 0, 1, 0,
    0, 1, 0, 0,
    1, 0, 0, 1,
    0, 0, 0, SHORT_MAX
};
const u8 sGunshipEnd_Rotation[12] = {
    1, 1, 2, 2,
    3, 3, 4, 4,
    4, 4, 4, 4
};
const u16 sGunshipEnd_ApproachScaling[32] = {
    0x90, 0x94, 0x98, 0x9B,
    0xA0, 0xA4, 0xA8, 0xAB,
    0xB0, 0xB4, 0xB8, 0xBB,
    0xC0, 0xC4, 0xC8, 0xCB,
    0xD0, 0xD4, 0xD8, 0xDB,
    0xE0, 0xE4, 0xE8, 0xEB,
    0xF0, 0xF4, 0xF8, 0xFB,
    0x100, 0x100, 0x100, 0x100
};
const u16 sGunshipEnd_TakeoffScaling[68] = {
    0x100, 0x104, 0x108, 0x10B,
    0x110, 0x114, 0x118, 0x11B,
    0x120, 0x124, 0x128, 0x12B,
    0x130, 0x134, 0x138, 0x13B,
    0x140, 0x144, 0x148, 0x14B,
    0x150, 0x154, 0x158, 0x15B,
    0x160, 0x164, 0x168, 0x16B,
    0x170, 0x174, 0x178, 0x17B,
    0x180, 0x184, 0x188, 0x18B,
    0x190, 0x194, 0x198, 0x19B,
    0x1A0, 0x1A4, 0x1A8, 0x1AB,
    0x1B0, 0x1B4, 0x1B8, 0x1BB,
    0x1C0, 0x1C4, 0x1C8, 0x1CB,
    0x1D0, 0x1D4, 0x1D8, 0x1DB,
    0x1E0, 0x1E4, 0x1E8, 0x1EB,
    0x1EB, 0x1EB, 0x1EB, 0x1EB,
    0x1EB, 0x1EB, 0x1EB, 0x1EB
};

static const u8 sBlob_39ad58_39f4b0[] = INCBIN_U8("data/Blob_39ad58_39f4b0.bin");
