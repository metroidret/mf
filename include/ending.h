#ifndef ENDING_H
#define ENDING_H

#include "types.h"

boolu32 CreditsHandler(void);
void EndingInitFunctionsVBlank(void);
void CreditsVBlank(void);
void EndingSamusPosingVBlank(void);
void EndingImageVBlank(void);
void EndingSamusPosingHBlankCode(void);
void CreditsInit(void);
boolu32 CreditsProcess(void);
u32 CreditsDisplayLine(u32 line);
boolu32 EndingSamusPosingInit(void);
boolu32 EndingFadeIn(void);
boolu32 EndingSamusPosing(void);
boolu32 EndingSamusPosingTransforming(void);
boolu32 EndingImageInit(void);
boolu32 EndingImage(void);

#endif /* ENDING_H */
