#ifndef MONOLOGUE_STRUCT_H
#define MONOLOGUE_STRUCT_H

#include "types.h"

#define MONOLOGUE_TEXT_TILES_PER_LINE 28
#define MONOLOGUE_TEXT_LINES 9

struct MonologueOam;
typedef void (*MonologueOamFunc_T)(struct MonologueOam*);

struct MonologueOam {
    s16 xPosition;
    s16 yPosition;
    u8 type;
    boolu8 isDrawn;
    u8 currentAnimationFrame;
    u8 animationDurationCounter;
    u8 timer;
    u8 stage;
    u8 objMode;
    u8 priority;
    boolu8 xFlip;
    u8 palette;
    u16 tile;
    const struct FrameData* pOam;
    MonologueOamFunc_T pFunction;
};

struct MonologueData {
    u16 textTileX;
    u16 textTileY;
    u16 unk_4;
    u16 unk_6;
    u16 stage;
    u16 monologueId;
    const u16* pText;
    u16 unk_10;
    u16 unk_12;
    u16 unk_14;
    u8 fadeTimer;
    u8 unk_17;
    u8 indent;
    u8 unk_19[3];
    s8 charPalOffsets1[MONOLOGUE_TEXT_TILES_PER_LINE * MONOLOGUE_TEXT_LINES];
    u8 charPalOffsets2[MONOLOGUE_TEXT_TILES_PER_LINE * MONOLOGUE_TEXT_LINES];
    struct MonologueOam oam[5];
};

#endif /* MONOLOGUE_STRUCT_H */
