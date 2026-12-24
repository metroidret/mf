#ifndef CUTSCENE_DATA_H
#define CUTSCENE_DATA_H

#include "types.h"

#include "gba/memory.h"

extern const struct FrameData sOam_597ec0[2];
extern const struct FrameData sOam_597ed0[2];
extern const struct FrameData sOam_597ee0[2];
extern const struct FrameData sOam_597ef0[2];
extern const struct FrameData sOam_597f00[2];
extern const struct FrameData sOam_597f10[2];
extern const struct FrameData sOam_597f20[2];
extern const struct FrameData sOam_597f30[2];
extern const struct FrameData sOam_597f40[2];
extern const struct FrameData sOam_597f50[7];
extern const struct FrameData sOam_597f88[5];
extern const struct FrameData sOam_597fb0[2];
extern const struct FrameData sOam_597fc0[2];
extern const struct FrameData sOam_597fd0[2];
extern const struct FrameData sOam_597fe0[2];
extern const struct FrameData sOam_597ff0[2];
extern const struct FrameData sOam_598000[12];
extern const struct FrameData sOam_598060[5];
extern const struct FrameData sOam_598088[5];

extern const u16 sIntroSamusShipPal[5 * PAL_ROW];
extern const u16 sPal_598150[2 * PAL_ROW];

extern const u32 sIntroSamusHelmetCloseupTilemap[418];

extern const u16 sIntroSamusHelmetCloseupPal[4 * PAL_ROW];

extern const u32 sIntroSamusShipFlyingTextTilemap[125];

extern const u16 sPal_598a8c[1 * PAL_ROW];
extern const u16 sIntroSamusCloseupGrayscalePal[4 * PAL_ROW];

extern const u16 sSr388SpaceAndSurfacePal[16 * PAL_ROW];

extern const u32 sIntroSr388SurfaceTilemap[551];
extern const u32 sIntroSr388SpaceBgTilemap[265];
extern const u32 sIntroSr388PlanetTilemap[199];

extern const struct FrameData sOam_59a0a0[2];
extern const struct FrameData sOam_59a0b0[2];
extern const struct FrameData sOam_59a0c0[2];
extern const struct FrameData sOam_59a0d0[2];
extern const struct FrameData sOam_59a0e0[2];
extern const struct FrameData sOam_59a0f0[2];
extern const struct FrameData sOam_59a100[13];
extern const struct FrameData sOam_59a168[2];
extern const struct FrameData sOam_59a178[8];

extern const u32 sIntroSr388SpaceAndSurfaceObjGfx[3538];
extern const u16 sIntroSr388SpaceAndSurfaceObjPal[16 * PAL_ROW];

extern const u8 sArray_59db00[8];

extern const u32 sIntroHornoadEncounterObjGfx[4252];
extern const u16 sIntroHornoadEncounterObjPal[16 * PAL_ROW];

extern const struct FrameData sIntroInSr388HornoadOam_IdleUnused[2];
extern const struct FrameData sIntroInSr388HornoadOam_JumpingUnused[5];
extern const struct FrameData sIntroInSr388HornoadOam_BouncingUnused[3];
extern const struct FrameData sIntroInSr388HornoadOam_Shaking[5];
extern const struct FrameData sIntroInSr388HornoadOam_Panting[5];
extern const struct FrameData sIntroInSr388HornoadOam_Chomping[12];
extern const struct FrameData sIntroInSr388HornoadOam_Biting[5];
extern const struct FrameData sIntroInSr388HornoadOam_Jumping[5];
extern const struct FrameData sIntroInSr388HornoadOam_Bouncing[3];
extern const struct FrameData sIntroInSr388HornoadOam_MidAir[3];

extern const struct FrameData sIntroInSr388BslResearcherOam_Walking[7];
extern const struct FrameData sIntroInSr388BslResearcherOam_Turning[3];
extern const struct FrameData sIntroInSr388BslResearcherOam_Idle[2];

extern const struct FrameData sIntroInSr388MissileOam_Horizontal[3];
extern const struct FrameData sIntroInSr388MissileOam_Diagonal[3];
extern const struct FrameData sIntroInSr388MissileTrailOam[6];
extern const struct FrameData sIntroInSr388MissileExplosionOam_Small[6];
extern const struct FrameData sIntroInSr388MissileExplosionOam_Big[11];

extern const struct FrameData sIntroInSr388XParasiteOam_Floating[7];

