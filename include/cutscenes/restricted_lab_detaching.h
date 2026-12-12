#ifndef RESTRICTED_LAB_DETACHING_CUTSCENE_H
#define RESTRICTED_LAB_DETACHING_CUTSCENE_H

#include "macros.h"

#include "structs/misc_cutscene.h"

#define CUTSCENE_RESTRICTED_LAB_DETACHING_KILL_OAM_OUTSIDE_BOUNDS(left, right, lower, upper)                            \
{                                                                                                                       \
    if (pOam->xPosition < (left) || pOam->xPosition > (right) || pOam->yPosition < (lower) || pOam->yPosition > (upper))\
    {                                                                                                                   \
        pOam->type = RESTRICTED_LAB_DETACHING_OAM_TYPE_NONE;                                                            \
        pOam->isDrawn = FALSE;                                                                                          \
    }                                                                                                                   \
}

MAKE_ENUM(u8, RestrictedLabDetachingOamType) {
    RESTRICTED_LAB_DETACHING_OAM_TYPE_NONE,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_SIDE_1,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_SIDE_2,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_LAB_DETACHING,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_SCROLLER,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_DEBRIS_1_UNUSED,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_DEBRIS_2_UNUSED,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_FAR_UNUSED,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_LAB_FALLING_BELOW_UNUSED,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_BELOW_UNUSED,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_UNK_1_UNUSED,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_LIGHT_UNUSED,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_LAB_FALLING_ABOVE,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_FLAMES_UNUSED,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_UNK_2_UNUSED,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_UNK_3_UNUSED,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_EXPLOSION_PARTICLE,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_SMOKE_PARTICLE,
    RESTRICTED_LAB_DETACHING_OAM_TYPE_UNK_4_UNUSED,

    RESTRICTED_LAB_DETACHING_OAM_TYPE_BSL_ABOVE = 30
};

boolu32 CutsceneRestrictedLabDetaching(void);
void CutsceneRestrictedLabDetachingInit(void);
boolu32 CutsceneRestrictedLabDetachingProcess(void);
void CutsceneRestrictedLabDetachingProcessBslAbove(struct MiscCutsceneOam* pOam);
u8 CutsceneRestrictedLabDetachingSetupOam(RestrictedLabDetachingOamType type, s16 xPosition, s16 yPosition);
void CutsceneRestrictedLabDetachingProcessBslPart(struct MiscCutsceneOam* pOam);
void CutsceneRestrictedLabDetachingProcessScrolling(struct MiscCutsceneOam* pOam);
void CutsceneRestrictedLabDetachingProcessDebris(struct MiscCutsceneOam* pOam);
void CutsceneRestrictedLabDetachingProcessBslFar(struct MiscCutsceneOam* pOam);
void CutsceneRestrictedLabDetachingProcessLabFallingBelow(struct MiscCutsceneOam* pOam);
void CutsceneRestrictedLabDetachingProcessBslBelow(struct MiscCutsceneOam* pOam);
void unk_9bcdc(struct MiscCutsceneOam* pOam);
void CutsceneRestrictedLabDetachingProcessLabFallingAbove(struct MiscCutsceneOam* pOam);
void CutsceneRestrictedLabDetachingProcessFlames(struct MiscCutsceneOam* pOam);
void unk_9be8c(struct MiscCutsceneOam* pOam);
void unk_9bf54(struct MiscCutsceneOam* pOam);
void CutsceneRestrictedLabDetachingProcessParticle(struct MiscCutsceneOam* pOam);
void unk_9c04c(struct MiscCutsceneOam* pOam);
u8 CutsceneRestrictedLabDetachingSetupOamWithArg(RestrictedLabDetachingOamType type, s16 xPosition, s16 yPosition, s16 work1);
u8 CutsceneRestrictedLabDetachingSetupOamWithArgs(RestrictedLabDetachingOamType type, s16 xPosition, s16 yPosition, s16 work1, s16 work0);
void CutsceneRestrictedLabDetachingGetPositionOfOamByType(RestrictedLabDetachingOamType type, s16* pXPosition, s16* pYPosition);
void CutsceneRestrictedLabDetachingVBlank(void);
void CutsceneRestrictedLabDetachingInitVBlank(void);

#endif /* RESTRICTED_LAB_DETACHING_CUTSCENE_H */
