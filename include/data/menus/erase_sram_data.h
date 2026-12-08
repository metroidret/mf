#ifndef ERASE_SRAM_DATA_H
#define ERASE_SRAM_DATA_H

#include "types.h"
#include "gba/memory.h"
#include "oam.h"

#include "constants/menus/erase_sram.h"

extern const u16 sEraseSramMenuObjectPal[7 * PAL_ROW];
extern const u16 sEraseSramMenuBackgroundPal[16 * PAL_ROW];

extern const struct FrameData sEraseSramOam_CursorIdle[29];
extern const struct FrameData sEraseSramOam_CursorSelecting[11];
extern const struct FrameData sEraseSramOam_PromptWindowNoSelected[2];
extern const struct FrameData sEraseSramOam_PromptWindowYesSelected[2];
extern const struct FrameData sEraseSramOam_ConfirmWindowNoSelected[2];
extern const struct FrameData sEraseSramOam_ConfirmWindowYesSelected[2];

extern const u32 sEraseSramMenuObjectGfx[532];
extern const u32 sEraseSramMenuBackgroundGfx[5147];

extern const u32 sEraseSramMenuPromptEnglishGfx[185];
extern const u32 sEraseSramMenuPromptFrenchGfx[187];
extern const u32 sEraseSramMenuPromptGermanGfx[205];
extern const u32 sEraseSramMenuPromptItalianGfx[221];
extern const u32 sEraseSramMenuPromptJapaneseGfx[245];
extern const u32 sEraseSramMenuPromptSpanishGfx[208];

extern const u32 sEraseSramMenuConfirmEnglishGfx[191];
extern const u32 sEraseSramMenuConfirmFrenchGfx[209];
extern const u32 sEraseSramMenuConfirmGermanGfx[222];
extern const u32 sEraseSramMenuConfirmItalianGfx[201];
extern const u32 sEraseSramMenuConfirmJapaneseGfx[245];
extern const u32 sEraseSramMenuConfirmSpanishGfx[204];

extern const u32 sEraseSramMenuBoxTilemap[131];
extern const u32 sEraseSramMenuBackgroundTilemap[368];

extern const u8 sEraseSramQuestionWindowNoSelectedOamId;
extern const u8 sEraseSramQuestionWindowYesSelectedOamId;
extern const u8 sEraseSramConfirmWindowNoSelectedOamId;
extern const u8 sEraseSramConfirmWindowYesSelectedOamId;

extern const u16 sEraseSramMenuSoundIds[ERASE_SRAM_SOUND_COUNT];

extern const u8 sEraseSramMenuCursorPosition[2][2];

extern const s8 sEraseSramMenuCursorPositionOffset[ERASE_SRAM_OPTION_COUNT][2];

#endif /* ERASE_SRAM_DATA_H */
