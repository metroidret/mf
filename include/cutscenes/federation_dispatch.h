#ifndef FEDERATION_DISPATCH_CUTSCENE_H
#define FEDERATION_DISPATCH_CUTSCENE_H

#include "macros.h"

#include "structs/misc_cutscene.h"

MAKE_ENUM(u8, FederationDispatchOamType) {
    FEDERATION_DISPATCH_OAM_TYPE_NONE,
    FEDERATION_DISPATCH_OAM_TYPE_NAVIGATION_PAD,
    FEDERATION_DISPATCH_OAM_TYPE_NAVIGATION_PANEL_GLOW,
    FEDERATION_DISPATCH_OAM_TYPE_NAVIGATION_PANEL,
    FEDERATION_DISPATCH_OAM_TYPE_NAVIGATION_SCREEN
};

boolu32 CutsceneFederationDispatch(void);
void CutsceneFederationDispatchInit(void);
boolu32 CutsceneFederationDispatchProcess(void);
u8 CutsceneFederationDispatchSetupOam(FederationDispatchOamType type, s16 xPosition, s16 yPosition);
void CutsceneFederationDispatchProcessNavigationPanel(struct MiscCutsceneOam* pOam);
void CutsceneFederationDispatchProcessIncomingDispatch(struct MiscCutsceneOam* pOam);
void CutsceneFederationDispatchVBlank(void);
void CutsceneFederationDispatchInitVBlank(void);

#endif /* FEDERATION_DISPATCH_CUTSCENE_H */
