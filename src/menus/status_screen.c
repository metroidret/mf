#include "menus/status_screen.h"
#include "gba/keys.h"
#include "globals.h"
#include "syscalls.h"

#include "data/menus/pause_screen_misc_data.h"
#include "data/menus/status_screen_data.h"

#include "constants/audio.h"
#include "constants/samus.h"
#include "constants/menus/status_screen.h"

#include "structs/samus.h"

extern const u8* sStatusScreenItemFlagsPointers[5];

/**
 * @brief 7e678 | 34 | Handler for the status screen
 * 
 */
void StatusScreenHandler(void)
{
    if ((gChangedInput & (KEY_B | KEY_L | KEY_R)) && !PAUSE_SCREEN_DATA.subMenuStage) 
    {
        PAUSE_SCREEN_SUB_STATE.state = 7;
        PAUSE_SCREEN_DATA.timer = 0;
        PAUSE_SCREEN_DATA.subMenuStage = 0;
    }
}

/**
 * @brief 7e6ac | a8 | Draws everything on the status screen menu
 * 
 */
void StatusScreenDrawEverything(void)
{
    StatusScreenDrawBeamOrSuit(STATUS_SECTION_BEAM, gEquipment.beamStatus);
    StatusScreenDrawMissileOrBomb(STATUS_SECTION_MISSILE, gEquipment.weaponsStatus);
    StatusScreenDrawBeamOrSuit(STATUS_SECTION_SUIT, gEquipment.suitMiscStatus);
    StatusScreenDrawMissileOrBomb(STATUS_SECTION_BOMB, gEquipment.weaponsStatus);
    StatusScreenDrawMisc(STATUS_SECTION_MISC, gEquipment.suitMiscStatus);
    StatusScreenDrawNumber(STATUS_SECTION_ENERGY_CURRENT, gEquipment.currentEnergy, 6, FALSE);
    StatusScreenDrawNumber(STATUS_SECTION_ENERGY_MAX, gEquipment.maxEnergy, 3, TRUE);

    if (gEquipment.weaponsStatus & MBF_MISSILES)
    {
        StatusScreenDrawNumber(STATUS_SECTION_MISSILES_CURRENT, gEquipment.currentMissiles, 6, FALSE);
        StatusScreenDrawNumber(STATUS_SECTION_MISSILES_MAX, gEquipment.maxMissiles, 3, TRUE);
    } 
    else
    {
        StatusScreenRemoveAmmoHeader(1);
    }

    if ((gEquipment.weaponsStatus & (MBF_BOMBS | MBF_POWER_BOMBS)) == (MBF_BOMBS | MBF_POWER_BOMBS))
    {
        StatusScreenDrawNumber(STATUS_SECTION_POWER_BOMBS_CURRENT, gEquipment.currentPowerBombs, 6, FALSE);
        StatusScreenDrawNumber(STATUS_SECTION_POWER_BOMBS_MAX, gEquipment.maxPowerBombs, 3, TRUE);
        return;
    }

    StatusScreenRemoveAmmoHeader(2);
}

/**
 * @brief 7e754 | e0 | Draws a number on the status screen
 * 
 * @param section Status screen section
 * @param value Number to draw
 * @param palette Palette
 * @param leftAligned If the number should be left aligned
 */
void StatusScreenDrawNumber(u8 section, u16 value, u8 palette, boolu8 leftAligned)
{
    u16* dst;
    s32 width;
    s32 divisor;
    bools32 nonZeroSeen;
    s32 offset;
    s32 tile;

    dst = VRAM_BASE + 0xC800;
    // yStart * 32 + xStart
    dst += sStatusScreenSectionPositions[section][0] * 32 + sStatusScreenSectionPositions[section][2];
    // xEnd - xStart
    width = sStatusScreenSectionPositions[section][3] - sStatusScreenSectionPositions[section][2];
    divisor = sPauseDebugNumbersIncrementValues[width];
    width++;

    nonZeroSeen = FALSE;
    offset = 0;

    while (divisor > 0)
    {
        tile = (value / divisor) % 10;
        if (tile == 0)
        {
            if (!nonZeroSeen)
            {
                if (leftAligned)
                    tile = 0;
                else
                    tile = 0x8C;
            }
            else
            {
                tile = 0x80;
            }
        }
        else
        {
            nonZeroSeen = TRUE;
            tile += 0x80;
        }

        if (tile != 0)
            dst[offset] = (palette << 12) | tile;
        else
            offset--;

        divisor /= 10;
        offset++;
    }

    while (width != offset)
        dst[offset++] = (palette << 12) | 0x8C;
}

/**
 * @brief 7e834 | 148 | Draws the beam or suit status
 * 
 * @param section Status screen section
 * @param value Beam or suit status
 */
