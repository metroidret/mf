#include "menus/file_select.h"
#include "globals.h"
#include "macros.h"

#include "data/menus/file_select_data.h"

#include "constants/audio.h"
#include "constants/menus/file_select.h"
#include "constants/game_state.h"

#include "structs/save_file.h"

const struct FrameData* sFileSelectFileOverlayOamPointers[5] = {
    sFileSelectFileOverlayOam_A,
    sFileSelectFileOverlayOam_B,
    sFileSelectFileOverlayOam_C,
    sFileSelectFileOverlayOam_None,
    sFileSelectFileOverlayOam_None
};

const struct FrameData* sFileSelectFileCopyOverlayOamPointers[3][3] = {
    [0] = {sFileSelectFileOverlayOam_CopyAtoB, sFileSelectFileOverlayOam_CopyAtoB, sFileSelectFileOverlayOam_CopyAtoC},
    [1] = {sFileSelectFileOverlayOam_CopyBtoA, sFileSelectFileOverlayOam_CopyBtoA, sFileSelectFileOverlayOam_CopyBtoC},
    [2] = {sFileSelectFileOverlayOam_CopyCtoA, sFileSelectFileOverlayOam_CopyCtoB, sFileSelectFileOverlayOam_CopyCtoB},
};

static u8 sBlob_79e8c8_79ea08[] = INCBIN_U8("data/Blob_79e8c8_79ea08.bin");

const u16* sFileSelectTextJapanesePointers[FST_COUNT] = {
    [FST_MENU_OPTIONS] = sFileSelectText_Japanese_MenuOptions,
    [FST_FILE_OPTIONS] = sFileSelectText_Japanese_FileOptions,
    [FST_COPY_PROMPT] = sFileSelectText_Japanese_CopyPrompt,
    [FST_COPY_WARNING] = sFileSelectText_Japanese_CopyWarning,
    [FST_ERASE_WARNING] = sFileSelectText_Japanese_EraseWarning,
    [FST_SAVE_DATA_A_CORRUPT_BACKUP] = sFileSelectText_Japanese_SaveDataACorrupt_Backup,
    [FST_SAVE_DATA_B_CORRUPT_BACKUP] = sFileSelectText_Japanese_SaveDataBCorrupt_Backup,
    [FST_SAVE_DATA_C_CORRUPT_BACKUP] = sFileSelectText_Japanese_SaveDataCCorrupt_Backup,
    [FST_SAVE_DATA_A_CORRUPT_ERASE] = sFileSelectText_Japanese_SaveDataACorrupt_Erase,
    [FST_SAVE_DATA_B_CORRUPT_ERASE] = sFileSelectText_Japanese_SaveDataBCorrupt_Erase,
    [FST_SAVE_DATA_C_CORRUPT_ERASE] = sFileSelectText_Japanese_SaveDataCCorrupt_Erase,
};

const u16* sMiscTextJapanesePointers[MISC_TEXT_COUNT] = {
    [MISC_TEXT_PRESS_START] = sMiscText_Japanese_PressStart,
    [MISC_TEXT_SELECT_LANGUAGE] = sMiscText_Japanese_SelectLanguage,
    [MISC_TEXT_TRY_AGAIN] = sMiscText_Japanese_TryAgain,
    [MISC_TEXT_YES_RETURN_TO_GAME] = sMiscText_Japanese_YesReturnToGame,
    [MISC_TEXT_NO_GO_TO_TITLE] = sMiscText_Japanese_NoGoToTitle,
    [MISC_TEXT_CLEAR_TIME] = sMiscText_Japanese_ClearTime,
    [MISC_TEXT_ITEM_COLLECTION_RATE] = sMiscText_Japanese_ItemCollectionRate,
    [MISC_TEXT_SEE_YOU_NEXT_MISSION] = sMiscText_Japanese_SeeYouNextMission,
    [MISC_TEXT_OPERATION_COMPLETE] = sMiscText_Japanese_OperationComplete,
    [MISC_TEXT_ERASE_DATA_LINE_1] = sMiscText_Japanese_EraseDataLine1,
    [MISC_TEXT_ERASE_DATA_LINE_2] = sMiscText_Japanese_EraseDataLine2,
    [MISC_TEXT_ERASE_DATA_CONFIRM_LINE_1] = sMiscText_Japanese_EraseDataConfirmLine1,
    [MISC_TEXT_ERASE_DATA_CONFIRM_LINE_2] = sMiscText_Japanese_EraseDataConfirmLine2,
    [MISC_TEXT_CONTINUE_START_OVER] = sMiscText_Japanese_ContinueStartOver,
};

const u16* sFileSelectTextEnglishPointers[FST_COUNT] = {
    [FST_MENU_OPTIONS] = sFileSelectText_English_MenuOptions,
    [FST_FILE_OPTIONS] = sFileSelectText_English_FileOptions,
    [FST_COPY_PROMPT] = sFileSelectText_English_CopyPrompt,
    [FST_COPY_WARNING] = sFileSelectText_English_CopyWarning,
    [FST_ERASE_WARNING] = sFileSelectText_English_EraseWarning,
    [FST_SAVE_DATA_A_CORRUPT_BACKUP] = sFileSelectText_English_SaveDataACorrupt_Backup,
    [FST_SAVE_DATA_B_CORRUPT_BACKUP] = sFileSelectText_English_SaveDataBCorrupt_Backup,
    [FST_SAVE_DATA_C_CORRUPT_BACKUP] = sFileSelectText_English_SaveDataCCorrupt_Backup,
    [FST_SAVE_DATA_A_CORRUPT_ERASE] = sFileSelectText_English_SaveDataACorrupt_Erase,
    [FST_SAVE_DATA_B_CORRUPT_ERASE] = sFileSelectText_English_SaveDataBCorrupt_Erase,
    [FST_SAVE_DATA_C_CORRUPT_ERASE] = sFileSelectText_English_SaveDataCCorrupt_Erase,
};

const u16* sMiscTextEnglishPointers[MISC_TEXT_COUNT] = {
    [MISC_TEXT_PRESS_START] = sMiscText_English_PressStart,
    [MISC_TEXT_SELECT_LANGUAGE] = sMiscText_English_SelectLanguage,
    [MISC_TEXT_TRY_AGAIN] = sMiscText_English_TryAgain,
    [MISC_TEXT_YES_RETURN_TO_GAME] = sMiscText_English_YesReturnToGame,
    [MISC_TEXT_NO_GO_TO_TITLE] = sMiscText_English_NoGoToTitle,
    [MISC_TEXT_CLEAR_TIME] = sMiscText_English_ClearTime,
    [MISC_TEXT_ITEM_COLLECTION_RATE] = sMiscText_English_ItemCollectionRate,
    [MISC_TEXT_SEE_YOU_NEXT_MISSION] = sMiscText_English_SeeYouNextMission,
    [MISC_TEXT_OPERATION_COMPLETE] = sMiscText_English_OperationComplete,
    [MISC_TEXT_ERASE_DATA_LINE_1] = sMiscText_English_EraseDataLine1,
    [MISC_TEXT_ERASE_DATA_LINE_2] = sMiscText_English_EraseDataLine2,
    [MISC_TEXT_ERASE_DATA_CONFIRM_LINE_1] = sMiscText_English_EraseDataConfirmLine1,
    [MISC_TEXT_ERASE_DATA_CONFIRM_LINE_2] = sMiscText_English_EraseDataConfirmLine2,
    [MISC_TEXT_CONTINUE_START_OVER] = sMiscText_English_ContinueStartOver,
};

const u16* sFileSelectTextGermanPointers[FST_COUNT] = {
    [FST_MENU_OPTIONS] = sFileSelectText_German_MenuOptions,
    [FST_FILE_OPTIONS] = sFileSelectText_German_FileOptions,
    [FST_COPY_PROMPT] = sFileSelectText_German_CopyPrompt,
    [FST_COPY_WARNING] = sFileSelectText_German_CopyWarning,
    [FST_ERASE_WARNING] = sFileSelectText_German_EraseWarning,
    [FST_SAVE_DATA_A_CORRUPT_BACKUP] = sFileSelectText_German_SaveDataACorrupt_Backup,
    [FST_SAVE_DATA_B_CORRUPT_BACKUP] = sFileSelectText_German_SaveDataBCorrupt_Backup,
    [FST_SAVE_DATA_C_CORRUPT_BACKUP] = sFileSelectText_German_SaveDataCCorrupt_Backup,
    [FST_SAVE_DATA_A_CORRUPT_ERASE] = sFileSelectText_German_SaveDataACorrupt_Erase,
    [FST_SAVE_DATA_B_CORRUPT_ERASE] = sFileSelectText_German_SaveDataBCorrupt_Erase,
    [FST_SAVE_DATA_C_CORRUPT_ERASE] = sFileSelectText_German_SaveDataCCorrupt_Erase,
};