extern const struct FrameData sIntroInSr388CaveEntranceBgOam[2];
extern const struct FrameData sIntroInSr388BlackRectangeOam[2];

extern const struct FrameData sIntroInSr388SamusOam_IdleLeft[4];
extern const struct FrameData sIntroInSr388SamusOam_IdleRight[4];
extern const struct FrameData sIntroInSr388SamusOam_MissileArmedLeft[4];
extern const struct FrameData sIntroInSr388SamusOam_FiringMissileLeft[3];
extern const struct FrameData sIntroInSr388SamusOam_MissileArmedUpLeft[4];
extern const struct FrameData sIntroInSr388SamusOam_FiringMissileUpLeft[3];
extern const struct FrameData sIntroInSr388SamusOam_TurningRight[4];
extern const struct FrameData sIntroInSr388SamusOam_TurningLeft[4];
extern const struct FrameData sIntroInSr388SamusOam_WalkingLeft[11];
extern const struct FrameData sIntroInSr388SamusOam_WalkingRight[11];

extern const u32 sIntroHornoadEncounterBgGfx[4027];

extern const u32 sTilemap_5a83b8[196];
extern const u32 sTilemap_5a86c8[479];

extern const u16 sPal_5a8e44[16 * PAL_ROW];

extern const u32 sTilemap_5a9044[135];

extern const u16 sPal_5a9260[15 * PAL_ROW];
extern const u16 sPal_5a9440[15 * PAL_ROW];

extern const u16 sArray_5a9620[30];

extern const u32 sIntroMetroidVaccineObjGfx[1485];

extern const struct FrameData sIntroMetroidVaccineDoubleHelixOam[60];
extern const struct FrameData sIntroMetroidVaccineTextboxesOam[21];
extern const struct FrameData sIntroMetroidVaccineElectrocardiogramOam[146];

extern const u16 sIntroMetroidVaccineObjPal[16 * PAL_ROW];

extern const u32 sIntroMetroidVaccineBgGfx[2794];

extern const u16 sIntroMetroidVaccineBgPal[16 * PAL_ROW];

extern const u32 sIntroMetroidVaccineBg1Tilemap[106];
extern const u32 sIntroMetroidVaccineBg2Tilemap[109];
extern const u32 sIntroMetroidVaccineBg3Tilemap[208];

extern const u32 sIntroSamusNervousSystemObjGfx[2495];

extern const struct FrameData sIntroSamusNervousSystemXLockOnOam_1[171];
extern const struct FrameData sIntroSamusNervousSystemXLockOnOam_2[171];
extern const struct FrameData sIntroSamusNervousSystemXLockOnOam_3[171];
extern const struct FrameData sIntroSamusNervousSystemXLockOnOam_4[171];
extern const struct FrameData sIntroSamusNervousSystemXLockOnOam_5[171];
extern const struct FrameData sIntroSamusNervousSystemXLockOnOam_6[171];
extern const struct FrameData sIntroSamusNervousSystemCountdownOam_Fast[11];
extern const struct FrameData sIntroSamusNervousSystemCountdownOam_Slow[11];
extern const struct FrameData sIntroSamusNervousSystemNumber281Oam[2];
extern const struct FrameData sIntroSamusNervousSystemCornerTextOam[3];
extern const struct FrameData sIntroSamusNervousSystemNervePartsOam[2];
extern const struct FrameData sIntroSamusNervousSystemXParasiteOam_1[17];
extern const struct FrameData sIntroSamusNervousSystemXParasiteOam_2[17];
extern const struct FrameData sIntroSamusNervousSystemXParasiteOam_3[17];
extern const struct FrameData sIntroSamusNervousSystemXParasiteOam_4[17];
extern const struct FrameData sIntroSamusNervousSystemXParasiteOam_5[17];
extern const struct FrameData sIntroSamusNervousSystemXParasiteOam_6[17];

extern const u16 sIntroSamusNervousSystemObjPal[16 * PAL_ROW];

extern const u32 sIntroSamusNervousSystemBgGfx[4869];

extern const u16 sIntroSamusNervousSystemBgPal[16 * PAL_ROW];

extern const u32 sIntroSamusNervousSystemBg3Tilemap[369];
extern const u32 sIntroSamusNervousSystemBg2Tilemap[63];
extern const u32 sIntroSamusNervousSystemBg1Tilemap[68];

