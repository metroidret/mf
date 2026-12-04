#ifndef NAV_CONVERSATION_DATA_H
#define NAV_CONVERSATION_DATA_H

#include "types.h"
#include "gba/memory.h"
#include "structs/menus/pause_screen.h"
#include "constants/menus/pause_screen.h"
#include "constants/navigation.h"

extern const struct NavConversationPopUp sNavConversationPopUp_Empty;

extern const u8 sNavConversationTextBoxCursorYPositions[NAV_TEXT_BOX_COUNT][2];

extern const struct NavTargetLocationInfo sNavTargetLocationInfo[33];

extern const u8 sNavTargetOamIds[TARGET_DIR_COUNT];
extern const u8 sNavConversationPortraitOamIds[6][3];

extern const u8 sNavConversationMosaicTarget;

extern const struct NavPopUpGraphicsInfo sNavPopUpGraphicsInfo[5];

extern const struct NavConversationPopUpSet sNavConversationPopUpSets[NAV_POP_UP_CONV_COUNT];

extern const u16 sMinimapNormalTileAnimatedColors[1 * PAL_ROW];
extern const u16 sMinimapHiddenTileAnimatedColors[1 * PAL_ROW];
extern const u16 sMinimapUnusedTileAnimatedColors[1 * PAL_ROW];

extern const u16 sNavConversationRoomAnimatedPal[4 * PAL_ROW];
extern const u16 sNavConversationShipAnimatedPal[8 * PAL_ROW];

extern const u8 sMinimapTileAnimatedColorDurations[4];
extern const u8 sNavConversationRoomAnimatedPalDurations[4];
extern const u8 sNavConversationShipAnimatedPalDurations[8];

extern const u16 sSamusCloseUpPal[16 * PAL_ROW];

extern const u32 sSamusCloseUpGfx[3831];

extern const u32 sSamusCloseUpTilemap1[358];
extern const u32 sSamusCloseUpTilemap2[358];
extern const u32 sSamusCloseUpTilemap3[358];
extern const u32 sSamusCloseUpTilemap4[358];

extern const u16 sBslDiagramTargetPal[16 * PAL_ROW];

extern const struct BslDiagram sBslDiagram_Empty;

#endif /* NAV_CONVERSATION_DATA_H */