const u16* sMiscTextGermanPointers[MISC_TEXT_COUNT] = {
    [MISC_TEXT_PRESS_START] = sMiscText_German_PressStart,
    [MISC_TEXT_SELECT_LANGUAGE] = sMiscText_German_SelectLanguage,
    [MISC_TEXT_TRY_AGAIN] = sMiscText_German_TryAgain,
    [MISC_TEXT_YES_RETURN_TO_GAME] = sMiscText_German_YesReturnToGame,
    [MISC_TEXT_NO_GO_TO_TITLE] = sMiscText_German_NoGoToTitle,
    [MISC_TEXT_CLEAR_TIME] = sMiscText_German_ClearTime,
    [MISC_TEXT_ITEM_COLLECTION_RATE] = sMiscText_German_ItemCollectionRate,
    [MISC_TEXT_SEE_YOU_NEXT_MISSION] = sMiscText_German_SeeYouNextMission,
    [MISC_TEXT_OPERATION_COMPLETE] = sMiscText_German_OperationComplete,
    [MISC_TEXT_ERASE_DATA_LINE_1] = sMiscText_German_EraseDataLine1,
    [MISC_TEXT_ERASE_DATA_LINE_2] = sMiscText_German_EraseDataLine2,
    [MISC_TEXT_ERASE_DATA_CONFIRM_LINE_1] = sMiscText_German_EraseDataConfirmLine1,
    [MISC_TEXT_ERASE_DATA_CONFIRM_LINE_2] = sMiscText_German_EraseDataConfirmLine2,
    [MISC_TEXT_CONTINUE_START_OVER] = sMiscText_German_ContinueStartOver,
};

const u16* sFileSelectTextFrenchPointers[FST_COUNT] = {
    [FST_MENU_OPTIONS] = sFileSelectText_French_MenuOptions,
    [FST_FILE_OPTIONS] = sFileSelectText_French_FileOptions,
    [FST_COPY_PROMPT] = sFileSelectText_French_CopyPrompt,
    [FST_COPY_WARNING] = sFileSelectText_French_CopyWarning,
    [FST_ERASE_WARNING] = sFileSelectText_French_EraseWarning,
    [FST_SAVE_DATA_A_CORRUPT_BACKUP] = sFileSelectText_French_SaveDataACorrupt_Backup,
    [FST_SAVE_DATA_B_CORRUPT_BACKUP] = sFileSelectText_French_SaveDataBCorrupt_Backup,
    [FST_SAVE_DATA_C_CORRUPT_BACKUP] = sFileSelectText_French_SaveDataCCorrupt_Backup,
    [FST_SAVE_DATA_A_CORRUPT_ERASE] = sFileSelectText_French_SaveDataACorrupt_Erase,
    [FST_SAVE_DATA_B_CORRUPT_ERASE] = sFileSelectText_French_SaveDataBCorrupt_Erase,
    [FST_SAVE_DATA_C_CORRUPT_ERASE] = sFileSelectText_French_SaveDataCCorrupt_Erase,
};

const u16* sMiscTextFrenchPointers[MISC_TEXT_COUNT] = {
    [MISC_TEXT_PRESS_START] = sMiscText_French_PressStart,
    [MISC_TEXT_SELECT_LANGUAGE] = sMiscText_French_SelectLanguage,
    [MISC_TEXT_TRY_AGAIN] = sMiscText_French_TryAgain,
    [MISC_TEXT_YES_RETURN_TO_GAME] = sMiscText_French_YesReturnToGame,
    [MISC_TEXT_NO_GO_TO_TITLE] = sMiscText_French_NoGoToTitle,
    [MISC_TEXT_CLEAR_TIME] = sMiscText_French_ClearTime,
    [MISC_TEXT_ITEM_COLLECTION_RATE] = sMiscText_French_ItemCollectionRate,
    [MISC_TEXT_SEE_YOU_NEXT_MISSION] = sMiscText_French_SeeYouNextMission,
    [MISC_TEXT_OPERATION_COMPLETE] = sMiscText_French_OperationComplete,
    [MISC_TEXT_ERASE_DATA_LINE_1] = sMiscText_French_EraseDataLine1,
    [MISC_TEXT_ERASE_DATA_LINE_2] = sMiscText_French_EraseDataLine2,
    [MISC_TEXT_ERASE_DATA_CONFIRM_LINE_1] = sMiscText_French_EraseDataConfirmLine1,
    [MISC_TEXT_ERASE_DATA_CONFIRM_LINE_2] = sMiscText_French_EraseDataConfirmLine2,
    [MISC_TEXT_CONTINUE_START_OVER] = sMiscText_French_ContinueStartOver,
};

const u16* sFileSelectTextItalianPointers[FST_COUNT] = {
    [FST_MENU_OPTIONS] = sFileSelectText_Italian_MenuOptions,
    [FST_FILE_OPTIONS] = sFileSelectText_Italian_FileOptions,
    [FST_COPY_PROMPT] = sFileSelectText_Italian_CopyPrompt,
    [FST_COPY_WARNING] = sFileSelectText_Italian_CopyWarning,
    [FST_ERASE_WARNING] = sFileSelectText_Italian_EraseWarning,
    [FST_SAVE_DATA_A_CORRUPT_BACKUP] = sFileSelectText_Italian_SaveDataACorrupt_Backup,
    [FST_SAVE_DATA_B_CORRUPT_BACKUP] = sFileSelectText_Italian_SaveDataBCorrupt_Backup,
    [FST_SAVE_DATA_C_CORRUPT_BACKUP] = sFileSelectText_Italian_SaveDataCCorrupt_Backup,
    [FST_SAVE_DATA_A_CORRUPT_ERASE] = sFileSelectText_Italian_SaveDataACorrupt_Erase,
    [FST_SAVE_DATA_B_CORRUPT_ERASE] = sFileSelectText_Italian_SaveDataBCorrupt_Erase,
    [FST_SAVE_DATA_C_CORRUPT_ERASE] = sFileSelectText_Italian_SaveDataCCorrupt_Erase,
};

const u16* sMiscTextItalianPointers[MISC_TEXT_COUNT] = {
    [MISC_TEXT_PRESS_START] = sMiscText_Italian_PressStart,
    [MISC_TEXT_SELECT_LANGUAGE] = sMiscText_Italian_SelectLanguage,
    [MISC_TEXT_TRY_AGAIN] = sMiscText_Italian_TryAgain,
    [MISC_TEXT_YES_RETURN_TO_GAME] = sMiscText_Italian_YesReturnToGame,
    [MISC_TEXT_NO_GO_TO_TITLE] = sMiscText_Italian_NoGoToTitle,
    [MISC_TEXT_CLEAR_TIME] = sMiscText_Italian_ClearTime,
    [MISC_TEXT_ITEM_COLLECTION_RATE] = sMiscText_Italian_ItemCollectionRate,
    [MISC_TEXT_SEE_YOU_NEXT_MISSION] = sMiscText_Italian_SeeYouNextMission,
    [MISC_TEXT_OPERATION_COMPLETE] = sMiscText_Italian_OperationComplete,
    [MISC_TEXT_ERASE_DATA_LINE_1] = sMiscText_Italian_EraseDataLine1,
    [MISC_TEXT_ERASE_DATA_LINE_2] = sMiscText_Italian_EraseDataLine2,
    [MISC_TEXT_ERASE_DATA_CONFIRM_LINE_1] = sMiscText_Italian_EraseDataConfirmLine1,
    [MISC_TEXT_ERASE_DATA_CONFIRM_LINE_2] = sMiscText_Italian_EraseDataConfirmLine2,
    [MISC_TEXT_CONTINUE_START_OVER] = sMiscText_Italian_ContinueStartOver,
};

const u16* sFileSelectTextSpanishPointers[FST_COUNT] = {
    [FST_MENU_OPTIONS] = sFileSelectText_Spanish_MenuOptions,
    [FST_FILE_OPTIONS] = sFileSelectText_Spanish_FileOptions,
    [FST_COPY_PROMPT] = sFileSelectText_Spanish_CopyPrompt,
    [FST_COPY_WARNING] = sFileSelectText_Spanish_CopyWarning,
    [FST_ERASE_WARNING] = sFileSelectText_Spanish_EraseWarning,
    [FST_SAVE_DATA_A_CORRUPT_BACKUP] = sFileSelectText_Spanish_SaveDataACorrupt_Backup,
    [FST_SAVE_DATA_B_CORRUPT_BACKUP] = sFileSelectText_Spanish_SaveDataBCorrupt_Backup,
    [FST_SAVE_DATA_C_CORRUPT_BACKUP] = sFileSelectText_Spanish_SaveDataCCorrupt_Backup,
    [FST_SAVE_DATA_A_CORRUPT_ERASE] = sFileSelectText_Spanish_SaveDataACorrupt_Erase,
    [FST_SAVE_DATA_B_CORRUPT_ERASE] = sFileSelectText_Spanish_SaveDataBCorrupt_Erase,
    [FST_SAVE_DATA_C_CORRUPT_ERASE] = sFileSelectText_Spanish_SaveDataCCorrupt_Erase,
};

const u16* sMiscTextSpanishPointers[MISC_TEXT_COUNT] = {
    [MISC_TEXT_PRESS_START] = sMiscText_Spanish_PressStart,
    [MISC_TEXT_SELECT_LANGUAGE] = sMiscText_Spanish_SelectLanguage,
    [MISC_TEXT_TRY_AGAIN] = sMiscText_Spanish_TryAgain,
    [MISC_TEXT_YES_RETURN_TO_GAME] = sMiscText_Spanish_YesReturnToGame,
    [MISC_TEXT_NO_GO_TO_TITLE] = sMiscText_Spanish_NoGoToTitle,
    [MISC_TEXT_CLEAR_TIME] = sMiscText_Spanish_ClearTime,
    [MISC_TEXT_ITEM_COLLECTION_RATE] = sMiscText_Spanish_ItemCollectionRate,
    [MISC_TEXT_SEE_YOU_NEXT_MISSION] = sMiscText_Spanish_SeeYouNextMission,
    [MISC_TEXT_OPERATION_COMPLETE] = sMiscText_Spanish_OperationComplete,
    [MISC_TEXT_ERASE_DATA_LINE_1] = sMiscText_Spanish_EraseDataLine1,
    [MISC_TEXT_ERASE_DATA_LINE_2] = sMiscText_Spanish_EraseDataLine2,
    [MISC_TEXT_ERASE_DATA_CONFIRM_LINE_1] = sMiscText_Spanish_EraseDataConfirmLine1,
    [MISC_TEXT_ERASE_DATA_CONFIRM_LINE_2] = sMiscText_Spanish_EraseDataConfirmLine2,
    [MISC_TEXT_CONTINUE_START_OVER] = sMiscText_Spanish_ContinueStartOver,
};

