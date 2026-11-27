#ifndef SECRET_CONVERSATION_CUTSCENE_H
#define SECRET_CONVERSATION_CUTSCENE_H

#include "macros.h"

#include "structs/misc_cutscene.h"

MAKE_ENUM(u8, SecretConversationOamType) {
	SECRET_CONVERSATION_OAM_TYPE_NONE,
	SECRET_CONVERSATION_OAM_TYPE_NAVIGATION_PAD,
	SECRET_CONVERSATION_OAM_TYPE_NAVIGATION_PANEL_GLOW,
	SECRET_CONVERSATION_OAM_TYPE_NAVIGATION_PANEL,
	SECRET_CONVERSATION_OAM_TYPE_NAVIGATION_SCREEN
};

boolu32 CutsceneSecretConversation(void);
void CutsceneSecretConversationInit(void);
boolu32 CutsceneSecretConversationProcess(void);
u8 CutsceneSecretConversationSetupOam(SecretConversationOamType type, s16 xPosition, s16 yPosition);
void CutsceneSecretConversationProcessNavigationPanel(struct MiscCutsceneOam* pOam);
void CutsceneSecretConversationProcessIncomingDispatch(struct MiscCutsceneOam* pOam);
void CutsceneSecretConversationVBlank(void);
void CutsceneSecretConversationInitVBlank(void);

#endif /* SECRET_CONVERSATION_CUTSCENE_H */
