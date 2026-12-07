#ifndef CUTSCENE_STRUCT_H
#define CUTSCENE_STRUCT_H

#include "types.h"

#include "structs/monologue.h" // For monologue text defines

#define CUTSCENE_PALETTE_TRANSFER_1_FLAG    CUTSCENE_DATA.charPalOffsets2[0]
#define CUTSCENE_PALETTE_TRANSFER_1_ROW     CUTSCENE_DATA.charPalOffsets2[1]
#define CUTSCENE_PALETTE_TRANSFER_2_FLAG    CUTSCENE_DATA.charPalOffsets2[28]
#define CUTSCENE_PALETTE_TRANSFER_2_ROW     CUTSCENE_DATA.charPalOffsets2[29]
#define CUTSCENE_PALETTE_TRANSFER_3_FLAG    CUTSCENE_DATA.charPalOffsets2[56]
#define CUTSCENE_PALETTE_TRANSFER_3_ROW     CUTSCENE_DATA.charPalOffsets2[57]
#define CUTSCENE_SHIP_LANDING_UNUSED_UNK0   CUTSCENE_DATA.charPalOffsets2[224]
#define CUTSCENE_SHIP_LANDING_UNUSED_UNK1   CUTSCENE_DATA.charPalOffsets2[225]
#define CUTSCENE_WINDOW_RADIUS              CUTSCENE_DATA.charPalOffsets2[227]
#define CUTSCENE_WINDOW_CENTER_X            CUTSCENE_DATA.charPalOffsets2[228]
#define CUTSCENE_WINDOW_CENTER_Y            CUTSCENE_DATA.charPalOffsets2[229]

struct SpecialCutsceneOam {
    s16 spawnX;
    s16 spawnY;
    s16 unk_4;
    s16 scaling;
    s16 unk_8;
    u16 unk_A;
    s16 xPosition;
    s16 yPosition;
    u8 type;
    u8 currentAnimationFrame;
    u8 animationDurationCounter;
    u8 timer;
    u8 stage;
    u8 rotation;
    u8 unk_16;
    u8 unk_17;
    boolu32 isDrawn : 1;
    u32 affineMode : 2;
    u32 objMode : 2;
    u32 mosaic : 1;
    u32 xFlip : 1;
    u32 yFlip : 1;
    u32 tileNumber : 10;
    u32 priority : 2;
    u32 palette : 4;
    u8 unk_1B;
    const struct FrameData* pOam;
    void (*pFunction)(struct SpecialCutsceneOam*);
};

struct CutsceneData {
    const u16* pText;
    const u16* pText2;
    u16 stage;
    u16 unk_A;
    u16 textTileX;
    u16 textTileY;
    u16 textTileStartX;
    u16 textTileStartY;
    s8 charPalOffsets1[MONOLOGUE_TEXT_TILES_PER_LINE * MONOLOGUE_TEXT_LINES];
    u8 charPalOffsets2[MONOLOGUE_TEXT_TILES_PER_LINE * MONOLOGUE_TEXT_LINES];
    u16 unk_20C;
    u16 unk_20E;
    u16 timer;
    u8 indent;
    u8 unk_213;
    u8 subStage;
    u8 numberOfProcessedOam;
    s8 unk_216;
    s8 unk_217;
    u8 unk_218;
    u8 unk_219[3];
    struct SpecialCutsceneOam oam[20];
    u8 hBlankCode[80];
    u8* hBlankCodePointer;
};

extern u8 gCutsceneOamAffineIndex;

union SpecialCutsceneRandomNumber {
    u16 whole;
    u8 split[2];
};

extern union SpecialCutsceneRandomNumber gSpecialCutsceneRandomNumber;

#endif /* CUTSCENE_STRUCT_H */
