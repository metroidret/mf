#include "data/common_bgs.h"
#include "macros.h"
#include "gba/display.h"

const u32 sBg3_SectorElevatorRoom[171] = {
    BGCNT_SIZE_256x512,
    _INCBIN_U32("data/common/sector_elevator_room_bg3.tm.lz")
};

const u32 sBg0_SaXChaseRoomSpotlight[168] = {
    BGCNT_SIZE_512x256,
    _INCBIN_U32("data/common/sax_chase_room_spotlight_bg0.tm.lz")
};

const u32 sBg3_SaXChaseRoom[210] = {
    BGCNT_SIZE_512x256,
    _INCBIN_U32("data/common/sax_chase_room_bg3.tm.lz")
};

const u32 sBg3_SectorFirstRoom[277] = {
    BGCNT_SIZE_512x256,
    _INCBIN_U32("data/common/sector_first_room_bg3.tm.lz")
};

const u32 sBg0_MeltdownRedFlash[64] = {
    BGCNT_SIZE_256x256,
    _INCBIN_U32("data/common/meltdown_red_flash_bg0.tm.lz")
};

const u32 sBg0_GreenHexSpotlight[168] = {
    BGCNT_SIZE_512x256,
    _INCBIN_U32("data/common/green_hex_spotlight_bg0.tm.lz")
};

const u32 sBg3_GreenHex[217] = {
    BGCNT_SIZE_512x256,
    _INCBIN_U32("data/common/green_hex_bg3.tm.lz")
};

const u32 sBg3_PurpleAndGreenPillars[208] = {
    BGCNT_SIZE_256x512,
    _INCBIN_U32("data/common/purple_and_green_pillars_bg3.tm.lz")
};

const u32 sBg3_FakeChozoStatueRoom[355] = {
    BGCNT_SIZE_512x256,
    _INCBIN_U32("data/common/fake_chozo_statue_room_bg3.tm.lz")
};

const u32 sBg3_GreenPipes[383] = {
    BGCNT_SIZE_512x256,
    _INCBIN_U32("data/common/green_pipes_bg3.tm.lz")
};
