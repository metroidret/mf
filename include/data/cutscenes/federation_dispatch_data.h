#ifndef FEDERATION_DISPATCH_DATA_H
#define FEDERATION_DISPATCH_DATA_H

#include "types.h"

#include "gba/memory.h"

extern const u32 sFederationDispatchBgGfx[2551];
extern const u16 sFederationDispatchBgPal[5 * PAL_ROW];
extern const u32 sFederationDispatchTilemap_Foreground[191];
extern const u16 sFederationDispatchAnimatedBgPal[4 * PAL_ROW];
extern const u32 sFederationDispatchTilemap_Background[307];
extern const u32 sFederationDispatchObjGfx[467];
extern const u16 sFederationDispatchObjPal[2 * PAL_ROW];

extern const struct FrameData sFederationDispatchNavigationPanelOam_BlueGlow[5];
extern const struct FrameData sFederationDispatchNavigationPanelOam_GreenGlow[5];
extern const struct FrameData sFederationDispatchNavigationScreenOam_Activating[8];
extern const struct FrameData sOam_679310[8];
extern const struct FrameData sFederationDispatchNavigationScreenOam_DisplayingText[7];
extern const struct FrameData sOam_679388[3];
extern const struct FrameData sFederationDispatchNavigationPanelOam[2];
extern const struct FrameData sFederationDispatchNavigationPadOam[2];
extern const struct FrameData sOam_6793c0[2];
extern const struct FrameData sOam_6793d0[5];
extern const struct FrameData sOam_6793f8[5];

#endif /* FEDERATION_DISPATCH_DATA_H */