const u16* sArray_79ec60[2] = {
    (const u16*)0x8742f66,
    (const u16*)0x8742f7a
};

const u16** sFileSelectTextPointers[LANGUAGE_COUNT] = {
    sFileSelectTextJapanesePointers,
    sFileSelectTextJapanesePointers,
    sFileSelectTextEnglishPointers,
    sFileSelectTextGermanPointers,
    sFileSelectTextFrenchPointers,
    sFileSelectTextItalianPointers,
    sFileSelectTextSpanishPointers
};

/**
 * @brief 9e598 | 1b8 | Main file select screen handler
 */
u32 FileSelectHandler(void)
{
    u32 exitCode;

    exitCode = 0;

    switch (gSubGameMode1)
    {
        case 0:
            FileSelectInit();

            if (!gSaveFilesInfo[0].corruptionFlag &&
                !gSaveFilesInfo[1].corruptionFlag &&
                !gSaveFilesInfo[2].corruptionFlag)
            {
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_SAMUS_HEAD, 15, gMostRecentSaveFile * 16 + 49, 0);
                WRITE_16(REG_BG1HOFS, 2);
                gSubGameMode1 = 1;
            }
            else
            {
                WRITE_16(REG_BG1HOFS, -48);
                WRITE_16(REG_BG1VOFS, 48);
                gSubGameMode1 = 5;
            }
            break;

        case 1:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FileSelectDrawText(1);
            }
            else if (FILE_SELECT_DATA.timer == 2 * DELTA_TIME)
            {
                FileSelectDrawFileInfo(0);
            }
            else if (FILE_SELECT_DATA.timer == 3 * DELTA_TIME)
            {
                FileSelectDrawFileInfo(1);
            }
            else if (FILE_SELECT_DATA.timer == 4 * DELTA_TIME)
            {
                FileSelectDrawFileInfo(2);
                FILE_SELECT_DATA.timer = 0;
                gWrittenToBldy = 14;
                gSubGameMode1 = 2;
            }
            break;

        case 2:
            FileSelectDrawAllOam();

            if (gWrittenToBldy != 0)
                gWrittenToBldy--;
            else
                gSubGameMode1++;
            break;

        case 3:
            FILE_SELECT_DATA.inputExitCode = FileSelectInput();
            if (FILE_SELECT_DATA.inputExitCode != 0)
            {
                gSubGameMode1++;
                FadeMusic(20);
            }
            break;

        case 4:
            if (gWrittenToBldy < BLDY_MAX_VALUE)
            {
                gWrittenToBldy++;
            }
            else
            {
                exitCode = FILE_SELECT_DATA.inputExitCode;
                gSubGameMode1 = 0;
            }
            break;

        case 5:
            if (FileSelectProcessCorruptedFile())
            {
                WRITE_16(REG_BG1HOFS, 2);
                WRITE_16(REG_BG1VOFS, -6);
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_SAMUS_HEAD, 15, gMostRecentSaveFile * 16 + 49, 0);
                gSubGameMode1 = 3;
            }
            break;
    }

    return exitCode;
}

/**
 * @brief 9e750 | 290 | Setup for the file select screen
 */