extern const u16 sPal_5bf838[4 * PAL_ROW];
extern const u16 sPal_5bf8b8[4 * PAL_ROW];
extern const u16 sPal_5bf938[4 * PAL_ROW];
extern const u16 sPal_5bf9b8[4 * PAL_ROW];
extern const u16 sPal_5bfa38[4 * PAL_ROW];
extern const u16 sPal_5bfab8[4 * PAL_ROW];
extern const u16 sPal_5bfb38[4 * PAL_ROW];
extern const u16 sPal_5bfbb8[4 * PAL_ROW];
extern const u16 sPal_5bfc38[4 * PAL_ROW];
extern const u16 sPal_5bfcb8[4 * PAL_ROW];
extern const u16 sPal_5bfd38[4 * PAL_ROW];
extern const u16 sPal_5bfdb8[4 * PAL_ROW];

extern const u32 sIntroVariaSuitCoveredInXParasitesGfx[4230];
extern const u32 sIntroHazmatTeamGfx[4915];

extern const u16 sIntroSamusFoundPal[16 * PAL_ROW];

extern const u32 sIntroVariaSuitCoveredInXParasitesTilemap[385];
extern const u32 sIntroHazmatTeamTilemap[395];

extern const u32 sIntroSuitRemovalSurgeryGfx[7003];
extern const u32 sIntroSuitRemovalSurgeryTilemap[551];

extern const u32 sIntroMetroidVaccineVialGfx[3525];
extern const u32 sIntroMetroidVaccineVialTilemap[385];

extern const u32 sIntroSamusRebornBgTopGfx[6616];
extern const u32 sIntroSamusRebornBgBottomGfx[3537];
extern const u16 sIntroSamusRebornBgPal[16 * PAL_ROW];
extern const u32 sIntroSamusRebornBgTopTilemap[551];
extern const u32 sIntroSamusRebornBgBottomTilemap[368];

