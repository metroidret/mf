#ifndef NAV_CONVERSATION_GRAPHICS_H
#define NAV_CONVERSATION_GRAPHICS_H

#include "types.h"

void ProcessPauseScreenText(void);
void ProcessEasySleepText(void);
u8 GetFlashingSectorNumber(void);

void NavConversationLoadPopUpGraphics(void);
void NavConversationCallPopUpHandler(void);
void NavConversationInitPopUpGraphics(void);
void NavConversationFadeInPopUpPalette(void);
void NavConversationUpdatePopUpGraphics(void);
void NavConversationClearPopUpGraphics(void);
void NavConversationUpdatePopUpAnimatedColor(void);

void NavConversationUpdateAnimatedPalettes(void);

void NavConversationLoadCloseUpGraphics(void);
void NavConversationCloseUpHandler(void);

void NavConversationInitBslDiagram(void);
void NavConversationUpdateBslDiagram(void);
void NavConversationComputeBslDiagramRotation(void);

#endif /* NAV_CONVERSATION_GRAPHICS_H */