void FileSelectInit(void)
{
    u32 i;

    WRITE_16(REG_IME, FALSE);
    WRITE_16(REG_DISPSTAT, READ_16(REG_DISPSTAT) & ~DSTAT_IF_HBLANK);
    WRITE_16(REG_IE, READ_16(REG_IE) & ~IF_HBLANK);
    WRITE_16(REG_IME, TRUE);

    CallbackSetVBlank(FileSelectInitVBlank);

    WRITE_16(REG_DISPCNT, 0);

    WRITE_16(REG_BLDCNT, BLDCNT_SCREEN_FIRST_TARGET | BLDCNT_BRIGHTNESS_DECREASE_EFFECT);
    gWrittenToBldy = BLDY_MAX_VALUE;
    WRITE_16(REG_BLDY, BLDY_MAX_VALUE);

    ClearGfxRam();
    gNextOamSlot = 0;
    ResetFreeOam();

    DMA3_FILL_32(0, &gNonGameplayRam, sizeof(gNonGameplayRam));

    WRITE_16(REG_BG3CNT, 0);
    WRITE_16(REG_BG2CNT, 0);
    WRITE_16(REG_BG1CNT, 0);
    WRITE_16(REG_BG0CNT, 0);

    WRITE_16(REG_BG0HOFS, 0);
    WRITE_16(REG_BG0VOFS, 0);
    WRITE_16(REG_BG1HOFS, 0);
    WRITE_16(REG_BG1VOFS, -6);
    WRITE_16(REG_BG2HOFS, 0);
    WRITE_16(REG_BG2VOFS, 0);
    WRITE_16(REG_BG3HOFS, 0);
    WRITE_16(REG_BG3VOFS, 0);

    LZ77UncompVram(sFileSelectBgGfx, VRAM_BASE);
    LZ77UncompVram(sFileSelectBgTilemap, VRAM_BASE + 0xF800);

    DMA3_COPY_32(sFileSelectBgPal, PALRAM_BASE, PAL_SIZE / sizeof(u32));

    LZ77UncompVram(sFileSelectFileOverlayTextTilemap, VRAM_BASE + 0xE000);
    LZ77UncompVram(sFileSelectFileActionPanelTextTilemap, EWRAM_BASE);

    DMA3_COPY_32(EWRAM_BASE, VRAM_BASE + 0xE800, 0x800 / sizeof(u32));

    LZ77UncompVram(sFileSelectSecondaryPanelTextTilemap, VRAM_BASE + 0xF000);

    DMA3_COPY_32(sFileSelectTextPal, PALRAM_BASE, PAL_ROW_SIZE / sizeof(u32));
    DMA3_COPY_32(sFileSelectPal_73dac4, PALRAM_BASE, 8 / sizeof(u32));
    DMA3_COPY_32(&sFileSelectPal_73dac4[4], PALRAM_BASE + 0x1C, 4 / sizeof(u32));

    SET_BACKDROP_COLOR(COLOR_BLACK);

    for (i = 0; i < 256; i += 2)
    {
        // This creates a copy of a part of the file action panel text tilemap, specifically the
        // "COPY DATA" and "ERASE DATA" lines with the palette set to 1.
        *((u16*)(EWRAM_BASE + 0x800 + i)) = (0xFFF & *((u16*)(EWRAM_BASE + 0x340 + i))) | 0x1000;
    }

    LZ77UncompVram(sFileSelectObjGfx, VRAM_OBJ);

    DMA3_COPY_32(sFileSelectObjPal, PALRAM_OBJ, PAL_SIZE / sizeof(u32));

    FILE_SELECT_DATA.textId = FST_MENU_OPTIONS;
    FILE_SELECT_DATA.pText = sFileSelectTextPointers[gLanguage][FILE_SELECT_DATA.textId];

    Sram_WriteFileInfo();

    FILE_SELECT_DATA.helmetPosition = gMostRecentSaveFile;

    FileSelectSetupOam(FILE_SELECT_OAM_TYPE_AUDIO_SELECT, 102, 116, 1);
    FileSelectSetupOam(FILE_SELECT_OAM_TYPE_AUDIO_LOGOS, 142, 116, 1);
    FileSelectSetupOam(FILE_SELECT_OAM_TYPE_FILE_OVERLAY, 132, 48, 1);

    FileSelectDrawAllOam();

    WRITE_16(REG_BG3CNT, CREATE_BGCNT(0, 31, BGCNT_LOW_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG2CNT, CREATE_BGCNT(2, 28, BGCNT_LOW_MID_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG1CNT, CREATE_BGCNT(2, 29, BGCNT_HIGH_MID_PRIORITY, BGCNT_SIZE_256x256));
    WRITE_16(REG_BG0CNT, CREATE_BGCNT(2, 30, BGCNT_HIGH_PRIORITY, BGCNT_SIZE_256x256));

    WRITE_16(REG_DISPCNT, DCNT_BG2 | DCNT_BG3 | DCNT_OBJ);

    CallbackSetVBlank(FileSelectVBlank);
}

/**
 * @brief 9e9e0 | c4 | VBlank for the file select screen
 */
void FileSelectVBlank(void)
{
    DMA3_COPY_32(gOamData, OAM_BASE, OAM_SIZE / sizeof(u32));

    WRITE_16(REG_BLDY, gWrittenToBldy);

    switch (FILE_SELECT_DATA.dispcntAction)
    {
        case FILE_SELECT_DISPCNT_ACTION_NONE:
            break;

        case FILE_SELECT_DISPCNT_ACTION_ENABLE_BG0:
            WRITE_16(REG_DISPCNT, READ_16(REG_DISPCNT) | DCNT_BG0);
            FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_NONE;
            break;

        case FILE_SELECT_DISPCNT_ACTION_ENABLE_BG1:
            WRITE_16(REG_DISPCNT, READ_16(REG_DISPCNT) | DCNT_BG1);
            FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_NONE;
            break;

        case FILE_SELECT_DISPCNT_ACTION_DISABLE_BG0:
            WRITE_16(REG_DISPCNT, READ_16(REG_DISPCNT) & ~DCNT_BG0);
            FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_NONE;
            break;

        case FILE_SELECT_DISPCNT_ACTION_DISABLE_BG1:
            WRITE_16(REG_DISPCNT, READ_16(REG_DISPCNT) & ~DCNT_BG1);
            FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_NONE;
            break;

        case FILE_SELECT_DISPCNT_ACTION_DISABLE_BG0_BG1:
            WRITE_16(REG_DISPCNT, READ_16(REG_DISPCNT) & ~(DCNT_BG0 | DCNT_BG1));
            FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_NONE;
            break;

        default:
            FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_NONE;
            break;
    }
}

/**
 * @brief 9eaa4 | c | VBlank for the file select screen setup
 */
void FileSelectInitVBlank(void)
{
    UpdateAudio();
}

/**
 * @brief 9eab0 | a68 | Handles the input on the file select screen
 */
u32 FileSelectInput(void)
{
    u32 exitCode;

    exitCode = 0;

    FileSelectProcessOam();

    switch (FILE_SELECT_DATA.inputStage)
    {
        case 0:
            if (gChangedInput & (KEY_A | KEY_START))
            {
                if (FILE_SELECT_DATA.helmetPosition != FILE_SELECT_HELMET_POSITION_SOUND)
                {
                    if (FILE_SELECT_DATA.helmetPosition == FILE_SELECT_HELMET_POSITION_EXIT)
                        FILE_SELECT_DATA.inputStage = 34;
                    else
                        FILE_SELECT_DATA.inputStage = 1;
                }
            }
            else if (gChangedInput & KEY_B)
            {
                FILE_SELECT_DATA.inputStage = 34;
            }
            break;

        case 1:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FILE_SELECT_DATA.textId = FST_FILE_OPTIONS;
                FILE_SELECT_DATA.pText = sFileSelectTextPointers[gLanguage][FILE_SELECT_DATA.textId];
                FileSelectDrawText(2);
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_FILE_ACTION_PANEL, 82, 118, 1);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                if (gSaveFilesInfo[FILE_SELECT_DATA.helmetPosition].completedGame == TRUE ||
                    gSaveFilesInfo[FILE_SELECT_DATA.helmetPosition].introPlayed == TRUE ||
                    gSaveFilesInfo[FILE_SELECT_DATA.helmetPosition].exists == TRUE)
                {
                    DMA3_COPY_32(EWRAM_BASE + 0x340, VRAM_BASE + 0xEB40, 0x100 / sizeof(u32));
                    FILE_SELECT_DATA.inputStage = 3;
                }
                else
                {
                    DMA3_COPY_32(EWRAM_BASE + 0x800, VRAM_BASE + 0xEB40, 0x100 / sizeof(u32));
                    FILE_SELECT_DATA.inputStage = 2;
                }

                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.cursorPosition = 0;
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_CURSOR_1, 22, 103, 1);
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_ENABLE_BG1;
            }
            break;

        case 2:
            if (!(gChangedInput & KEY_B))
            {
                if (gChangedInput & (KEY_A | KEY_START))
                {
                    if (gSaveFilesInfo[FILE_SELECT_DATA.helmetPosition].completedGame == TRUE)
                        FILE_SELECT_DATA.inputStage = 9;
                    else
                        FILE_SELECT_DATA.inputStage = 5;
                }
            }
            else
            {
                FILE_SELECT_DATA.inputStage = 4;
            }
            break;

        case 4:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_CURSOR_1);
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_DISABLE_BG1;
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.inputStage = 0;
            }
            break;

        case 3:
            if (gChangedInput & KEY_B)
            {
                FILE_SELECT_DATA.inputStage = 4;
            }
            else if (gChangedInput & (KEY_A | KEY_START))
            {
                if (FILE_SELECT_DATA.cursorPosition == 0)
                {
                    if (!gSaveFilesInfo[FILE_SELECT_DATA.helmetPosition].exists)
                    {
                        if (gSaveFilesInfo[FILE_SELECT_DATA.helmetPosition].completedGame == TRUE)
                            FILE_SELECT_DATA.inputStage = 9;
                        else if (gSaveFilesInfo[FILE_SELECT_DATA.helmetPosition].introPlayed == TRUE)
                            FILE_SELECT_DATA.inputStage = 5;
                    }
                    else if (gSaveFilesInfo[FILE_SELECT_DATA.helmetPosition].exists == TRUE)
                    {
                        if (gSaveFilesInfo[FILE_SELECT_DATA.helmetPosition].completedGame == TRUE)
                            FILE_SELECT_DATA.inputStage = 9;
                        else
                            FILE_SELECT_DATA.inputStage = 7;
                    }
                }
                else if (FILE_SELECT_DATA.cursorPosition == 1)
                {
                    FILE_SELECT_DATA.inputStage = 16;
                    FILE_SELECT_DATA.timer = 0;
                }
                else if (FILE_SELECT_DATA.cursorPosition == 2)
                {
                    FILE_SELECT_DATA.inputStage = 27;
                }
            }
            break;

        case 5:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.7f))
            {
                FILE_SELECT_DATA.inputStage = 6;
                FILE_SELECT_DATA.timer = 0;
            }
            break;

        case 7:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.7f))
            {
                FILE_SELECT_DATA.inputStage = 8;
                FILE_SELECT_DATA.timer = 0;
            }
            break;

        case 9:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_PANEL, 156, 120, 1);
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_DISABLE_BG0;
            }
            else if (FILE_SELECT_DATA.timer == 2 * DELTA_TIME)
            {
                DMA3_FILL_32(0, VRAM_BASE + 0xC800, 0x1800);
            }
            else if (FILE_SELECT_DATA.timer == 3 * DELTA_TIME)
            {
                FILE_SELECT_DATA.textId = FST_COUNT + MISC_TEXT_CONTINUE_START_OVER;
                FILE_SELECT_DATA.pText = sFileSelectTextPointers[gLanguage][FILE_SELECT_DATA.textId];
                FileSelectDrawText(3);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.inputStage = 10;
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_CURSOR_4, 102, 105, 1);
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_ENABLE_BG0;
            }
            break;

        case 10:
            if (gChangedInput & KEY_B)
            {
                FILE_SELECT_DATA.inputStage = 11;
            }
            else if (gChangedInput & (KEY_A | KEY_START))
            {
                if (FILE_SELECT_DATA.secondaryCursorPosition == 0)
                    FILE_SELECT_DATA.inputStage = 12;
                else
                    FILE_SELECT_DATA.inputStage = 13;
            }
            break;

        case 11:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_CURSOR_4);
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_DISABLE_BG0;
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.secondaryCursorPosition = 0;
                FILE_SELECT_DATA.inputStage = 3;
            }
            break;

        case 12:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.7f))
            {
                FILE_SELECT_DATA.timer = 0;

                if (gSaveFilesInfo[FILE_SELECT_DATA.helmetPosition].exists == TRUE)
                    FILE_SELECT_DATA.inputStage = 14;
                else
                    FILE_SELECT_DATA.inputStage = 15;
            }
            break;

        case 13:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                gSaveFilesInfo[FILE_SELECT_DATA.helmetPosition].exists = FALSE;
                gSaveFilesInfo[FILE_SELECT_DATA.helmetPosition].introPlayed = FALSE;
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.7f))
            {
                FILE_SELECT_DATA.inputStage = 15;
                FILE_SELECT_DATA.timer = 0;
            }
            break;

        case 8:
        case 14:
            gMostRecentSaveFile = FILE_SELECT_DATA.helmetPosition;
            Sram_CheckLoadSaveFile();
            exitCode = 2;
            break;

        case 6:
        case 15:
            gMostRecentSaveFile = FILE_SELECT_DATA.helmetPosition;
            Sram_CheckLoadSaveFile();
            exitCode = 1;
            break;

        case 16:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_DISABLE_BG0;
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_COPY_FILE_PANEL, 156, 120, 1);
            }
            else if (FILE_SELECT_DATA.timer == 2 * DELTA_TIME)
            {
                DMA3_FILL_32(0, VRAM_BASE + 0xC800, 0x1800);
            }
            else if (FILE_SELECT_DATA.timer == 3 * DELTA_TIME)
            {
                FILE_SELECT_DATA.textId = FST_COPY_PROMPT;
                FILE_SELECT_DATA.pText = sFileSelectTextPointers[gLanguage][FILE_SELECT_DATA.textId];
                FileSelectDrawText(3);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.inputStage = 17;
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.fileCopyTargetSlot = 0;

                if (FILE_SELECT_DATA.helmetPosition == FILE_SELECT_HELMET_POSITION_FILE_A)
                {
                    FILE_SELECT_DATA.fileCopyTargetSlot = 1;
                    FileSelectSetupOam(FILE_SELECT_OAM_TYPE_DELETE_ARROW, 132, 48, 1);
                }
                else
                {
                    FileSelectSetupOam(FILE_SELECT_OAM_TYPE_DELETE_ARROW, 132, 48, 1);
                }

                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_ENABLE_BG0;
            }
            break;

        case 17:
            if (gChangedInput & KEY_B)
            {
                FILE_SELECT_DATA.inputStage = 18;
            }
            else if (gChangedInput & (KEY_A | KEY_START))
            {
                if (gSaveFilesInfo[FILE_SELECT_DATA.fileCopyTargetSlot].completedGame == TRUE ||
                    gSaveFilesInfo[FILE_SELECT_DATA.fileCopyTargetSlot].introPlayed == TRUE ||
                    gSaveFilesInfo[FILE_SELECT_DATA.fileCopyTargetSlot].exists == TRUE)
                    FILE_SELECT_DATA.inputStage = 19;
                else
                    FILE_SELECT_DATA.inputStage = 20;
            }
            break;

        case 18:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_DELETE_ARROW);
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_DISABLE_BG0;
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.inputStage = 3;
            }
            break;

        case 19:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_DISABLE_BG0;
                DMA3_FILL_32(0, VRAM_BASE + 0xC800, 0x1800);
            }
            else if (FILE_SELECT_DATA.timer == 2 * DELTA_TIME)
            {
                FILE_SELECT_DATA.textId = FST_COPY_WARNING;
                FILE_SELECT_DATA.pText = sFileSelectTextPointers[gLanguage][FILE_SELECT_DATA.textId];
                FileSelectDrawText(3);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(1.f / 15))
            {
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_ENABLE_BG0;
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.inputStage = 22;
                FILE_SELECT_DATA.secondaryCursorPosition = 1;
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_CURSOR_2, sArray_73dbb0[gLanguage][1], 145, 1);
            }
            break;

        case 20:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                gMostRecentSaveFile = FILE_SELECT_DATA.helmetPosition;
                Sram_CopyFile(FILE_SELECT_DATA.fileCopyTargetSlot, 0);
            }
            else if (FILE_SELECT_DATA.timer == 2 * DELTA_TIME)
            {
                Sram_CopyFile(FILE_SELECT_DATA.fileCopyTargetSlot, 1);
            }
            else if (FILE_SELECT_DATA.timer == 3 * DELTA_TIME)
            {
                Sram_CopyFile(FILE_SELECT_DATA.fileCopyTargetSlot, 2);
            }
            else if (FILE_SELECT_DATA.timer == 4 * DELTA_TIME)
            {
                Sram_CopyFile(FILE_SELECT_DATA.fileCopyTargetSlot, 3);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.1f))
            {
                FileSelectDrawFileInfo(FILE_SELECT_DATA.fileCopyTargetSlot);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.inputStage = 21;
            }
            break;

        case 21:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_DISABLE_BG0_BG1;
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_CURSOR_1);
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_DELETE_ARROW);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(1.f / 15))
            {
                break;
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.fileCopyTargetSlot = 0;
                FILE_SELECT_DATA.cursorPosition = 0;
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.inputStage = 0;
            }
            break;

        case 22:
            if (gChangedInput & KEY_B)
            {
                FILE_SELECT_DATA.inputStage = 23;
            }
            else if (gChangedInput & (KEY_A | KEY_START))
            {
                if (FILE_SELECT_DATA.secondaryCursorPosition == 0)
                    FILE_SELECT_DATA.inputStage = 25;
                else
                    FILE_SELECT_DATA.inputStage = 24;
            }
            break;

        case 23:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_CURSOR_2);
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_DISABLE_BG0;
            }
            else if (FILE_SELECT_DATA.timer == 2 * DELTA_TIME)
            {
                DMA3_FILL_32(0, VRAM_BASE + 0xC800, 0x1800);
            }
            else if (FILE_SELECT_DATA.timer == 3 *DELTA_TIME)
            {
                FILE_SELECT_DATA.textId = FST_COPY_PROMPT;
                FILE_SELECT_DATA.pText = sFileSelectTextPointers[gLanguage][FILE_SELECT_DATA.textId];
                FileSelectDrawText(3);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_ENABLE_BG0;
                FILE_SELECT_DATA.inputStage = 17;
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.secondaryCursorPosition = 0;
            }
            break;

        case 24:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.15f))
            {
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_CURSOR_2);
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_DISABLE_BG0;
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(1.f / 6))
            {
                DMA3_FILL_32(0, VRAM_BASE + 0xC800, 0x1800);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(1.f / 6) + DELTA_TIME)
            {
                FILE_SELECT_DATA.textId = FST_COPY_PROMPT;
                FILE_SELECT_DATA.pText = sFileSelectTextPointers[gLanguage][FILE_SELECT_DATA.textId];
                FileSelectDrawText(3);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_ENABLE_BG0;
                FILE_SELECT_DATA.inputStage = 17;
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.secondaryCursorPosition = 0;
            }
            break;

        case 25:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                gMostRecentSaveFile = FILE_SELECT_DATA.helmetPosition;
                Sram_CopyFile(FILE_SELECT_DATA.fileCopyTargetSlot, 0);
            }
            else if (FILE_SELECT_DATA.timer == 2 * DELTA_TIME)
            {
                Sram_CopyFile(FILE_SELECT_DATA.fileCopyTargetSlot, 1);
            }
            else if (FILE_SELECT_DATA.timer == 3 * DELTA_TIME)
            {
                Sram_CopyFile(FILE_SELECT_DATA.fileCopyTargetSlot, 2);
            }
            else if (FILE_SELECT_DATA.timer == 4 * DELTA_TIME)
            {
                Sram_CopyFile(FILE_SELECT_DATA.fileCopyTargetSlot, 3);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f) - DELTA_TIME)
            {
                FileSelectDrawFileInfo(FILE_SELECT_DATA.fileCopyTargetSlot);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.inputStage = 26;
                FILE_SELECT_DATA.timer = 0;
            }
            break;

        case 26:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_CURSOR_1);
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_DELETE_ARROW);
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_CURSOR_2);
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_DISABLE_BG0_BG1;
            }
            else if (FILE_SELECT_DATA.timer == 2 * DELTA_TIME)
            {
                DMA3_FILL_32(0, VRAM_BASE + 0xC800, 0x1800);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.secondaryCursorPosition = 0;
                FILE_SELECT_DATA.fileCopyTargetSlot = 0;
                FILE_SELECT_DATA.cursorPosition = 0;
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.inputStage = 0;
            }
            break;

        case 27:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_ERASE_FILE_PANEL, 156, 120, 1);
            }
            else if (FILE_SELECT_DATA.timer == 2 * DELTA_TIME)
            {
                DMA3_FILL_32(0, VRAM_BASE + 0xC800, 0x1800);
            }
            else if (FILE_SELECT_DATA.timer == 3 * DELTA_TIME)
            {
                FILE_SELECT_DATA.textId = FST_ERASE_WARNING;
                FILE_SELECT_DATA.pText = sFileSelectTextPointers[gLanguage][FILE_SELECT_DATA.textId];
                FileSelectDrawText(3);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.secondaryCursorPosition = 1;
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_CURSOR_3, sArray_73dbbe[gLanguage][1], 145, 1);
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_ENABLE_BG0;
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.inputStage = 28;
            }
            break;

        case 28:
            if (gChangedInput & KEY_B)
            {
                FILE_SELECT_DATA.inputStage = 29;
            }
            else if (gChangedInput & (KEY_A | KEY_START))
            {
                if (FILE_SELECT_DATA.secondaryCursorPosition == 0)
                    FILE_SELECT_DATA.inputStage = 32;
                else
                    FILE_SELECT_DATA.inputStage = 30;
            }
            break;

        case 29:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_CURSOR_3);
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_DISABLE_BG0;
            }
            else if (FILE_SELECT_DATA.timer == 2 * DELTA_TIME)
            {
                DMA3_FILL_32(0, VRAM_BASE + 0xC800, 0x1800);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.secondaryCursorPosition = 0;
                FILE_SELECT_DATA.inputStage = 3;
            }
            break;

        case 30:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(2.f / 15))
            {
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_CURSOR_3);
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_DISABLE_BG0;
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.secondaryCursorPosition = 0;
                FILE_SELECT_DATA.inputStage = 31;
            }
            break;

        case 31:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.1f))
            {
                break;
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f) - DELTA_TIME)
            {
                DMA3_FILL_32(0, VRAM_BASE + 0xC800, 0x1800);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.secondaryCursorPosition = 0;
                FILE_SELECT_DATA.inputStage = 3;
            }
            break;

        case 32:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                gMostRecentSaveFile = FILE_SELECT_DATA.helmetPosition;
                Sram_EraseFile(0);
            }
            else if (FILE_SELECT_DATA.timer == 2 * DELTA_TIME)
            {
                Sram_EraseFile(1);
            }
            else if (FILE_SELECT_DATA.timer == 3 * DELTA_TIME)
            {
                Sram_EraseFile(2);
            }
            else if (FILE_SELECT_DATA.timer == 4 * DELTA_TIME)
            {
                Sram_EraseFile(3);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f) - DELTA_TIME)
            {
                FileSelectDrawFileInfo(FILE_SELECT_DATA.helmetPosition);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.inputStage = 33;
                FILE_SELECT_DATA.timer = 0;
            }
            break;

        case 33:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_CURSOR_1);
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_CURSOR_3);
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_DISABLE_BG0_BG1;
            }
            else if (FILE_SELECT_DATA.timer == 2 * DELTA_TIME)
            {
                DMA3_FILL_32(0, VRAM_BASE + 0xC800, 0x1800);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.secondaryCursorPosition = 0;
                FILE_SELECT_DATA.fileCopyTargetSlot = 0;
                FILE_SELECT_DATA.cursorPosition = 0;
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.inputStage = 0;
            }
            break;

        case 34:
            exitCode = 3;
            break;
    }

    FileSelectDrawAllOam();

    return exitCode;
}

