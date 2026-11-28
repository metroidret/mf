#ifndef RESTRICTED_LAB_DETACHING_CUTSCENE_H
#define RESTRICTED_LAB_DETACHING_CUTSCENE_H

#include "macros.h"

#include "structs/misc_cutscene.h"

boolu32 CutsceneRestrictedLabDetaching(void);
void CutsceneRestrictedLabDetachingInit(void);
boolu32 CutsceneRestrictedLabDetachingProcess(void);
void CutsceneRestrictedLabDetachingProcessFallingLab(struct MiscCutsceneOam* pOam);
u8 CutsceneRestrictedLabDetachingSetupOam(u8 type, s16 xPosition, s16 yPosition);
void CutsceneRestrictedLabDetachingProcessBslPart(struct MiscCutsceneOam* pOam);
void CutsceneRestrictedLabDetachingProcessScrolling(struct MiscCutsceneOam* pOam);
void unk_9ba50(struct MiscCutsceneOam* pOam);
void unk_9bac0(struct MiscCutsceneOam* pOam);
void unk_9bb30(struct MiscCutsceneOam* pOam);
void unk_9bc04(struct MiscCutsceneOam* pOam);
void unk_9bcdc(struct MiscCutsceneOam* pOam);
void unk_9bd24(struct MiscCutsceneOam* pOam);
void unk_9bdf8(struct MiscCutsceneOam* pOam);
void unk_9be8c(struct MiscCutsceneOam* pOam);
void unk_9bf54(struct MiscCutsceneOam* pOam);
void unk_9bfb8(struct MiscCutsceneOam* pOam);
void unk_9c04c(struct MiscCutsceneOam* pOam);
u8 unk_9c080(u8 type, s16 xPosition, s16 yPosition, s16 arg3);
u8 unk_9c0b4(u8 type, s16 xPosition, s16 yPosition, s16 arg3, s16 arg4);
void CutsceneRestrictedLabDetachingGetPositionOfOamByType(u8 type, s16* pXPosition, s16* pYPosition);
void CutsceneRestrictedLabDetachingVBlank(void);
void unk_9c1bc(void);

#endif /* RESTRICTED_LAB_DETACHING_CUTSCENE_H */
