#include "data/menus/status_screen_data.h"
#include "macros.h"

const u8 sStatusScreenSectionPositions[STATUS_SECTION_COUNT][5] = {
    [STATUS_SECTION_BEAM] = {
        [0] = 5,
        [1] = 5,
        [2] = 1,
        [3] = 8,
        [4] = STATUS_SECTION_BEAM
    },
    [STATUS_SECTION_MISSILE] = {
        [0] = 13,
        [1] = 13,
        [2] = 1,
        [3] = 8,
        [4] = STATUS_SECTION_MISSILE
    },
    [STATUS_SECTION_BOMB] = {
        [0] = 5,
        [1] = 5,
        [2] = 19,
        [3] = 28,
        [4] = STATUS_SECTION_BOMB
    },
    [STATUS_SECTION_SUIT] = {
        [0] = 8,
        [1] = 8,
        [2] = 19,
        [3] = 28,
        [4] = STATUS_SECTION_SUIT
    },
    [STATUS_SECTION_MISC] = {
        [0] = 12,
        [1] = 12,
        [2] = 19,
        [3] = 28,
        [4] = STATUS_SECTION_MISC
    },
    [STATUS_SECTION_ENERGY_CURRENT] = {
        [0] = 3,
        [1] = 3,
        [2] = 2,
        [3] = 5,
        [4] = STATUS_SECTION_ENERGY_CURRENT
    },
    [STATUS_SECTION_ENERGY_MAX] = {
        [0] = 3,
        [1] = 3,
        [2] = 7,
        [3] = 10,
        [4] = STATUS_SECTION_ENERGY_MAX
    },
    [STATUS_SECTION_MISSILES_CURRENT] = {
        [0] = 3,
        [1] = 3,
        [2] = 13,
        [3] = 15,
        [4] = STATUS_SECTION_MISSILES_CURRENT
    },
    [STATUS_SECTION_MISSILES_MAX] = {
        [0] = 3,
        [1] = 3,
        [2] = 17,
        [3] = 19,
        [4] = STATUS_SECTION_MISSILES_MAX
    },
    [STATUS_SECTION_POWER_BOMBS_CURRENT] = {
        [0] = 3,
        [1] = 3,
        [2] = 22,
        [3] = 24,
        [4] = STATUS_SECTION_POWER_BOMBS_CURRENT
    },
    [STATUS_SECTION_POWER_BOMBS_MAX] = {
        [0] = 3,
        [1] = 3,
        [2] = 26,
        [3] = 28,
        [4] = STATUS_SECTION_POWER_BOMBS_MAX
    }
};

const u8 sStatusScreenSectionSourcePositions[7][5] = {
    [STATUS_SECTION_BEAM] = {
        [0] = 21,
        [1] = 27,
        [2] = 1,
        [3] = 8,
        [4] = STATUS_SECTION_BEAM
    },
    [STATUS_SECTION_MISSILE] = {
        [0] = 21,
        [1] = 25,
        [2] = 9,
        [3] = 16,
        [4] = STATUS_SECTION_MISSILE
    },
    [STATUS_SECTION_BOMB] = {
        [0] = 28,
        [1] = 30,
        [2] = 1,
        [3] = 10,
        [4] = STATUS_SECTION_BOMB
    },
    [STATUS_SECTION_SUIT] = {
        [0] = 21,
        [1] = 24,
        [2] = 19,
        [3] = 28,
        [4] = STATUS_SECTION_SUIT
    },
    [STATUS_SECTION_MISC] = {
        [0] = 25,
        [1] = 31,
        [2] = 19,
        [3] = 28,
        [4] = STATUS_SECTION_MISC
    },
    [STATUS_SECTION_ENERGY_CURRENT] = {
        [0] = 0,
        [1] = 0,
        [2] = 0,
        [3] = 0,
        [4] = 0
    },
    [STATUS_SECTION_ENERGY_MAX] = {
        [0] = 0,
        [1] = 0,
        [2] = 0,
        [3] = 0,
        [4] = 0
    }
};

const u8 sStatusScreenAmmoPositions[3][4] = {
    [0] = {
        [0] = 28,
        [1] = 29,
        [2] = 11,
        [3] = 18
    },
    [1] = {
        [0] = 2,
        [1] = 3,
        [2] = 12,
        [3] = 19
    },
    [2] = {
        [0] = 2,
        [1] = 3,
        [2] = 21,
        [3] = 28
    }
};

static const u8 sBlob_5821e2_58225c[] = INCBIN_U8("data/Blob_5821e2_58225c.bin");
