#ifndef FILE_SELECT_STRUCT_H
#define FILE_SELECT_STRUCT_H

#include "types.h"

#include "structs/save_file.h"

struct FileSelectOam {
    s16 xPosition;
    s16 yPosition;
    u8 type;
    boolu8 isDrawn;
    u8 currentAnimationFrame;
    u8 animationDurationCounter;
    u8 unused1;
    u8 stage;
    u8 objMode;
    u8 priority;
    boolu8 xFlip;
    u8 palette;
    u16 tile;
    u8 unused2[4];
    const struct FrameData* pOam;
    void (*pFunction)(struct FileSelectOam* pOam);
};

struct FileSelectData {
    u16 textTileX;
    u16 textTileY;
    const u16* pText;
    u16 textId;
    s16 inputStage;
    u8 timer;
    u8 helmetPosition;
    u8 cursorPosition;
    u8 fileCopyTargetSlot;
    u8 secondaryCursorPosition;
    u8 dispcntAction;
    s8 inputExitCode;
    u8 indent;
    u8 corruptedFileProcessingStage;
    u8 corruptedFileSlot;
    struct FileSelectOam oam[23];
    struct SaveFileInfo fileInfo;
};

#endif /* FILE_SELECT_STRUCT_H */
