#ifndef SECRET_CONVERSATION_DATA_H
#define SECRET_CONVERSATION_DATA_H

#include "types.h"

#include "gba/memory.h"

extern const u32 sSecretConversationBgGfx[2551];
extern const u16 sSecretConversationBgPal[5 * PAL_ROW];
extern const u32 sSecretConversationTilemap_Foreground[191];
extern const u16 sSecretConversationAnimatedBgPal[4 * PAL_ROW];
extern const u32 sSecretConversationTilemap_Background[307];
extern const u32 sSecretConversationObjGfx[467];
extern const u16 sSecretConversationObjPal[2 * PAL_ROW];

extern const struct FrameData sSecretConversationNavigationPanelOam_BlueGlow[5];
extern const struct FrameData sSecretConversationNavigationPanelOam_GreenGlow[5];
extern const struct FrameData sSecretConversationNavigationScreenOam_Activating[8];
extern const struct FrameData sOam_679310[8];
extern const struct FrameData sSecretConversationNavigationScreenOam_DisplayingText[7];
extern const struct FrameData sOam_679388[3];
extern const struct FrameData sSecretConversationNavigationPanelOam[2];
extern const struct FrameData sSecretConversationNavigationPadOam[2];
extern const struct FrameData sOam_6793c0[2];
extern const struct FrameData sOam_6793d0[5];
extern const struct FrameData sOam_6793f8[5];

#endif /* SECRET_CONVERSATION_DATA_H */
