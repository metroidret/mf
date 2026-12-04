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
    u8 unk_15;
    boolu32 isDrawn : 1;
    u32 affineMode : 2;
    u32 unk_16_3 : 2;
    u32 unk_16_5 : 1;
    u8 unk_17;
    u32 unk_18_0 : 2;
    u32 priority : 2;
    u32 unk_18_4 : 4;
    u8 unk_19[3];
    const struct FrameData* pOam;
    MiscCutsceneOamFunc_T pFunction;
};

struct MiscCutsceneData {
    u16 stage;
    u8 unk_2[6];
    u16 timer;
    bools16 palTransferFlag;
    s16 palIndex;
    u8 unk_E[2];
    u8 subStage;
    u8 palTimer;
    u8 unk_12[6];
    struct MiscCutsceneOam oam[16];
};

#endif /* MISC_CUTSCENE_STRUCT_H */
