#include "globals.h"

#include "menus/language_select.h"
#include "constants/game_state.h"

bools32 SetLanguage(s8 language)
{
    gLanguage = LANGUAGE_ENGLISH;
    return TRUE;
};

void LanguageSelectInit(void)
{
    WRITE_16(REG_IME, 0);
    WRITE_16(REG_DISPSTAT, READ_16(REG_DISPSTAT) & ~DSTAT_IF_HBLANK);
    WRITE_16(REG_IE, READ_16(REG_IE) & ~IF_HBLANK);
    WRITE_16(REG_IME, IF_VBLANK);
    WRITE_16(REG_DISPCNT, 0);
    WRITE_16(REG_BLDCNT, UCHAR_MAX);
    gWrittenToBldy = BLDY_MAX_VALUE;
    WRITE_16(REG_BLDY, BLDY_MAX_VALUE);

    WRITE_16(REG_BG3CNT, 0);
    WRITE_16(REG_BG2CNT, 0);
    WRITE_16(REG_BG1CNT, 0);
    WRITE_16(REG_BG0CNT, 0);

    WRITE_16(REG_BG0HOFS, 0);
    WRITE_16(REG_BG0VOFS, 0);
    WRITE_16(REG_BG1HOFS, 0);
    WRITE_16(REG_BG1VOFS, 0);
    WRITE_16(REG_BG2HOFS, 0);
    WRITE_16(REG_BG2VOFS, 0);
    WRITE_16(REG_BG3HOFS, 0);
    WRITE_16(REG_BG3VOFS, 0);

    WRITE_16(REG_DISPCNT, 0);

    CallbackSetVBlank(LanguageSelectVBlank);
}

void LanguageSelectVBlank(void)
{
    return;
}

bools32 unk_a147c(void)
{
    return TRUE;
};
