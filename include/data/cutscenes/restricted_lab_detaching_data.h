#ifndef RESTRICTED_LAB_DETACHING_DATA_H
#define RESTRICTED_LAB_DETACHING_DATA_H

#include "types.h"

#include "gba/memory.h"

extern const u32 sRestrictedLabDetachingBgGfx[4331];
extern const u32 sRestrictedLabDetachingObjGfx[3128];

extern const struct FrameData sRestrictedLabDetachingBslOam_Side1[2];
extern const struct FrameData sRestrictedLabDetachingBslOam_Side2[2];
extern const struct FrameData sRestrictedLabDetachingLabOam_Detaching[2];
extern const struct FrameData sRestrictedLabDetachingBslOam_Below[2];
extern const struct FrameData sRestrictedLabDetachingLabOam_FallingBelow[2];
extern const struct FrameData sRestrictedLabDetachingBslOam_FarFlashing[5];
extern const struct FrameData sRestrictedLabDetachingBslLightOam[6];
extern const struct FrameData sRestrictedLabDetachingDebrisOam_1[6];
extern const struct FrameData sRestrictedLabDetachingDebrisOam_2[2];
extern const struct FrameData sRestrictedLabDetachingDebrisOam_3[2];
extern const struct FrameData sRestrictedLabDetachingDebrisOam_4[2];
extern const struct FrameData sRestrictedLabDetachingDebrisOam_5[2];
extern const struct FrameData sRestrictedLabDetachingDebrisOam_6[2];
extern const struct FrameData sRestrictedLabDetachingDebrisOam_7[2];
extern const struct FrameData sRestrictedLabDetachingDebrisOam_8[2];
extern const struct FrameData sRestrictedLabDetachingDebrisOam_9[2];
extern const struct FrameData sRestrictedLabDetachingDebrisOam_10[2];
extern const struct FrameData sRestrictedLabDetachingDebrisOam_11[2];
extern const struct FrameData sBslExplodingExplosionOam[12];
extern const struct FrameData sRestrictedLabDetachingBslOam_Above[2];
extern const struct FrameData sRestrictedLabDetachingExplosionOam_Small[7];
extern const struct FrameData sRestrictedLabDetachingSmokeParticleOam[5];
extern const struct FrameData sRestrictedLabDetachingExplosionParticleOam[5];
extern const struct FrameData sRestrictedLabDetachingFlamesOam[5];
extern const struct FrameData sRestrictedLabDetachingLabOam_FallingAbove[2];
extern const struct FrameData sBslExplodingBslOam_CloseUp[2];
extern const struct FrameData sBslExplodingBslOam_Far[2];

extern const u16 sRestrictedLabDetachingExplosionFlashPal[16 * PAL_ROW];
extern const u16 sRestrictedLabDetachingObjPal[16 * PAL_ROW];
extern const u16 sRestrictedLabDetachingBslLightsPal_1[16 * PAL_ROW];
extern const u16 sRestrictedLabDetachingBslLightsPal_2[16 * PAL_ROW];
extern const u16 sRestrictedLabDetachingBslLightsPal_3[16 * PAL_ROW];

extern const u32 sRestrictedLabDetachingExplosionFlashTilemap[418];
extern const u32 sRestrictedLabDetachingSpaceTilemap[318];

extern const u16 sRestrictedLabDetachingBgPal[16 * PAL_ROW];

extern const u8 sMiscCutsceneOamXFlipOffsets[3][4];

extern const u32 sBslExplodingLightBeamsThroughCracksTilemap[277];
extern const u32 sBslExplodingBslCloseUpSpaceTilemap[236];

#endif /* RESTRICTED_LAB_DETACHING_DATA_H */