/**
 * @brief 9f518 | 418 | Spawns an OAM for the file select screen
 */
u8 FileSelectSetupOam(FileSelectOamType type, s16 xPosition, s16 yPosition, u32 unused)
{
    s8 slot;

    for (slot = ARRAY_SIZE(FILE_SELECT_DATA.oam) - 1; slot >= 0; slot--)
    {
        if (FILE_SELECT_DATA.oam[slot].type == FILE_SELECT_OAM_TYPE_NONE)
            break;
    }

    if (slot < 0)
        return ARRAY_SIZE(FILE_SELECT_DATA.oam);

    DMA3_FILL_32(0, &FILE_SELECT_DATA.oam[slot], sizeof(struct FileSelectOam));

    FILE_SELECT_DATA.oam[slot].xPosition = xPosition;
    FILE_SELECT_DATA.oam[slot].yPosition = yPosition;
    FILE_SELECT_DATA.oam[slot].type = type;
    FILE_SELECT_DATA.oam[slot].isDrawn = TRUE;

    if (type == FILE_SELECT_OAM_TYPE_SAMUS_HEAD)
    {
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectSamusHeadOam_Idle;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessSamusHead;
    }
    else if (type == FILE_SELECT_OAM_TYPE_CURSOR_1)
    {
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectCursorOam;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessCursor;
    }
    else if (type == FILE_SELECT_OAM_TYPE_DELETE_ARROW)
    {
        FILE_SELECT_DATA.oam[slot].priority = 1;
        FILE_SELECT_DATA.oam[slot].isDrawn = FALSE;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectFileOverlayOam_A;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessDeleteArrow;
    }
    else if (type == FILE_SELECT_OAM_TYPE_CURSOR_2)
    {
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectCursorOam;
        FILE_SELECT_DATA.oam[slot].pFunction = unk_9fddc;
    }
    else if (type == FILE_SELECT_OAM_TYPE_CURSOR_3)
    {
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectCursorOam;
        FILE_SELECT_DATA.oam[slot].pFunction = unk_9ff00;
    }
    else if (type == FILE_SELECT_OAM_TYPE_AUDIO_LOGOS)
    {
        FILE_SELECT_DATA.oam[slot].priority = 3;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectAudioLogosOam_MonoActive;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessAudioLogos;
    }
    else if (type == FILE_SELECT_OAM_TYPE_FILE_OVERLAY)
    {
        FILE_SELECT_DATA.oam[slot].priority = 2;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectFileOverlayOamPointers[gMostRecentSaveFile];
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessFileOverlay;
    }
    else if (type == FILE_SELECT_OAM_TYPE_FILE_OVERLAY_PART)
    {
        FILE_SELECT_DATA.oam[slot].priority = 2;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectFileOverlayUnderlineOam_2;
        FILE_SELECT_DATA.oam[slot].pFunction = unk_a016c;
    }
    else if (type == FILE_SELECT_OAM_TYPE_AUDIO_SELECT)
    {
        FILE_SELECT_DATA.oam[slot].isDrawn = FALSE;
        FILE_SELECT_DATA.oam[slot].priority = 3;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectAudioSelectorOam;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessAudioSelect;
    }
    else if (type == FILE_SELECT_OAM_TYPE_DOWNWARD_ARROW)
    {
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectDownwardArrowOam;
        FILE_SELECT_DATA.oam[slot].pFunction = unk_a01cc;
    }
    else if (type == FILE_SELECT_OAM_TYPE_FILE_ACTION_PANEL)
    {
        SoundPlay(SOUND_1FC);
        FILE_SELECT_DATA.oam[slot].priority = 2;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectFileActionPanelOam_Opening;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessFileActionPanel;
    }
    else if (type == FILE_SELECT_OAM_TYPE_COPY_FILE_PANEL)
    {
        SoundPlay(SOUND_1FC);
        FILE_SELECT_DATA.oam[slot].priority = 1;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectCopyFilePanelOam_Opening;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessCopyFilePanel;
    }
    else if (type == FILE_SELECT_OAM_TYPE_ERASE_FILE_PANEL)
    {
        SoundPlay(SOUND_1FC);
        FILE_SELECT_DATA.oam[slot].priority = 1;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectCopyFilePanelOam_Opening;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessEraseFilePanel;
    }
    else if (type == FILE_SELECT_OAM_TYPE_EMPTY_1)
    {
        FILE_SELECT_DATA.oam[slot].priority = 3;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessOam_Empty;
    }
    else if (type == FILE_SELECT_OAM_TYPE_EMPTY_2)
    {
        FILE_SELECT_DATA.oam[slot].priority = 3;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessOam_Empty;
    }
    else if (type == FILE_SELECT_OAM_TYPE_EMPTY_3)
    {
        FILE_SELECT_DATA.oam[slot].priority = 3;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessOam_Empty;
    }
    else if (type == FILE_SELECT_OAM_TYPE_PANEL_UNUSED)
    {
        FILE_SELECT_DATA.oam[slot].priority = 2;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectCopyFilePanelOam_Idle;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessOam_Empty;
    }
    else if (type == FILE_SELECT_OAM_TYPE_METROID_ICON_1)
    {
        FILE_SELECT_DATA.oam[slot].priority = 3;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectMetroidIconOam;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessOam_Empty;
    }
    else if (type == FILE_SELECT_OAM_TYPE_METROID_ICON_2)
    {
        FILE_SELECT_DATA.oam[slot].priority = 3;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectMetroidIconOam;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessOam_Empty;
    }
    else if (type == FILE_SELECT_OAM_TYPE_METROID_ICON_3)
    {
        FILE_SELECT_DATA.oam[slot].priority = 3;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectMetroidIconOam;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessOam_Empty;
    }
    else if (type == FILE_SELECT_OAM_TYPE_PANEL)
    {
        SoundPlay(SOUND_1FC);
        FILE_SELECT_DATA.oam[slot].priority = 1;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectCopyFilePanelOam_Opening;
        FILE_SELECT_DATA.oam[slot].pFunction = unk_a039c;
    }
    else if (type == FILE_SELECT_OAM_TYPE_CURSOR_4)
    {
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectCursorOam;
        FILE_SELECT_DATA.oam[slot].pFunction = unk_a0424;
    }

    return slot;
}