void StatusScreenDrawBeamOrSuit(u8 section, u8 value)
{
    u16* src;
    u16* dst;
    s32 index;
    s32 dstOffset;
    s32 srcOffset;
    s32 i;
    s32 j;

    src = VRAM_BASE + 0xC800;
    dst = VRAM_BASE + 0xC800;
    index = 0;

    for (i = 0; i < sStatusScreenSectionSizes[section]; i++)
    {
        dstOffset = ((sStatusScreenSectionPositions[section][0] + (i + 1)) * 32) + sStatusScreenSectionPositions[section][2];
        srcOffset = ((sStatusScreenSectionSourcePositions[section][0] + (i + 1)) * 32) + sStatusScreenSectionSourcePositions[section][2];

        if (sStatusScreenItemFlagsPointers[section][i] & value)
        {
            index = i + 1;

            for (j = 0; j <= sStatusScreenSectionPositions[section][3] - sStatusScreenSectionPositions[section][2]; j++)
                dst[dstOffset + j] = src[srcOffset + j];
        }
    }

    if (index != 0)
    {
        dstOffset = ((sStatusScreenSectionPositions[section][0] + 1 + index) * 32) + sStatusScreenSectionPositions[section][2];
        srcOffset = (sStatusScreenSectionSourcePositions[section][1] * 32) + sStatusScreenSectionSourcePositions[section][2];
        
        for (j = 0; j <= sStatusScreenSectionPositions[section][3] - sStatusScreenSectionPositions[section][2]; j++)
            dst[dstOffset + j] = src[srcOffset + j];
    }
}

/**
 * @brief 7e97c | 15c | Draws the missile or bomb status
 * 
 * @param section Status screen section
 * @param value Missile or bomb status
 */
void StatusScreenDrawMissileOrBomb(u8 section, u8 value)
{
    u16* src;
    u16* dst;
    s32 index;
    s32 dstOffset;
    s32 srcOffset;
    s32 i;
    s32 j;

    src = VRAM_BASE + 0xC800;
    dst = VRAM_BASE + 0xC800;
    index = -1;

    for (i = 0; i < sStatusScreenSectionSizes[section]; i++)
    {
        dstOffset = ((sStatusScreenSectionPositions[section][0] + i) * 32) + sStatusScreenSectionPositions[section][2];
        srcOffset = ((sStatusScreenSectionSourcePositions[section][0] + i) * 32) + sStatusScreenSectionSourcePositions[section][2];

        if (sStatusScreenItemFlagsPointers[section][i] & value)
        {
            index = i;

            for (j = 0; j <= sStatusScreenSectionPositions[section][3] - sStatusScreenSectionPositions[section][2]; j++)
                dst[dstOffset + j] = src[srcOffset + j];
        }
        else if (i == 0)
        {
            return;
        }
    }

    if (index >= 0)
    {
        dstOffset = ((sStatusScreenSectionPositions[section][0] + 1 + index) * 32) + sStatusScreenSectionPositions[section][2];
        srcOffset = (sStatusScreenSectionSourcePositions[section][1] * 32) + sStatusScreenSectionSourcePositions[section][2];
        
        for (j = 0; j <= sStatusScreenSectionPositions[section][3] - sStatusScreenSectionPositions[section][2]; j++)
            dst[dstOffset + j] = src[srcOffset + j];
    }
}

/**
 * @brief 7ead8 | 1b4 | Draws the misc status
 * 
 * @param section Status screen section
 * @param value Misc status
 */
void StatusScreenDrawMisc(u8 section, u8 value)
{
    u16* src;
    u16* dst;
    s32 index;
    s32 dstOffset;
    s32 srcOffset;
    s32 i;
    s32 j;

    src = VRAM_BASE + 0xC800;
    dst = VRAM_BASE + 0xC800;
    index = 0;

    for (i = 0; i < sStatusScreenSectionSizes[section]; i++)
    {
        dstOffset = ((sStatusScreenSectionPositions[section][0] + (i + 1)) * 32) + sStatusScreenSectionPositions[section][2];
        srcOffset = ((sStatusScreenSectionSourcePositions[section][0] + (i + 1)) * 32) + sStatusScreenSectionSourcePositions[section][2];

        if (sStatusScreenItemFlagsPointers[section][i] & value)
        {
            index = i + 1;

            for (j = 0; j <= sStatusScreenSectionPositions[section][3] - sStatusScreenSectionPositions[section][2]; j++)
                dst[dstOffset + j] = src[srcOffset + j];
        }
    }

    if (index != 0)
    {
        for (i = 0; i < 2; i++)
        {
            if (i == 0)
            {
                index++;
                dstOffset = ((sStatusScreenSectionPositions[section][0] + index) * 32) + sStatusScreenSectionPositions[section][2];
                srcOffset = (sStatusScreenSectionSourcePositions[section][1] * 32) + sStatusScreenSectionSourcePositions[section][2];
            }
            else
            {
                dstOffset = (sStatusScreenSectionPositions[section][0] * 32) + sStatusScreenSectionPositions[section][2];
                srcOffset = (sStatusScreenSectionSourcePositions[section][0] * 32) + sStatusScreenSectionSourcePositions[section][2];
            }
        
            for (j = 0; j <= sStatusScreenSectionPositions[section][3] - sStatusScreenSectionPositions[section][2]; j++)
                dst[dstOffset + j] = src[srcOffset + j];
        }
    }
}

