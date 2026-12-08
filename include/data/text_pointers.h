#ifndef TEXT_POINTERS_H
#define TEXT_POINTERS_H

#include "types.h"
#include "constants/game_state.h"
#include "constants/text.h"

extern const u16** sMonologueTextPointers[LANGUAGE_COUNT];

extern const u16* sMessageTextJapanesePointers[MESSAGE_COUNT];
extern const u16* sLocationTextJapanesePointers[LT_COUNT];

extern const u16* sMessageTextHiraganaPointers[MESSAGE_COUNT];
extern const u16* sLocationTextHiraganaPointers[LT_COUNT];

extern const u16* sMessageTextEnglishPointers[MESSAGE_COUNT];
extern const u16* sLocationTextEnglishPointers[LT_COUNT];

extern const u16* sMessageTextGermanPointers[MESSAGE_COUNT];
extern const u16* sLocationTextGermanPointers[LT_COUNT];

extern const u16* sMessageTextFrenchPointers[MESSAGE_COUNT];
extern const u16* sLocationTextFrenchPointers[LT_COUNT];

extern const u16* sMessageTextItalianPointers[MESSAGE_COUNT];
extern const u16* sLocationTextItalianPointers[LT_COUNT];

extern const u16* sMessageTextSpanishPointers[MESSAGE_COUNT];
extern const u16* sLocationTextSpanishPointers[LT_COUNT];

extern const u16** sLocationTextPointers[LANGUAGE_COUNT];
extern const u16** sMessageTextPointers[LANGUAGE_COUNT];

extern const u16* sNavConversationTextJapanesePointers[NCT_COUNT];
extern const u16* sPauseScreenTextJapanesePointers[PST_COUNT];

extern const u16* sNavConversationTextHiraganaPointers[NCT_COUNT];
extern const u16* sPauseScreenTextHiraganaPointers[PST_COUNT - 3];

extern const u16* sNavConversationTextEnglishPointers[NCT_COUNT];
extern const u16* sPauseScreenTextEnglishPointers[PST_COUNT];

extern const u16* sNavConversationTextGermanPointers[NCT_COUNT];
extern const u16* sPauseScreenTextGermanPointers[PST_COUNT];

extern const u16* sNavConversationTextFrenchPointers[NCT_COUNT];
extern const u16* sPauseScreenTextFrenchPointers[PST_COUNT];

extern const u16* sNavConversationTextItalianPointers[NCT_COUNT];
extern const u16* sPauseScreenTextItalianPointers[PST_COUNT];

extern const u16* sNavConversationTextSpanishPointers[NCT_COUNT];
extern const u16* sPauseScreenTextSpanishPointers[PST_COUNT];

extern const u16* sMonologueTextJapanesePointers[MONOLOGUE_COUNT];
extern const u16* sMonologueTextEnglishPointers[MONOLOGUE_COUNT];
extern const u16* sMonologueTextGermanPointers[MONOLOGUE_COUNT];
extern const u16* sMonologueTextFrenchPointers[MONOLOGUE_COUNT];
extern const u16* sMonologueTextItalianPointers[MONOLOGUE_COUNT];
extern const u16* sMonologueTextSpanishPointers[MONOLOGUE_COUNT];

#endif /* TEXT_POINTERS_H */