/**
 * @brief 9f930 | 1a4 | Processes the Samus helmet icon/cursor on the file select menu
 */
void FileSelectProcessSamusHead(struct FileSelectOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        if (gChangedInput & KEY_UP)
        {
            switch (FILE_SELECT_DATA.helmetPosition)
            {
                case FILE_SELECT_HELMET_POSITION_FILE_B:
                case FILE_SELECT_HELMET_POSITION_FILE_C:
                    pOam->xPosition = 15;
                    pOam->yPosition -= 16;
                    FILE_SELECT_DATA.helmetPosition--;
                    SoundPlay(SOUND_1F9);
                    break;

                case FILE_SELECT_HELMET_POSITION_SOUND:
                    pOam->xPosition = 15;
                    pOam->yPosition -= 37;
                    FILE_SELECT_DATA.helmetPosition--;
                    SoundPlay(SOUND_1F9);
                    break;

                case FILE_SELECT_HELMET_POSITION_EXIT:
                    pOam->xPosition = 15;
                    pOam->yPosition -= 40;
                    FILE_SELECT_DATA.helmetPosition--;
                    SoundPlay(SOUND_1F9);
                    break;
            }
        }
        else if (gChangedInput & KEY_DOWN)
        {
            switch (FILE_SELECT_DATA.helmetPosition)
            {
                case FILE_SELECT_HELMET_POSITION_FILE_A:
                case FILE_SELECT_HELMET_POSITION_FILE_B:
                    pOam->xPosition = 15;
                    pOam->yPosition += 16;
                    FILE_SELECT_DATA.helmetPosition++;
                    SoundPlay(SOUND_1F9);
                    break;

                case FILE_SELECT_HELMET_POSITION_FILE_C:
                    pOam->xPosition = 15;
                    pOam->yPosition += 37;
                    FILE_SELECT_DATA.helmetPosition++;
                    SoundPlay(SOUND_1F9);
                    break;

                case FILE_SELECT_HELMET_POSITION_SOUND:
                    pOam->xPosition = 15;
                    pOam->yPosition += 40;
                    FILE_SELECT_DATA.helmetPosition++;
                    SoundPlay(SOUND_1F9);
                    break;
            }
        }

        if (FILE_SELECT_DATA.helmetPosition != FILE_SELECT_HELMET_POSITION_SOUND && gChangedInput & (KEY_A | KEY_START))
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->stage = 100;
            SoundPlay(SOUND_1FB);
        }
    }
    else if (pOam->stage == 1)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
        {
            pOam->animationDurationCounter = 0;
            pOam->stage = 100;
        }

        if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(11.f / 60))
            pOam->stage = 100;
    }
    else if (pOam->stage == 100)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter)
        {
            // No idea what this is supposed to be, but it's needed for matching asm.
            frame++;
        }

        if (FILE_SELECT_DATA.inputStage == 0)
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->pOam = sFileSelectSamusHeadOam_Idle;
            pOam->stage = 0;
        }
        else if (FILE_SELECT_DATA.inputStage == 5)
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->pOam = sFileSelectSamusHeadOam_Turning;
            pOam->stage = 200;
        }
        else if (FILE_SELECT_DATA.inputStage == 7)
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->pOam = sFileSelectSamusHeadOam_Turning;
            pOam->stage = 200;
        }
        else if (FILE_SELECT_DATA.inputStage == 12)
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->pOam = sFileSelectSamusHeadOam_Turning;
            pOam->stage = 200;
        }
        else if (FILE_SELECT_DATA.inputStage == 13)
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->pOam = sFileSelectSamusHeadOam_Turning;
            pOam->stage = 200;
        }
    }
    else
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
            pOam->animationDurationCounter = 0;
    }
}

