#ifndef SPECIAL_CUTSCENE_H
#define SPECIAL_CUTSCENE_H

#include "types.h"

#include "structs/cutscene.h"

boolu32 NewFileIntroCheckMonologueEnded(void);
boolu32 EndingCheckMonologueEnded(void);
void SpecialCutsceneProcessMonologue(void);
void SpecialCutsceneProcessMonologueTextColorFade(void);
boolu32 EndingProcessAdamText(void);
boolu32 IntroProcessText(void);
boolu32 NewFileIntroProcessAdamText(void);
void Dma3Transfer32_Unused(void* src, void* dst, u16 transferSize, u16 transferCount);
void TitleIntroSidewaysBslShipCopyTilemapSlice(void* src, void* dst, u16 transferSize, u16 transferCount);
void Dma3Clear_Unused(void* dst, u16 size, u16 count);
void unk_98a04(void);
void NewFileIntroSamusGettingCuredSetupWindow(void);
void SpecialCutsceneFadeIn(void);
void SpecialCutsceneFadeOut(void);
void NewFileIntroProcessNextPageArrow(struct SpecialCutsceneOam* pOam);
void SpecialCutsceneClearOam(void);
void SpecialCutsceneEnableOam(void);
void SpecialCutsceneDestroyOamOfType(u8 type);
void SpecialCutsceneProcessOam(void);
void SpecialCutsceneDrawAllOam(void);
void SpecialCutsceneDrawOam(struct SpecialCutsceneOam* pOam);
void NewFileIntroInit(void);
u8 SpecialCutsceneGetRandomNumber(void);
void NewFileIntroVBlank(void);
void SpecialCutsceneInitVBlank(void);

#endif /* SPECIAL_CUTSCENE_H */
