#ifndef TITLE_INTRO_H
#define TITLE_INTRO_H

#include "types.h"

#include "constants/title_intro.h"

#include "structs/cutscene.h"

void TitleIntroInit_Unused(void);
boolu32 TitleIntroSamusInShipProcess(void);
void TitleIntroShipAlertInit(void);
boolu32 TitleIntroShipAlertProcess(void);
void TitleIntroSamusDriftingOutInit(void);
boolu32 TitleIntroSamusDriftingOutProcess(void);
boolu32 TitleIntroSamusShipCrashing(void);
void TitleIntroProcessScreenShake_Unused(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessDriftingShip(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessBslShipSpawning(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessBslShipBack(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessDepthParticle(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessTimeAndDistance(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessAsteroidsPopUp(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessDistanceDigitsOnesAndFranctionals(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessScrollingTextStarting(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessDigitsAndScrollingText(struct SpecialCutsceneOam* pOam);
u8 TitleIntroSetupOam(TitleIntroOamType type, s16 xPosition, s16 yPosition, boolu8 descendingSearch);
void TitleIntroSetupDigitsOrScrollingTextOam(TitleIntroOamType type, s16 xPosition, s16 yPosition, s16 arg3);
void TitleIntroVBlank_Unused(void);
void TitleIntroShipAlertAndDriftingVBlank(void);
void TitleIntroProcessOam_Empty(struct SpecialCutsceneOam* pOam);
void TitleIntroSpaceViewInit(void);
boolu32 TitleIntroSpaceViewPartProcess(void);
void TitleIntroFlyingViewInit(void);
boolu32 TitleIntroFlyingViewProcess(void);
boolu32 TitleIntroSpaceView(void);
void TitleIntroProcessSpaceViewScrolling(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessBslShipSideways(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessSamusShipEntering(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessSplashText(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessSpaceViewParticle(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessIdleShipBackView(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessBslShipSpawning_2(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessBslShipBackView(struct SpecialCutsceneOam* pOam);
void TitleIntroProcessIdleDepthParticle(struct SpecialCutsceneOam* pOam);
u8 TitleIntroSpaceViewSetupOam(IntroSpaceViewOamType type, s16 xPosition, s16 yPosition, boolu8 descendingSearch);
void TitleIntroSpaceViewVBlank(void);
void TitleIntroEmpty_Unused(void);

#endif /* TITLE_INTRO_H */
