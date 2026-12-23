#ifndef TITLE_INTRO_H
#define TITLE_INTRO_H

#include "types.h"

#include "structs/cutscene.h"

void unk_9209c(void);
boolu32 TitleIntroSamusInShipProcess(void);
void TitleIntroShipAlertInit(void);
boolu32 TitleIntroShipAlertProcess(void);
void TitleIntroSamusDriftingOutInit(void);
boolu32 TitleIntroSamusDriftingOutProcess(void);
boolu32 TitleIntroSamusShipCrashing(void);
void unk_92d0c(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessDriftingShip(struct SpecialCutsceneOam* pOam);
void IntroProcessBslShipSpawning(struct SpecialCutsceneOam* pOam);
void IntroProcessBslShipBack(struct SpecialCutsceneOam* pOam);
void IntroProcessDepthParticle(struct SpecialCutsceneOam* pOam);
void IntroProcessTimeAndDistanceOam(struct SpecialCutsceneOam* pOam);
void IntroProcessAsteroidsPopUp(struct SpecialCutsceneOam* pOam);
void unk_93300(struct SpecialCutsceneOam* pOam);
void unk_93334(struct SpecialCutsceneOam* pOam);
void IntroOamProcessBigChangingNumber(struct SpecialCutsceneOam* pOam);
u8 TitleIntroSetupOam(u8 type, s16 xPosition, s16 yPosition, boolu8 descendingSearch);
void IntroSetupBigNumberOam(u8 type, s16 xPosition, s16 yPosition, s16 arg3);
void unk_93884(void);
void TitleIntroShipAlertAndDraftingVBlank(void);
void unk_9397c(struct SpecialCutsceneOam* pOam);
void IntroSpaceViewInit(void);
boolu32 IntroSpaceViewPartProcess(void);
void IntroFlyingViewInit(void);
boolu32 IntroFlyingViewProcess(void);
boolu32 IntroSpaceView(void);
void IntroProcessSpaceViewScrolling(struct SpecialCutsceneOam* pOam);
void IntroProcessBslShipSideways(struct SpecialCutsceneOam* pOam);
void IntroProcessSamusShipEntering(struct SpecialCutsceneOam* pOam);
void IntroProcessSplashText(struct SpecialCutsceneOam* pOam);
void IntroProcessSpaceViewParticle(struct SpecialCutsceneOam* pOam);
void IntroProcessIdleShipBackview(struct SpecialCutsceneOam* pOam);
void IntroProcessBslShipSpawning_2(struct SpecialCutsceneOam* pOam);
void IntroProcessBslShipBackview(struct SpecialCutsceneOam* pOam);
void IntroProcessIdleDepthParticle(struct SpecialCutsceneOam* pOam);
u8 IntroSpaceViewSetupOam(u8 type, s16 xPosition, s16 yPosition, boolu8 descendingSearch);
void IntroSpaceViewVBlank(void);
void unk_94e80(void);

#endif /* TITLE_INTRO_H */
