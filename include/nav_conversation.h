#ifndef NAV_CONVERSATION_H
#define NAV_CONVERSATION_H

#include "types.h"

void NavConversationProcessText(void);
bools32 NavConversationProcessObjectivePromptText(u8 messageOffset);
void NavConversationGetCurrentConversation(void);
bools32 NavConversationHandler(void);
void NavConversationSetupOam(void);
void NavConversationUpdateTarget(boolu8 updateOam);
bools32 NavigationConverstionFindTarget(void);
void NavigationConversionScrollToTarget(void);
bools32 NavConversationScrollMapToTarget(u8 xPosition, u8 yPosition);
void NavConversationPopUpHandler(void);
void NavConversationTransitionHandler(void);

#endif /* NAV_CONVERSATION_H */
