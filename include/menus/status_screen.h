#ifndef STATUS_SCREEN_H
#define STATUS_SCREEN_H

#include "types.h"

void StatusScreenHandler(void);
void StatusScreenDrawEverything(void);
void StatusScreenDrawNumber(u8 section, u16 value, u8 palette, boolu8 leftAligned);
void StatusScreenDrawBeamOrSuit(u8 section, u8 value);
void StatusScreenDrawMissileOrBomb(u8 section, u8 value);
void StatusScreenDrawMisc(u8 section, u8 value);
void StatusScreenRemoveAmmoHeader(u8 ammoType);

bools32 EasySleepMenuHandler(void);

#endif /* STATUS_SCREEN_H */