extern const u16 sIntroSamusRebornBgPal_Sepia0[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia1[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia3[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia4[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia5[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia6[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia7[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia8[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia9[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia10[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia11[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia12[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia13[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia14[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia15[10 * PAL_ROW];
extern const u16 sIntroSamusRebornBgPal_Sepia2[10 * PAL_ROW];

extern const u32 sIntroApproachingBslObjGfx[3614];

extern const u32 sIntroFlyingToBslBgGfx[4107];
extern const u32 sIntroArrivingAtBslSpaceMapBgGfx[2178];
extern const u32 sIntroFlyingToBslObjGfx[3286];

extern const u32 sIntroSamusMonologueBgGfx[3282];

extern const struct FrameData sOam_5f1c00[5];
extern const struct FrameData sOam_5f1c28[5];
extern const struct FrameData sIntroArrivingAtBslMonologueCursorOam[5];
extern const struct FrameData sOam_5f1c78[7];
extern const struct FrameData sOam_5f1cb0[5];
extern const struct FrameData sOam_5f1cd8[5];
extern const struct FrameData sOam_5f1d00[5];
extern const struct FrameData sOam_5f1d28[5];
extern const struct FrameData sOam_5f1d50[5];
extern const struct FrameData sOam_5f1d78[5];
extern const struct FrameData sIntroArrivingAtBslAdamTextCursorOam[2];
extern const struct FrameData sOam_5f1db0[3];
extern const struct FrameData sOam_5f1dc8[2];
extern const struct FrameData sOam_5f1dd8[8];
extern const struct FrameData sOam_5f1e18[8];
extern const struct FrameData sOam_5f1e58[7];
extern const struct FrameData sOam_5f1e90[2];
extern const struct FrameData sOam_5f1ea0[33];
extern const struct FrameData sOam_5f1fa8[33];
extern const struct FrameData sOam_5f20b0[33];
extern const struct FrameData sOam_5f21b8[33];
extern const struct FrameData sOam_5f22c0[5];
extern const struct FrameData sOam_5f22e8[5];
extern const struct FrameData sOam_5f2310[5];
extern const struct FrameData sOam_5f2338[5];
extern const struct FrameData sOam_5f2360[2];
extern const struct FrameData sOam_5f2370[2];
extern const struct FrameData sOam_5f2380[2];
extern const struct FrameData sOam_5f2390[2];
extern const struct FrameData sOam_5f23a0[2];
extern const struct FrameData sOam_5f23b0[2];
extern const struct FrameData sOam_5f23c0[2];
extern const struct FrameData sOam_5f23d0[10];
extern const struct FrameData sOam_5f2420[7];
extern const struct FrameData sOam_5f2458[7];
extern const struct FrameData sOam_5f2490[5];
extern const struct FrameData sOam_5f24b8[5];
extern const struct FrameData sOam_5f24e0[2];
extern const struct FrameData sOam_5f24f0[2];
extern const struct FrameData sOam_5f2500[2];
extern const struct FrameData sOam_5f2510[2];
extern const struct FrameData sOam_5f2520[2];
extern const struct FrameData sOam_5f2530[2];
extern const struct FrameData sOam_5f2540[2];
extern const struct FrameData sOam_5f2550[2];
extern const struct FrameData sOam_5f2560[2];
extern const struct FrameData sOam_5f2570[2];
extern const struct FrameData sOam_5f2580[2];
extern const struct FrameData sOam_5f2590[2];
extern const struct FrameData sOam_5f25a0[2];
extern const struct FrameData sOam_5f25b0[2];
extern const struct FrameData sOam_5f25c0[2];
extern const struct FrameData sOam_5f25d0[2];
extern const struct FrameData sOam_5f25e0[2];
extern const struct FrameData sOam_5f25f0[2];
extern const struct FrameData sOam_5f2600[2];

extern const struct FrameData sIntroArrivingAtBslBslPopupOam_Opening[11];
extern const struct FrameData sIntroArrivingAtBslBslPopupOam_Closing[10];
extern const struct FrameData sIntroArrivingAtBslAdamPanelFrameOam_Opening[13];
extern const struct FrameData sIntroArrivingAtBslAdamPanelFrameOam_Closing[13];
extern const struct FrameData sIntroArrivingAtBslAdamPanelBackgroundOam_Opening[13];
extern const struct FrameData sIntroArrivingAtBslAdamPanelBackgroundOam_Closing[13];
extern const struct FrameData sIntroArrivingAtBslAdamLensOam_Opening[5];
extern const struct FrameData sIntroArrivingAtBslAdamLensOam_Closing[5];
extern const struct FrameData sOam_5f4498[2];
extern const struct FrameData sOam_5f44a8[11];
extern const struct FrameData sOam_5f4500[11];
extern const struct FrameData sOam_5f4558[11];
extern const struct FrameData sOam_5f45b0[11];
extern const struct FrameData sOam_5f4608[11];
extern const struct FrameData sOam_5f4660[11];
extern const struct FrameData sOam_5f46b8[11];
extern const struct FrameData sOam_5f4710[11];
extern const struct FrameData sOam_5f4768[2];
extern const struct FrameData sOam_5f4778[3];
extern const struct FrameData sOam_5f4790[2];
extern const struct FrameData sOam_5f47a0[3];
extern const struct FrameData sOam_5f47b8[8];
extern const struct FrameData sOam_5f47f8[8];
extern const struct FrameData sOam_5f4838[8];
extern const struct FrameData sOam_5f4878[8];
extern const struct FrameData sIntroArrivingAtBslAdamLensOam_Glowing[6];
extern const struct FrameData sIntroArrivingAtBslShipTrajectoryOam[26];
extern const struct FrameData sIntroArrivingAtBslPlanetsAndShipOam[6];
extern const struct FrameData sIntroSamusCuredScreenGlareOam[3];

extern const struct FrameData sIntroArrivingAtBslSamusShipOam[11];
extern const struct FrameData sIntroArrivingAtBslBslOam[2];
extern const struct FrameData sIntroArrivingAtBslThrusterExplosionOam[18];
extern const struct FrameData sIntroArrivingAtBslThrustersOam[4];

extern const u16 sPal_5f4e54[16 * PAL_ROW];
extern const u16 sIntroArrivingAtBslSpaceMapPal[16 * PAL_ROW];
extern const u16 sIntroApproachingBslObjPal[16 * PAL_ROW];

extern const u32 sIntroTilemap_5f5454[385];
extern const u32 sIntroArrivingAtBslSpaceMapTilemap[368];
extern const u32 sIntroSamusMonologueBgTilemap[368];
extern const u32 sIntroTilemap_5f65d8[238];

extern const u16 sIntroSamusMonologueBgPal_Monochrome0[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome1[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome2[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome3[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome4[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome5[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome6[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome7[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome8[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome9[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome10[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome11[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome12[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome13[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome14[4 * PAL_ROW];
extern const u16 sIntroSamusMonologueBgPal_Monochrome15[4 * PAL_ROW];

extern const u32 sIntroLandingOnBslBgGfx[3697];
extern const u32 sIntroLandingOnBslObjGfx[3297];

extern const struct FrameData sIntroBslHangarDoorOam_Opening[10];
extern const struct FrameData sIntroBslHangarDoorOam_Closing[10];
extern const struct FrameData sIntroBslHangarDoorOam_Top[2];
extern const struct FrameData sIntroBslHangarDoorOam_Bottom[2];
extern const struct FrameData sIntroBslHangarDoorOam_Closed[2];

extern const struct FrameData sIntroShipLandingOam_ExtendingLandingGear[11];
extern const struct FrameData sIntroShipLandingOam_Idle[2];
extern const struct FrameData sIntroShipLandingOam_Hovering[8];
extern const struct FrameData sIntroShipLandingOam_ExtendedLandingGearHovering[5];
extern const struct FrameData sIntroShipLandingOam_ExtendedLandingGearIdle[2];
extern const struct FrameData sIntroShipLandingSmokeOam_1[6];
extern const struct FrameData sIntroShipLandingSmokeOam_2[6];
extern const struct FrameData sIntroShipLandingOam_Unused1[2];
extern const struct FrameData sIntroShipLandingOam_Unused2[2];
extern const struct FrameData sIntroShipLandingOam[2];
extern const struct FrameData sIntroShipLandingOam_RetractingLandingGear[15];
extern const struct FrameData sIntroBslLandingLightsOam[7];
extern const struct FrameData sIntroShipLandingOam_FarAway[2];

extern const u16 sIntroLandingOnBslBgPal[16 * PAL_ROW];
extern const u16 sIntroPal_5ff908[16 * PAL_ROW];
extern const u16 sIntroPal_5ffb08[16 * PAL_ROW];
extern const u16 sIntroLandingOnBslObjPal[16 * PAL_ROW];
extern const u32 sIntroLandingOnBslSpaceTilemap[257];
extern const u32 sIntroLandingOnBslHangarTilemap[396];

extern const u32 sIntroSamusSittingGfx[4818];
extern const u16 sIntroSamusSittingPal[16 * PAL_ROW];
extern const u32 sIntroSamusSittingTilemap[417];

extern const u32 sTitleScreenSpaceBackgroundGfx[3270];

extern const u16 sIntroSamusDriftingIntoAsteroidsBgPal[8 * PAL_ROW];
extern const u16 sTitleScreenSpaceBackgroundPal[8 * PAL_ROW];

extern const u32 sTitleScreenSpaceBackgroundTilemap[418];

extern const struct FrameData sTitleIntroDepthParticleOam_0[2];
extern const struct FrameData sTitleIntroDepthParticleOam_1[2];
extern const struct FrameData sTitleIntroDepthParticleOam_2[2];
extern const struct FrameData sTitleIntroDepthParticleOam_3[2];
extern const struct FrameData sTitleIntroAsteroidsWithWritingOam_Number1[2];
extern const struct FrameData sTitleIntroAsteroidsWithWritingOam_Number2[2];
extern const struct FrameData sTitleIntroAsteroidsWithWritingOam_Number3[2];
extern const struct FrameData sTitleIntroAsteroidsWithWritingOam_Number4[2];
extern const struct FrameData sTitleIntroAsteroidsWithWritingOam_JapaneseText[2];
extern const struct FrameData sTitleIntroSamusShipOam_Side[7];
extern const struct FrameData sTitleIntroSamusShipOam_Back[5];
extern const struct FrameData sTitleIntroBslShipOam_BackPart3[2];
extern const struct FrameData sTitleIntroBslShipOam_BackPart2[2];
extern const struct FrameData sTitleIntroBslShipOam_BackPart1[2];
extern const struct FrameData sTitleIntroBslShipOam_BackPart0[2];
extern const struct FrameData sTitleIntroBslShipOam_BackWhole[2];
extern const struct FrameData sTitleIntroSamusShipExplosionOam[12];
extern const struct FrameData sOam_60ada8[5];
extern const struct FrameData sOam_60add0[5];
extern const struct FrameData sOam_60adf8[4];
extern const struct FrameData sTitleIntroSplashTextOam_MetroidFusion[31];
extern const struct FrameData sTitleIntroSplashTextOam_Metroid4[26];
extern const struct FrameData sOam_60afe0[45];

extern const u8 sIntroSpaceTilemap[1320];
extern const u8 sIntroBslTilemap[1586];

extern const u32 sIntroBslSpaceBgGfx[4421];
extern const u32 sTitleIntroBslObjGfx[2852];
extern const u16 sIntroBslSpaceBgPal[8 * PAL_ROW];

extern const u16 sIntroSamusDriftingIntoAsteroidsObjPal[16 * PAL_ROW];

extern const u32 sNextPageArrowGfx[8];

extern const struct FrameData sIntroNextPageArrowOam[5];

extern const u16 sNextPageArrowPal[1 * PAL_ROW];

extern const u32 sEndingSpaceMapGfx[1992];
extern const u32 sEndingMonologueObjGfx[3439];
extern const u32 sEndingMonologueBgGfx[3198];
extern const u32 sEndingAnimalsGfx_Top[6083];
extern const u32 sEndingAnimalsGfx_Bottom[2131];
extern const u32 sEndingBslCrashingObjGfx[2961];
extern const u32 sEndingShipFrontViewBgGfx[5039];
extern const u32 sEndingBslCrashingBgGfx[4683];

extern const struct FrameData sEndingBslExplosionPopupOam_Opening[11];
extern const struct FrameData sEndingBslExplosionPopupOam_Closing[10];
extern const struct FrameData sEndingAdamPanelFrameOam_Opening[13];
extern const struct FrameData sEndingAdamPanelFrameOam_Closing[13];
extern const struct FrameData sEndingAdamPanelBackgroundOam_Opening[13];
extern const struct FrameData sEndingAdamPanelBackgroundOam_Closing[13];
extern const struct FrameData sEndingAdamLensOam_Opening[5];
extern const struct FrameData sEndingAdamLensOam_Closing[5];
extern const struct FrameData sOam_633484[2];
extern const struct FrameData sOam_633494[11];
extern const struct FrameData sOam_6334ec[11];
extern const struct FrameData sOam_633544[11];
extern const struct FrameData sOam_63359c[11];
extern const struct FrameData sOam_6335f4[11];
extern const struct FrameData sOam_63364c[11];
extern const struct FrameData sOam_6336a4[11];
extern const struct FrameData sOam_6336fc[11];
extern const struct FrameData sOam_633754[2];
extern const struct FrameData sOam_633764[3];
extern const struct FrameData sOam_63377c[2];
extern const struct FrameData sOam_63378c[3];
extern const struct FrameData sOam_6337a4[8];
extern const struct FrameData sOam_6337e4[8];
extern const struct FrameData sOam_633824[8];
extern const struct FrameData sOam_633864[8];
extern const struct FrameData sEndingAdamLensOam_Idle[6];
extern const struct FrameData sEndingRadarShipTrajectoryOam[32];
extern const struct FrameData sEndingRadarPlanetsOam[79];
extern const struct FrameData sEndingRadarShipOam[14];
extern const struct FrameData sOam_633cbc[53];
extern const struct FrameData sEndingMonologueCursorOam[5];
extern const struct FrameData sEndingAdamTextCursorOam[2];
extern const struct FrameData sOam_633e9c[5];
extern const struct FrameData sEndingRadarPlanetsOam_2[9];
extern const struct FrameData sEndingRadarShipOam_2[3];
extern const struct FrameData sEndingScreenGlareOam[3];
extern const struct FrameData sOam_633f3c[3];

extern const struct FrameData sEndingBslFallingOam[3];
extern const struct FrameData sEndingBslReentryPlasmaOam[3];
extern const struct FrameData sEndingBslReentryDebrisOam[71];
extern const struct FrameData sEndingLeavingSmallShipOam[3];
extern const struct FrameData sEndingLeavingBigShipOam[3];
extern const struct FrameData sEndingBslExplosionOam_Small[12];
extern const struct FrameData sOam_636318[7];
extern const struct FrameData sOam_636350[5];
extern const struct FrameData sOam_636378[5];
extern const struct FrameData sEndingBslExplosionAfterglowOam[3];
extern const struct FrameData sEndingFrontFacingShipThrustersOam[4];
extern const struct FrameData sOam_6363d8[2];
extern const struct FrameData sOam_6363e8[2];
extern const struct FrameData sOam_6363f8[2];
extern const struct FrameData sOam_636408[2];
extern const struct FrameData sOam_636418[2];
extern const struct FrameData sOam_636428[2];

extern const u16 sEndingMonologueBgPal[16 * PAL_ROW];
extern const u16 sEndingMonologueObjPal[16 * PAL_ROW];
extern const u16 sEndingAnimalsBgPal[16 * PAL_ROW];
extern const u16 sEndingBslExplosionFlashPal[16 * PAL_ROW];
extern const u16 sEndingBslCrashingObjPal[16 * PAL_ROW];
extern const u16 sEndingShipFrontViewBgPal[16 * PAL_ROW];
extern const u16 sEndingBslCrashingBgPal[16 * PAL_ROW];

extern const u32 sEndingSpaceMapTilemap[368];
extern const u32 sEndingSamusSittingTilemap[368];
extern const u32 sEndingAnimalsTilemap_Top[551];
extern const u32 sEndingAnimalsTilemap_Bottom[368];
extern const u32 sEndingBslExplodingTilemap[418];
extern const u32 sEndingShipFrontTilemap[199];
extern const u32 sEndingSpaceExplosionTilemap[387];
extern const u32 sEndingSr388Tilemap[368];

extern const u8 sCutsceneOamXFlipOffsets[3][4];
extern const u8 sCutsceneOamYFlipOffsets[3][4];

extern const u16 sCutsceneTextNone[2];

extern const u32 sIntroSr388SurfaceBgGfx0[686];
extern const u32 sIntroSr388SurfaceBgGfx1[767];
extern const u32 sIntroSr388SurfaceBgGfx2[848];
extern const u32 sIntroSr388SurfaceBgGfx3[641];
extern const u32 sIntroSr388SurfaceBgGfx4[577];
extern const u32 sIntroSr388SurfaceBgGfx5[655];
extern const u32 sIntroSr388SurfaceBgGfx6[513];
extern const u32 sIntroSr388SurfaceBgGfx7[177];

extern const u32 sIntroSr388PlanetBgGfx0[719];
extern const u32 sIntroSr388PlanetBgGfx1[809];
extern const u32 sIntroSr388PlanetBgGfx2[794];
extern const u32 sIntroSr388PlanetBgGfx3[782];
extern const u32 sIntroSr388PlanetBgGfx4[772];

extern const u32 sIntroBslObjectGfx0[448];
extern const u32 sIntroBslObjectGfx1[402];
extern const u32 sIntroBslObjectGfx2[420];
extern const u32 sIntroBslObjectGfx3[124];
extern const u32 sIntroBslObjectGfx4[298];
extern const u32 sIntroBslObjectGfx5[186];
extern const u32 sIntroBslObjectGfx6[543];
extern const u32 sIntroBslObjectGfx7[482];

extern const u32 sIntroSamusSittingBgGfx0[920];
extern const u32 sIntroSamusSittingBgGfx1[978];
extern const u32 sIntroSamusSittingBgGfx2[962];
extern const u32 sIntroSamusSittingBgGfx3[944];
extern const u32 sIntroSamusSittingBgGfx4[800];

extern const u32 sIntroSamusHelmetCloseupBgGfx0[598];
extern const u32 sIntroSamusHelmetCloseupBgGfx1[848];
extern const u32 sIntroSamusHelmetCloseupBgGfx2[908];
extern const u32 sIntroSamusHelmetCloseupBgGfx3[812];
extern const u32 sIntroSamusHelmetCloseupBgGfx4[844];
extern const u32 sIntroSamusHelmetCloseupBgGfx5[403];

extern const u32 sTitleIntroCollisionWarningBgGfx0[462];
extern const u32 sTitleIntroCollisionWarningBgGfx1[569];
extern const u32 sTitleIntroCollisionWarningBgGfx2[729];
extern const u32 sTitleIntroCollisionWarningBgGfx3[545];
extern const u32 sTitleIntroCollisionWarningBgGfx4[546];

extern const u32 sTitleIntroCollisionWarningObjGfx0[433];
extern const u32 sTitleIntroCollisionWarningObjGfx1[459];
extern const u32 sTitleIntroCollisionWarningObjGfx2[199];
extern const u32 sTitleIntroCollisionWarningObjGfx3[227];
extern const u32 sTitleIntroCollisionWarningObjGfx4[256];
extern const u32 sTitleIntroCollisionWarningObjGfx5[144];

extern const u32 sUnk_652bd4[875];
extern const u32 sUnk_653980[861];
extern const u32 sUnk_6546f4[747];
extern const u32 sUnk_6552a0[807];
extern const u32 sUnk_655f3c[869];
extern const u32 sUnk_656cd0[462];
extern const u32 sUnk_657408[367];
extern const u32 sUnk_6579c4[218];
extern const u32 sUnk_657d2c[141];
extern const u32 sUnk_657f60[124];
extern const u32 sUnk_658150[198];
extern const u32 sUnk_658468[248];
extern const u32 sUnk_658848[230];

extern const u32 sTitleIntroSamusSittingTilemap[385];
extern const u16 sTitleIntroSamusSittingBgPal[16 * PAL_ROW];
extern const u32 sTitleIntroCollisionWarningBgTilemap[368];
extern const u16 sTitleIntroCollisionWarningBgPal[16 * PAL_ROW];

extern const struct FrameData sTitleIntroTimeAndDistanceOam[57];
extern const struct FrameData sTitleIntroMovingGridLinesOam[9];
extern const struct FrameData sTitleIntroBslSamusShipsAndWarningTextOam[3];
extern const struct FrameData sTitleIntroAsteroidsPopUpOam[20];
extern const struct FrameData sTitleIntroScrollingTextOam_Starting[34];
extern const struct FrameData sTitleIntroScrollingTextOam_Running[56];
extern const struct FrameData sTitleIntroDistanceDigitsOam_OnesAndFractionals[11];
extern const struct FrameData sTitleIntroDistanceDigitsOam_Tens[11];
extern const struct FrameData sTitleIntroDistanceDigitsOam_Hundreds[11];
extern const struct FrameData sTitleIntroTimerDigitOam_Ones[11];
extern const struct FrameData sTitleIntroTimerDigitOam_Tens[7];

extern const u16 sTitleIntroCollisionWarningObjPal[16 * PAL_ROW];

extern const u32 sMonologueElevatorBgGfx_Sectors[3517];

extern const u32 sMonologueTextCursorGfx[50];

extern const u32 sMonologueElevatorObjGfx_PowerSuit[2808];

extern const u32 sCutsceneTextTilemap[318];
extern const u32 sMonologueElevatorTilemap_Sectors[551];

extern const u32 sMonologueElevatorLightBeamTilemap[66];

extern const u16 sMonologueBgPal[12 * PAL_ROW];
extern const u16 sCutsceneTextPal[4 * PAL_ROW];
extern const u16 sMonologueTextCursorPal[1 * PAL_ROW];
extern const u16 sMonologueElevatorBgPal_Sectors[11 * PAL_ROW];
extern const u16 sMonologueElevatorObjPal_PowerSuit[6 * PAL_ROW];

extern const struct FrameData sMonologueElevatorSamusOam_PowerSuit[5];
extern const struct FrameData sMonologueElevatorCrossmemberOam_1[2];
extern const struct FrameData sMonologueCursorOam_Typing[3];
extern const struct FrameData sMonologueCursorOam_NextPage[7];

extern const u32 sMonologueElevatorBgGfx_MainDeck[3931];
extern const u32 sMonologueElevatorObjGfx_VariaSuit[2771];

extern const struct FrameData sMonologueElevatorSamusOam_VariaSuit[5];
extern const struct FrameData sMonologueElevatorCrossmemberOam_2[2];

extern const u16 sMonologueElevatorBgPal_MainDeck[11 * PAL_ROW];
extern const u16 sMonologueElevatorObjPal_VariaSuit[6 * PAL_ROW];

extern const u32 sMonologueElevatorTilemap_MainDeck[551];

extern const u32 sMonologueElevatorBgGfx_RestrictedLab[3517];
extern const u32 sMonologueElevatorObjGfx_GravitySuit[2770];

extern const struct FrameData sMonologueElevatorSamusOam_GravitySuit[5];
extern const struct FrameData sMonologueElevatorCrossmemberOam_3[2];

extern const u16 sMonologueElevatorBgPal_RestrictedLab[11 * PAL_ROW];
extern const u16 sMonologueElevatorObjPal_GravitySuit[6 * PAL_ROW];
extern const u32 sMonologueElevatorTilemap_RestrictedLab[551];

extern const u32 sFederationMonologueBgGfx[2342];
extern const u16 sFederationMonologueBgPal[12 * PAL_ROW];
extern const u32 sFederationMonologueBgTilemap[368];

#endif /* CUTSCENE_DATA_H */
