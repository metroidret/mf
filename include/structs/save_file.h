#ifndef SAVE_FILE_STRUCT_H
#define SAVE_FILE_STRUCT_H

#include "types.h"
#include "gba/memory.h"

#define EWRAM_SRAM (EWRAM_BASE + 0x38000)
#define SRAM_HEADER_SIZE 0x80
#define SRAM_FULL_HEADER_SIZE (SRAM_HEADER_SIZE * 2)
#define SAVE_FILE_COUNT 3

struct SaveFile {
    u8 todo[0x1200];
};

extern u8 gMostRecentSaveFile;

struct SaveFileInfo {
    boolu8 exists;
    boolu8 corruptionFlag;
    u8 currentArea;
    u8 currentEvent;
    u16 currentEnergy;
    u16 maxEnergy;
    u16 currentMissiles;
    u16 maxMissiles;
    u8 unk_C;
    u8 igtHours;
    u8 igtMinutes;
    u8 unk_F;
    bools8 completedGame;
    bools8 introPlayed;
    u8 unk_12[2];
};

#endif /* SAVE_FILE_STRUCT_H */
