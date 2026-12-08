#ifndef PAUSE_DEBUG_DATA_H
#define PAUSE_DEBUG_DATA_H

#include "types.h"
#include "constants/event.h"
#include "constants/menus/pause_debug.h"

#define EVENT_NAME_SIZE 28
extern const u8 sPauseDebugEventNames[EVENT_END][EVENT_NAME_SIZE];

extern const u8 sPauseDebugLocationSectionInfo[2][2];
extern const u8 sPauseDebugSectionInfo[PAUSE_DEBUG_SECTION_COUNT][5];

#endif /* PAUSE_DEBUG_DATA_H */