/**
 * @brief 9fad4 | 1bc | To document
 */
void FileSelectProcessCursor(struct FileSelectOam *pOam)
{
    const struct FrameData *frame;

    if (pOam->stage == 0)
    {
        if (FILE_SELECT_DATA.inputStage == 2)
        {
            if (gChangedInput & KEY_B)
            {
                pOam->stage = 100;
            }
            else if (gChangedInput & (KEY_A | KEY_START))
            {
                if (gSaveFilesInfo[FILE_SELECT_DATA.helmetPosition].completedGame == TRUE)
                    SoundPlay(SOUND_1FB);
                else
                    SoundPlay(SOUND_1FE);

                FILE_SELECT_DATA.cursorPosition = 0;
                pOam->animationDurationCounter = 0;
                pOam->currentAnimationFrame = 0;
                pOam->pOam = sFileSelectCursorOam_Confirmed;
                pOam->stage = 100;
            }
        }
        else if (FILE_SELECT_DATA.inputStage == 3)
        {
            if (gChangedInput & KEY_UP)
            {
                if (FILE_SELECT_DATA.cursorPosition != 0)
                {
                    FILE_SELECT_DATA.cursorPosition--;
                    pOam->yPosition -= 16;
                    SoundPlay(SOUND_1F9);
                }
            }
            else if (gChangedInput & KEY_DOWN)
            {
                if (FILE_SELECT_DATA.cursorPosition < 2)
                {
                    FILE_SELECT_DATA.cursorPosition++;
                    pOam->yPosition += 16;
                    SoundPlay(SOUND_1F9);
                }
            }

            if (gChangedInput & KEY_B)
            {
                pOam->stage = 100;
            }
            else if (gChangedInput & (KEY_A | KEY_START))
            {
                pOam->animationDurationCounter = 0;
                pOam->currentAnimationFrame = 0;
                pOam->pOam = sFileSelectCursorOam_Confirmed;

                if (FILE_SELECT_DATA.cursorPosition == 0)
                {
                    pOam->stage = 100;

                    if (gSaveFilesInfo[FILE_SELECT_DATA.helmetPosition].completedGame == TRUE)
                        SoundPlay(SOUND_1FB);
                    else
                        SoundPlay(SOUND_1FE);
                }
                else
                {
                    SoundPlay(SOUND_1FB);
                    pOam->stage = 1;
                }
            }
        }
    }
    else if (pOam->stage == 1)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
        {
            pOam->animationDurationCounter = 0;
            pOam->stage = 100;
        }

        if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(11.f / 60))
            pOam->stage = 100;
    }
    else
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
            pOam->animationDurationCounter = 0;

        if (FILE_SELECT_DATA.inputStage == 3)
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->pOam = sFileSelectCursorOam;
            pOam->stage = 0;
        }
    }
}

/**
 * @brief 9fc90 | 14c | Misnamed maybe? Seems file copy related
 */
void FileSelectProcessDeleteArrow(struct FileSelectOam *pOam)
{
    u32 soundFlag1;
    u32 soundFlag2;

    soundFlag1 = soundFlag2 = 0;

    if (pOam->stage == 0)
    {
        pOam->isDrawn = TRUE;

        if (gChangedInput & KEY_UP)
        {
            if (FILE_SELECT_DATA.fileCopyTargetSlot != 0)
            {
                FILE_SELECT_DATA.fileCopyTargetSlot--;
                soundFlag1 = 1;
            }

            if (FILE_SELECT_DATA.helmetPosition == FILE_SELECT_DATA.fileCopyTargetSlot)
            {
                if (FILE_SELECT_DATA.helmetPosition == FILE_SELECT_HELMET_POSITION_FILE_A)
                {
                    FILE_SELECT_DATA.fileCopyTargetSlot++;
                    soundFlag1 = 0;
                }
                else
                {
                    FILE_SELECT_DATA.fileCopyTargetSlot--;
                    soundFlag1 = 1;
                }
            }
        }
        else if (gChangedInput & KEY_DOWN)
        {
            if (FILE_SELECT_DATA.fileCopyTargetSlot < 2)
            {
                FILE_SELECT_DATA.fileCopyTargetSlot++;
                soundFlag1 = 1;
            }

            if (FILE_SELECT_DATA.helmetPosition == FILE_SELECT_DATA.fileCopyTargetSlot)
            {
                if (FILE_SELECT_DATA.helmetPosition == FILE_SELECT_HELMET_POSITION_FILE_C)
                {
                    FILE_SELECT_DATA.fileCopyTargetSlot--;
                    soundFlag1 = 0;
                }
                else
                {
                    FILE_SELECT_DATA.fileCopyTargetSlot++;
                    soundFlag1 = 1;
                }
            }
        }

        pOam->pOam = sFileSelectFileCopyOverlayOamPointers[FILE_SELECT_DATA.helmetPosition][FILE_SELECT_DATA.fileCopyTargetSlot];

        if (gChangedInput & KEY_B)
        {
            pOam->stage = 100;
        }
        else if (gChangedInput & (KEY_A | KEY_START))
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->stage = 1;

            if (gSaveFilesInfo[FILE_SELECT_DATA.fileCopyTargetSlot].completedGame == TRUE ||
                gSaveFilesInfo[FILE_SELECT_DATA.fileCopyTargetSlot].introPlayed == TRUE ||
                gSaveFilesInfo[FILE_SELECT_DATA.fileCopyTargetSlot].exists == TRUE)
                soundFlag2 = 1;
            else
                soundFlag2 = 2;
        }
    }
    else if (pOam->stage == 1)
    {
        if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(11.f / 60))
        {
            pOam->stage = 100;
        }
    }
    else if (FILE_SELECT_DATA.inputStage == 17)
    {
        pOam->animationDurationCounter = 0;
        pOam->currentAnimationFrame = 0;
        pOam->stage = 0;
    }

    if (soundFlag1 != 0)
        SoundPlay(SOUND_1F9);

    if (soundFlag2 == 1)
        SoundPlay(SOUND_1FB);
    else if (soundFlag2 == 2)
        SoundPlay(SOUND_207);
}

/**
 * @brief 9fddc | 124 | To document
 */
void unk_9fddc(struct FileSelectOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        if (FILE_SELECT_DATA.secondaryCursorPosition == 0)
        {
            if (gChangedInput & KEY_RIGHT)
            {
                FILE_SELECT_DATA.secondaryCursorPosition = 1;
                pOam->xPosition = sArray_73dbb0[gLanguage][1];
                SoundPlay(SOUND_1FA);
            }
        }
        else if (FILE_SELECT_DATA.secondaryCursorPosition == 1)
        {
            if (gChangedInput & KEY_LEFT)
            {
                FILE_SELECT_DATA.secondaryCursorPosition = 0;
                pOam->xPosition = sArray_73dbb0[gLanguage][0];
                SoundPlay(SOUND_1FA);
            }
        }

        if (gChangedInput & KEY_B)
        {
            pOam->stage = 100;
        }
        else if (gChangedInput & (KEY_A | KEY_START))
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;

            if (FILE_SELECT_DATA.secondaryCursorPosition == 0)
            {
                SoundPlay(SOUND_207);
                pOam->pOam = sFileSelectCursorOam_Confirmed;
                pOam->stage = 1;
            }
            else
            {
                SoundPlay(SOUND_1FB);
                pOam->pOam = sFileSelectCursorOam_Confirmed;
                pOam->stage = 1;
            }
        }
    }
    else if (pOam->stage == 1)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
            pOam->animationDurationCounter = 0;

        if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(11.f / 60))
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->stage = 100;
        }
    }
    else
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
            pOam->animationDurationCounter = 0;
    }
}

/**
 * @brief 9ff00 | 124 | To document
 */
void unk_9ff00(struct FileSelectOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        if (FILE_SELECT_DATA.secondaryCursorPosition == 0)
        {
            if (gChangedInput & KEY_RIGHT)
            {
                FILE_SELECT_DATA.secondaryCursorPosition = 1;
                pOam->xPosition = sArray_73dbbe[gLanguage][1];
                SoundPlay(SOUND_1FA);
            }
        }
        else if (FILE_SELECT_DATA.secondaryCursorPosition == 1)
        {
            if (gChangedInput & KEY_LEFT)
            {
                FILE_SELECT_DATA.secondaryCursorPosition = 0;
                pOam->xPosition = sArray_73dbbe[gLanguage][0];
                SoundPlay(SOUND_1FA);
            }
        }

        if (gChangedInput & KEY_B)
        {
            pOam->stage = 100;
        }
        else if (gChangedInput & (KEY_A | KEY_START))
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;

            if (FILE_SELECT_DATA.secondaryCursorPosition == 0)
            {
                SoundPlay(SOUND_208);
                pOam->pOam = sFileSelectCursorOam_Confirmed;
                pOam->stage = 1;
            }
            else
            {
                SoundPlay(SOUND_1FB);
                pOam->pOam = sFileSelectCursorOam_Confirmed;
                pOam->stage = 1;
            }
        }
    }
    else if (pOam->stage == 1)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
            pOam->animationDurationCounter = 0;

        if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(11.f / 60))
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->stage = 100;
        }
    }
    else
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
            pOam->animationDurationCounter = 0;
    }
}

