#ifndef BSL_EXPLODING_CUTSCENE_H
#define BSL_EXPLODING_CUTSCENE_H

#include "macros.h"

#include "structs/misc_cutscene.h"

MAKE_ENUM(u8, BslExplodingOamType) {
    BSL_EXPLODING_OAM_TYPE_NONE,
    BSL_EXPLODING_OAM_TYPE_SCROLLER,

    BSL_EXPLODING_OAM_TYPE_BSL_CLOSE_UP = 20,
    BSL_EXPLODING_OAM_TYPE_BSL_FAR,
    BSL_EXPLODING_OAM_TYPE_EXPLOSIONS
};

boolu32 CutsceneBslExploding(void);
void CutsceneBslExplodingInit(void);
boolu32 CutsceneBslExplodingProcess(void);
void CutsceneBslExplodingProcessScrolling(struct MiscCutsceneOam* pOam);
void CutsceneBslExplodingProcessBslFar(struct MiscCutsceneOam* pOam);
void CutsceneBslExplodingProcessExplosions(struct MiscCutsceneOam* pOam);
u8 CutsceneBslExplodingSetupOam(BslExplodingOamType type, s16 xPosition, s16 yPosition, boolu8 descendingSearch);
u8 CutsceneBslExplodingGetOamInfoByType(BslExplodingOamType type, s16* pXPosition, s16* pYPosition, s16* pScaling);
void CutsceneBslExplodingVBlank(void);
void CutsceneBslExplodingInitVBlank(void);

#endif /* BSL_EXPLODING_CUTSCENE_H */
