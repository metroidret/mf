#ifndef CUTSCENE_UTIL_H
#define CUTSCENE_UTIL_H

#include "types.h"

#include "structs/monologue.h"
#include "structs/misc_cutscene.h"

void CutsceneMonologueProcessCursor(struct MonologueOam* pOam);
boolu32 CutsceneMonologueProcessSpecialTextCharacters(void);
void CutsceneMonologueProcessText(void);
void unk_9cc4c(void);
void CutsceneMonologueFadeIn(void);
void CutsceneMonologueFadeOut(void);
void CutsceneMonologueProcessOam(void);
void CutsceneMonologueDrawAllOam(void);
void CutsceneMonologueDrawOam(struct MonologueOam* pOam);
void CutsceneMonologueResetOam(u8 slot);
void CutsceneElevatorMonologueProcessOam_Empty(struct MonologueOam* pOam);
void unk_9d0a0(void);
void unk_9d1c4(void);
void CutsceneMonologueDestroyOamOfType(u8 type);
void CutsceneFadeIn(void);
void CutsceneFadeOut(void);
void CutsceneDestroyOamOfType(u8 type);
void CutsceneProcessOam(void);
void CutsceneDrawAllOam(void);
void CutsceneDrawOam(struct MiscCutsceneOam* pOam);
void CutsceneProcessOam_Empty(struct MiscCutsceneOam* pOam);

#endif /* CUTSCENE_UTIL_H */