/**
 * @brief a0024 | c0 | Processes the audio logos on the file select menu
 */
void FileSelectProcessAudioLogos(struct FileSelectOam* pOam)
{
    if (FILE_SELECT_DATA.helmetPosition == FILE_SELECT_HELMET_POSITION_SOUND)
    {
        if (pOam->stage == 0)
        {
            pOam->pOam = sFileSelectAudioLogosOam_SelectingMono;

            if (gChangedInput & KEY_RIGHT)
            {
                pOam->stage = 1;
                pOam->pOam = sFileSelectAudioLogosOam_SelectingStereo;
                pOam->animationDurationCounter = 0;
                pOam->currentAnimationFrame = 0;
                DoSoundAction(0x02000000);
                SoundPlay(SOUND_206);
            }
        }
        else if (pOam->stage == 1)
        {
            pOam->pOam = sFileSelectAudioLogosOam_SelectingStereo;

            if (gChangedInput & KEY_LEFT)
            {
                pOam->stage = 0;
                pOam->pOam = sFileSelectAudioLogosOam_SelectingMono;
                pOam->animationDurationCounter = 0;
                pOam->currentAnimationFrame = 0;
                DoSoundAction(0x01000000);
                SoundPlay(SOUND_1FA);
            }
        }
    }
    else
    {
        if (pOam->stage == 0)
        {
            pOam->pOam = sFileSelectAudioLogosOam_MonoActive;
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
        }
        else if (pOam->stage == 1)
        {
            pOam->pOam = sFileSelectAudioLogosOam_StereoActive;
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
        }
    }
}

/**
 * @brief a00e4 | 60 | Processes the audio selection cursor on the file select menu
 */
void FileSelectProcessAudioSelect(struct FileSelectOam* pOam)
{
    if (FILE_SELECT_DATA.helmetPosition == FILE_SELECT_HELMET_POSITION_SOUND)
    {
        pOam->isDrawn = TRUE;

        if (pOam->stage == 0)
        {
            if (gChangedInput & KEY_RIGHT)
            {
                pOam->stage = 1;
                pOam->xPosition = 170;
            }
        }
        else if (pOam->stage == 1)
        {
            if (gChangedInput & KEY_LEFT)
            {
                pOam->stage = 0;
                pOam->xPosition = 102;
            }
        }
    }
    else
    {
        pOam->animationDurationCounter = 0;
        pOam->currentAnimationFrame = 0;
        pOam->isDrawn = FALSE;
    }
}

/**
 * @brief a0144 | 28 | Processes the file overlay on the file select menu
 */
void FileSelectProcessFileOverlay(struct FileSelectOam* pOam)
{
    if (FILE_SELECT_DATA.inputStage == 0)
        pOam->pOam = sFileSelectFileOverlayOamPointers[FILE_SELECT_DATA.helmetPosition];
}

/**
 * @brief a016c | 60 | To document
 */
void unk_a016c(struct FileSelectOam* pOam)
{
    if (FILE_SELECT_DATA.inputStage == 0)
    {
        pOam->pOam = sFileSelectFileOverlayUnderlineOam_2;

        if (FILE_SELECT_DATA.helmetPosition <= FILE_SELECT_HELMET_POSITION_FILE_C)
        {
            pOam->isDrawn = TRUE;

            if (FILE_SELECT_DATA.helmetPosition == FILE_SELECT_HELMET_POSITION_FILE_A)
                pOam->yPosition = 49;
            else if (FILE_SELECT_DATA.helmetPosition == FILE_SELECT_HELMET_POSITION_FILE_B)
                pOam->yPosition = 65;
            else if (FILE_SELECT_DATA.helmetPosition == FILE_SELECT_HELMET_POSITION_FILE_C)
                pOam->yPosition = 81;

            if (gChangedInput & (KEY_A | KEY_START))
                pOam->pOam = sFileSelectFileOverlayUnderlineOam_1;
        }
        else
        {
            pOam->isDrawn = FALSE;
        }
    }
}

/**
 * @brief a01cc | 4 | To document
 */
void unk_a01cc(struct FileSelectOam* pOam)
{
    return;
}

/**
 * @brief a01d0 | 9c | Processes the file action panel on the file select menu
 */
void FileSelectProcessFileActionPanel(struct FileSelectOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->pOam = sFileSelectFileActionPanelOam_Open;
            pOam->stage = 1;
        }
    }
    else if (pOam->stage == 1)
    {
        switch (FILE_SELECT_DATA.inputStage)
        {
            case 4:
            case 21:
            case 26:
            case 33:
                SoundPlay(SOUND_1FD);
                pOam->animationDurationCounter = 0;
                pOam->currentAnimationFrame = 0;
                pOam->pOam = sFileSelectFileActionPanelOam_Closing;
                pOam->stage = 2;
                break;
        }
    }
    else if (pOam->stage == 2)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
        {
            pOam->type = FILE_SELECT_OAM_TYPE_NONE;
            pOam->isDrawn = FALSE;
        }
    }
}

/**
 * @brief a026c | 98 | Processes the copy file panel on the file select menu
 */
void FileSelectProcessCopyFilePanel(struct FileSelectOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->pOam = sFileSelectCopyFilePanelOam_Idle;
            pOam->stage = 1;
        }
    }
    else if (pOam->stage == 1)
    {
        switch (FILE_SELECT_DATA.inputStage)
        {
            case 18:
            case 21:
            case 26:
                SoundPlay(SOUND_1FD);
                pOam->animationDurationCounter = 0;
                pOam->currentAnimationFrame = 0;
                pOam->pOam = sFileSelectCopyFilePanelOam_Closing;
                pOam->stage = 2;
                break;
        }
    }
    else if (pOam->stage == 2)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
        {
            pOam->type = FILE_SELECT_OAM_TYPE_NONE;
            pOam->isDrawn = FALSE;
        }
    }
}

/**
 * @brief a0304 | 98 | Processes the erase file panel on the file select menu
 */
void FileSelectProcessEraseFilePanel(struct FileSelectOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->pOam = sFileSelectCopyFilePanelOam_Idle;
            pOam->stage = 1;
        }
    }
    else if (pOam->stage == 1)
    {
        switch (FILE_SELECT_DATA.inputStage)
        {
            case 29:
            case 31:
            case 33:
                SoundPlay(SOUND_1FD);
                pOam->animationDurationCounter = 0;
                pOam->currentAnimationFrame = 0;
                pOam->pOam = sFileSelectCopyFilePanelOam_Closing;
                pOam->stage = 2;
                break;
        }
    }
    else if (pOam->stage == 2)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
        {
            pOam->type = FILE_SELECT_OAM_TYPE_NONE;
            pOam->isDrawn = FALSE;
        }
    }
}

/**
 * @brief a039c | 88 | To document
 */
void unk_a039c(struct FileSelectOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->pOam = sFileSelectCopyFilePanelOam_Idle;
            pOam->stage = 1;
        }
    }
    else if (pOam->stage == 1)
    {
        if (FILE_SELECT_DATA.inputStage == 11)
        {
            SoundPlay(SOUND_1FD);
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->pOam = sFileSelectCopyFilePanelOam_Closing;
            pOam->stage = 2;
        }
    }
    else if (pOam->stage == 2)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
        {
            pOam->type = FILE_SELECT_OAM_TYPE_NONE;
            pOam->isDrawn = FALSE;
        }
    }
}

/**
 * @brief a0424 | f4 | To document
 */
void unk_a0424(struct FileSelectOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        if (FILE_SELECT_DATA.secondaryCursorPosition == 0)
        {
            if (gChangedInput & KEY_DOWN)
            {
                FILE_SELECT_DATA.secondaryCursorPosition = 1;
                pOam->yPosition = 121;
                SoundPlay(SOUND_1FA);
            }
        }
        else if (FILE_SELECT_DATA.secondaryCursorPosition == 1)
        {
            if (gChangedInput & KEY_UP)
            {
                FILE_SELECT_DATA.secondaryCursorPosition = 0;
                pOam->yPosition = 105;
                SoundPlay(SOUND_1FA);
            }
        }

        if (gChangedInput & KEY_B)
        {
            pOam->stage = 100;
        }
        else if (gChangedInput & (KEY_A | KEY_START))
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            SoundPlay(SOUND_1FE);

            if (FILE_SELECT_DATA.secondaryCursorPosition == 0)
            {
                pOam->pOam = sFileSelectCursorOam_Confirmed;
                pOam->stage = 100;
            }
            else
            {
                pOam->pOam = sFileSelectCursorOam_Confirmed;
                pOam->stage = 100;
            }
        }
    }
    else if (pOam->stage == 1)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
            pOam->animationDurationCounter = 0;

        if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(11.f / 60))
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->stage = 100;
        }
    }
    else
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
            pOam->animationDurationCounter = 0;
    }
}

/**
 * @brief a0518 | 4 | Empty file select OAM handler
 */
void FileSelectProcessOam_Empty(struct FileSelectOam* pOam)
{
    return;
}

