#ifndef GUNSHIP_END_DATA_H
#define GUNSHIP_END_DATA_H

#include "types.h"
#include "oam.h"

extern const u32 sGunshipEndGfx[7 * 512];
extern const u16 sGunshipEndPal[7 * 16];

extern const s16 sGunshipEnd_WaitingToEnter_YVelocity[114];
extern const s16 sGunshipEnd_VerticalHoverOffset[96];
extern const u8 sGunshipEnd_Rotation[12];
extern const u16 sGunshipEnd_ApproachScaling[32];
extern const u16 sGunshipEnd_TakeoffScaling[68];

extern const struct FrameData sGunshipEndOam_Unused_39eb38[2];
extern const struct FrameData sGunshipEndOam_WaitingForSamus[7];
extern const struct FrameData sGunshipEndOam_Unused_39eb80[7];
extern const struct FrameData sGunshipEndBeamOam_Idle[5];
extern const struct FrameData sGunshipEndOam_Unused_39ebe0[5];
extern const struct FrameData sGunshipEndOam_StartingEngine2_A[5];
extern const struct FrameData sGunshipEndBottomOam_Idle[7];
extern const struct FrameData sGunshipEndOam_Waiting[2];
extern const struct FrameData sGunshipEndOam_StartingEngine2_B[3];

#endif /* GUNSHIP_END_DATA_H */