/**
 * @brief 7ec8c | 94 | Removes an ammo header from the status screen
 * 
 * @param ammoType Ammo type (1 for missiles, 2 for power bombs)
 */
void StatusScreenRemoveAmmoHeader(u8 ammoType)
{
    s32 index;
    u16* src;
    u16* dst;
    s32 i;
    s32 srcOffset;
    s32 dstOffset;
    s32 j;

    if (ammoType == 1)
        index = 1;
    else if (ammoType == 2)
        index = 2;
    else
        return;

    src = VRAM_BASE + 0xC800;
    dst = VRAM_BASE + 0xC800;

    for (i = 0; i < 2; i++)
    {
        dstOffset = ((sStatusScreenAmmoPositions[index][0] + i) * 32) + sStatusScreenAmmoPositions[index][2];
        srcOffset = ((sStatusScreenAmmoPositions[0][0] + i) * 32) + sStatusScreenAmmoPositions[0][2];

        for (j = 0; j <= sStatusScreenAmmoPositions[0][3] - sStatusScreenAmmoPositions[0][2]; j++)
            dst[dstOffset + j] = src[srcOffset + j];
    }
}

/**
 * @brief Handler for the easy sleep menu
 * 
 * @return s32 bool, leaving
 */
bools32 EasySleepMenuHandler(void)
{
    bools32 leaving;
    u16 ie;

    leaving = FALSE;

    switch (PAUSE_SCREEN_DATA.subMenuStage)
    {
        case 0:
            if (gChangedInput & KEY_A)
            {
                SoundPlay(SOUND_1FB);
                leaving = TRUE;
            }
            else if (gChangedInput & KEY_LEFT)
            {
                PAUSE_SCREEN_DATA.subMenuStage = 1;
                PAUSE_SCREEN_DATA.oam[1].xPosition = 0x3C;
                SoundPlay(SOUND_1FA);
            }
            else if (gChangedInput & (KEY_B | KEY_L | KEY_R))
            {
                leaving = TRUE;
            }
            break;

        case 1:
            if (gChangedInput & KEY_A)
            {
                SoundPlay(SOUND_1FB);
                PAUSE_SCREEN_DATA.subMenuStage = 2;
                PAUSE_SCREEN_DATA.timer = 0;
            }
            else if (gChangedInput & KEY_RIGHT)
            {
                PAUSE_SCREEN_DATA.subMenuStage = 0;
                PAUSE_SCREEN_DATA.oam[1].xPosition = 0x8C;
                SoundPlay(SOUND_1FA);
            }
            else if (gChangedInput & (KEY_B | KEY_L | KEY_R))
            {
                leaving = TRUE;
            }
            break;

        case 2:
            PAUSE_SCREEN_DATA.timer++;
            if (PAUSE_SCREEN_DATA.timer > CONVERT_SECONDS(0.5f))
            {
                PAUSE_SCREEN_DATA.subMenuStage++;
                PAUSE_SCREEN_DATA.timer = 0;
            }
            break;

        case 3:
            PAUSE_SCREEN_DATA.dispcnt ^= DCNT_BLANK;
            PAUSE_SCREEN_DATA.subMenuStage++;
            break;

        case 4:
            // Setup key control to exit easy sleep
            WRITE_16(REG_KEY_CONTROL, KEY_CONTROL_ENABLE | KEY_CONTROL_ALL_INPUTS | KEY_SELECT | KEY_L | KEY_R);

            // Setup interrupt enable flags
            WRITE_16(REG_IME, FALSE);
            ie = READ_16(REG_IE);
            WRITE_16(REG_IE, IF_KEYPAD | IF_GAMEPAK);
            WRITE_16(REG_IME, TRUE);

            // Disable sound
            SoundBias0();
            // Stop syscall
            SYSCALL(3);
            // Enable sound
            SoundBias1();

            // Retrieve interrupt enable flags
            WRITE_16(REG_IME, FALSE);
            WRITE_16(REG_IE, ie);
            WRITE_16(REG_IME, TRUE);

            PAUSE_SCREEN_DATA.dispcnt ^= DCNT_BLANK;
            PAUSE_SCREEN_DATA.oam[1].xPosition = 0x8C;
            PAUSE_SCREEN_DATA.subMenuStage++;
            break;

        case 5:
            if (gButtonInput == KEY_NONE)
                PAUSE_SCREEN_DATA.subMenuStage = 0;
            break;
    }

    if (leaving)
    {
        PAUSE_SCREEN_DATA.subMenuStage = 0;
        PAUSE_SCREEN_DATA.timer = 0;
    }

    return leaving;
}
