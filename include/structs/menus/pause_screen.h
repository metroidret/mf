#ifndef PAUSE_SCREEN_MENU_STRUCTS_H
#define PAUSE_SCREEN_MENU_STRUCTS_H

#include "types.h"
#include "constants/menus/pause_screen.h"
#include "constants/navigation.h"

#define PAUSE_SCREEN_SUB_STATE PAUSE_SCREEN_DATA.subState
#define NAV_CONV_POP_UP_DATA PAUSE_SCREEN_DATA.navConvPopUp
#define BSL_DIAGRAM_DATA PAUSE_SCREEN_DATA.bslDiagram

struct MenuOam {
    s16 yPosition;
    s16 xPosition;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 unk_7;
    u8 animationDurationCounter;
    u8 currentAnimationFrame;
    u8 oamId;
    u8 priority:2;
    u8 objMode:2;
    u8 ended:1;
    u8 notDrawn:1;
    u8 exists:2;
};

struct PauseScreenSubState {
    u8 state;
};

struct NavConversationPopUp {
    const u8* pGraphics;
    u8 stage;
    u8 popUpSlot;
    u8 popUpId;
    u8 timer;
    u8 animation;
    u8 paletteFade;
};

struct BslDiagram {
    u8 state;
    boolu8 rotating;
    u8 rotationTimer;
    u8 unk_3; // Unused
    s8 angleIndex;
    s8 targetAngle;
    s8 rotationDirection;
    u8 paletteRow;
    u8 paletteTimer;
    u8 targetLocation;
    u8 targetMarkerState;
    u8 unk_b[5]; // Unused
};

struct PauseScreenData {
    u8 screenType;
    u8 objectiveTextBoxStage;
    u8 enableDebug;
    u16 navConvStatus;
    u8 timer;
    u8 subMenuStage;
    u8 scrollToTargetTimer;
    u8 scrollToTargetStage;
    u8 popUpTimer;
    u8 popUpStage;
    u16 textCharIndex;
    u16 textWork[2][NAV_TEXT_BOX_COUNT];
    u8 navConvCharacterWidth;
    u8 navSpeaker;
    u8 textBox;
    u8 textCursorOamIndex;
    boolu8 ignoreHeldInput;
    u8 navPortrait;
    u8 navConvMode;
    u8 textSpeed;
    u8 textColor;
    u8 textDelayTimer;
    u8 objectiveCharTimer;
    u8 objectiveCharIndex;
    u16 navConvTextIndent;
    u8 objectivePromptStage;
    u8 objectivePromptSelection;
    struct PauseScreenSubState subState;
    struct MenuOam oam[PAUSE_OAM_IDX_COUNT];
    u8 navTargetX;
    u8 navTargetY;
    u8 navTargetArea;
    u8 navTargetState;
    u8 mapX;
    u8 mapY;
    u8 currentArea;
    u8 navTargetTextDirection;
    struct NavConversationPopUp navConvPopUp;
    u8 conversationNumber;
    boolu8 conversationOnRepeat;
    u8 unk_222;
    u8 unk_223;
    u8 minimapTileColorIndex;
    u8 minimapTileColorTimer;
    u8 unk_226;
    u8 unk_227;
    u8 popUpColorIndex;
    u8 popUpColorTimer;
    u8 unk_22A;
    u8 unk_22B;
    u8 bgAnimatedPalRow;
    u8 bgAnimatedPalTimer;
    u8 unk_22E;
    u8 unk_22F;
    u8 downloadMapTimer;
    u8 downloadMapStage;
    u8 downloadMapScanLineRow;
    u8 downloadMapCurrentRow;
    u8 downloadMapTrailingLine;
    u8 unk_235;
    u8 unk_236;
    u8 unk_237;
    u8 bottomTextBoxOamStage;
    u8 bottomTextBoxOamTimer;
    u8 unk_23A;
    u8 unk_23B;
    u8 topTextBoxOamStage;
    u8 topTextBoxOamTimer;
    u8 unk_23E;
    u8 unk_23F;
    struct BslDiagram bslDiagram;
    u8 transitionFlags;
    u8 transitionStage;
    u8 transitionTimer;
    u8 window1Size;
    s8 mapRightBorder;
    s8 mapLeftBorder;
    s8 mapTopBorder;
    s8 mapBottomBorder;
    s8 mapViewX;
    s8 mapViewY;
    s8 mapRightEdge;
    s8 mapLeftEdge;
    s8 mapTopEdge;
    s8 mapBottomEdge;
    u8 canScrollRight;
    u8 canScrollLeft;
    u8 canScrollUp;
    u8 canScrollDown;
    u8 unk_262;
    u8 unk_263;
    boolu8 closeUpActive;
    u8 closeUpStage;
    u8 closeUpTimer;
    u8 unk_267;
    u16 dispcnt;
    u16 dispcntBackup;
    u16 bg3CntBackup;
    u16 bg2CntBackup;
    u16 bldcntBackup;
    u16 bldalphaBackup;
    u8 tankDisplayMode;
    u8 maxEnergyTanks;
    u8 currentEnergyTanks;
    u8 maxMissileTanks;
    u8 currentMissileTanks;
    u8 maxPowerBombTanks;
    u8 currentPowerBombTanks;
    u8 totalEnergyTanks;
    u8 currentTotalEnergyTanks;
    u8 totalMissileTanks;
    u8 currentTotalMissileTanks;
    u8 totalPowerBombTanks;
    u8 currentTotalPowerBombTanks;
    u8 unk_281;
    u8 unk_282;
    u8 unk_283;
    u8 lastDrawnIgtMinutes;
};

struct MaintainedInput {
    u8 delay;
    u8 set;
};

struct NavTargetLocationInfo {
    s8 conversationNumber;
    u8 navTargetLocation;
    u8 mapX;
    u8 mapY;
    u8 targetTextDirection;
};

struct NavPopUpGraphicsInfo {
    const u8 (*pAnimation)[2];
    u8 frameCount;
    const u16* pPalette;
    const u16* pAnimColors;
    u8 animColorDelay;
    u8 tileRowCount:4;
    u8 vramRowOffset:4;
    u8 rowSize:4;
    u8 unk_12_4:4;
    const u32* pGraphics;
};

struct NavConversationPopUpSet {
    s8 conversationNumber;
    u8 popUp1;
    u8 popUp2;
    u8 popUp3;
};

#ifdef USE_EWRAM_SYMBOLS
extern u16 gPauseScreenBg0[0x400];
extern u16 gPauseScreenSleepTilemap[0x800];
#else // !USE_EWRAM_SYMBOLS
#define gPauseScreenBg0 CAST_TO_ARRAY(u16, [0x400], EWRAM_BASE + 0xF800)
#define gPauseScreenSleepTilemap CAST_TO_ARRAY(u16, [0x800], EWRAM_BASE + 0x10000)
#endif // USE_EWRAM_SYMBOLS

extern u8 gNavTargetLocation;
extern u8 gNavTargetArea;

extern struct MaintainedInput gMaintainedInput;

#endif /* PAUSE_SCREEN_MENU_STRUCTS_H */
