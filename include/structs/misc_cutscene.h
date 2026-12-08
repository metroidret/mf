#ifndef MISC_CUTSCENE_STRUCT_H
#define MISC_CUTSCENE_STRUCT_H

#include "types.h"

struct MiscCutsceneOam;
typedef void (*MiscCutsceneOamFunc_T)(struct MiscCutsceneOam*);

struct MiscCutsceneOam {
    s16 xPosition;
    s16 yPosition;
    s16 scaling;
    s16 workX;
    s16 workY;
    s16 work0;
    s16 work1;
    u16 work2;
    u8 type;
    u8 currentAnimationFrame;
    u8 animationDurationCounter;
    u8 timer;
    u8 stage;
    u8 rotation;
    boolu32 isDrawn : 1;
    u32 affineMode : 2;
    u32 objMode : 2;
    u32 mosaic : 1;
    boolu32 xFlip : 1;
    boolu32 yFlip : 1;
    u32 tile : 10;
    u32 priority : 2;
    u32 palette : 4;
    u8 padding[3];
    const struct FrameData* pOam;
    MiscCutsceneOamFunc_T pFunction;
};

struct MiscCutsceneData {
    u16 stage;
    u8 unk_2[6];
    u16 timer;
    bools16 palTransferFlag;
    s16 palIndex;
    u16 unk_E;
    u8 subStage;
    u8 palTimer;
    u8 processedOamCount;
    u8 unk_13[5];
    struct MiscCutsceneOam oam[16];
};

#endif /* MISC_CUTSCENE_STRUCT_H */
