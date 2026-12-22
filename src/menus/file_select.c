#include "menus/file_select.h"
#include "globals.h"
#include "macros.h"
#include "text.h"

#include "data/menus/file_select_data.h"
#include "data/text_data.h"

#include "constants/audio.h"
#include "constants/connection.h"
#include "constants/menus/file_select.h"
#include "constants/game_state.h"
#include "constants/samus.h"
#include "constants/text.h"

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
    [2] = {sFileSelectFileOverlayOam_CopyCtoA, sFileSelectFileOverlayOam_CopyCtoB, sFileSelectFileOverlayOam_CopyCtoB}
};

const u16* sFileSelectTextTileIndentPointers_Japanese[6] = {
    sFileSelectTextTileIndent_MenuOptions_Japanese,
    sFileSelectTextTileIndent_FileOptions_Japanese,
    sFileSelectTextTileIndent_CopyErase_Japanese,
    sFileSelectTextTileIndent_CopyErase_Japanese,
    sFileSelectTextTileIndent_CopyErase_Japanese,
    sFileSelectTextTileIndent_ContinueStartOver_Japanese
};

const u16* sFileSelectTextTileIndentPointers_EnglishGermanItalian[6] = {
    sFileSelectTextTileIndent_MenuOptions_EnglishGermanItalian,
    sFileSelectTextTileIndent_FileOptions_Generic,
    sFileSelectTextTileIndent_CopyErase_Generic,
    sFileSelectTextTileIndent_CopyErase_Generic,
    sFileSelectTextTileIndent_CopyErase_Generic,
    sFileSelectTextTileIndent_ContinueStartOver_Generic
};

const u16* sFileSelectTextTileIndentPointers_French[6] = {
    sFileSelectTextTileIndent_MenuOptions_French,
    sFileSelectTextTileIndent_FileOptions_Generic,
    sFileSelectTextTileIndent_CopyErase_Generic,
    sFileSelectTextTileIndent_CopyErase_Generic,
    sFileSelectTextTileIndent_CopyErase_Generic,
    sFileSelectTextTileIndent_ContinueStartOver_Generic
};

const u16* sFileSelectTextTileIndentPointers_Spanish[6] = {
    sFileSelectTextTileIndent_MenuOptions_Spanish,
    sFileSelectTextTileIndent_FileOptions_Generic,
    sFileSelectTextTileIndent_CopyErase_Generic,
    sFileSelectTextTileIndent_CopyErase_Generic,
    sFileSelectTextTileIndent_CopyErase_Generic,
    sFileSelectTextTileIndent_ContinueStartOver_Generic
};

const u16** sFileSelectTextTileIndentPointers[LANGUAGE_COUNT] = {
    sFileSelectTextTileIndentPointers_Japanese,
    sFileSelectTextTileIndentPointers_Japanese,
    sFileSelectTextTileIndentPointers_EnglishGermanItalian,
    sFileSelectTextTileIndentPointers_EnglishGermanItalian,
    sFileSelectTextTileIndentPointers_French,
    sFileSelectTextTileIndentPointers_EnglishGermanItalian,
    sFileSelectTextTileIndentPointers_Spanish
};

const struct FrameData* sFileSelectAreaOamPointers[LANGUAGE_COUNT][AREA_NORMAL_COUNT] = {
    [LANGUAGE_JAPANESE] = {
        sFileSelectAreaOam_MainDeck_English,
        sFileSelectAreaOam_Sector1_English,
        sFileSelectAreaOam_Sector2_English,
        sFileSelectAreaOam_Sector3_English,
        sFileSelectAreaOam_Sector4_English,
        sFileSelectAreaOam_Sector5_English,
        sFileSelectAreaOam_Sector6_English
    },
    [LANGUAGE_HIRAGANA] = {
        sFileSelectAreaOam_MainDeck_English,
        sFileSelectAreaOam_Sector1_English,
        sFileSelectAreaOam_Sector2_English,
        sFileSelectAreaOam_Sector3_English,
        sFileSelectAreaOam_Sector4_English,
        sFileSelectAreaOam_Sector5_English,
        sFileSelectAreaOam_Sector6_English
    },
    [LANGUAGE_ENGLISH] = {
        sFileSelectAreaOam_MainDeck_English,
        sFileSelectAreaOam_Sector1_English,
        sFileSelectAreaOam_Sector2_English,
        sFileSelectAreaOam_Sector3_English,
        sFileSelectAreaOam_Sector4_English,
        sFileSelectAreaOam_Sector5_English,
        sFileSelectAreaOam_Sector6_English
    },
    [LANGUAGE_GERMAN] = {
        sFileSelectAreaOam_MainDeck_German,
        sFileSelectAreaOam_Sector1_German,
        sFileSelectAreaOam_Sector2_German,
        sFileSelectAreaOam_Sector3_German,
        sFileSelectAreaOam_Sector4_German,
        sFileSelectAreaOam_Sector5_German,
        sFileSelectAreaOam_Sector6_German
    },
    [LANGUAGE_FRENCH] = {
        sFileSelectAreaOam_MainDeck_French,
        sFileSelectAreaOam_Sector1_French,
        sFileSelectAreaOam_Sector2_French,
        sFileSelectAreaOam_Sector3_French,
        sFileSelectAreaOam_Sector4_French,
        sFileSelectAreaOam_Sector5_French,
        sFileSelectAreaOam_Sector6_French
    },
    [LANGUAGE_ITALIAN] = {
        sFileSelectAreaOam_MainDeck_Italian,
        sFileSelectAreaOam_Sector1_Italian,
        sFileSelectAreaOam_Sector2_Italian,
        sFileSelectAreaOam_Sector3_Italian,
        sFileSelectAreaOam_Sector4_Italian,
        sFileSelectAreaOam_Sector5_Italian,
        sFileSelectAreaOam_Sector6_Italian
    },
    [LANGUAGE_SPANISH] = {
        sFileSelectAreaOam_MainDeck_Spanish,
        sFileSelectAreaOam_Sector1_English,
        sFileSelectAreaOam_Sector2_English,
        sFileSelectAreaOam_Sector3_English,
        sFileSelectAreaOam_Sector4_English,
        sFileSelectAreaOam_Sector5_English,
        sFileSelectAreaOam_Sector6_English
    }
};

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

const u16* sFileSelectMiscTextPointers[2] = {
    sFileSelectEmptyFileText,
    sFileSelectSectorAbbreviationText_Unused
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

const u16** sFileSelectEmptyOrCorruptedFileTextPointers[LANGUAGE_COUNT] = {
    sFileSelectMiscTextPointers,
    sFileSelectMiscTextPointers,
    sFileSelectMiscTextPointers,
    sFileSelectMiscTextPointers,
    sFileSelectMiscTextPointers,
    sFileSelectMiscTextPointers,
    sFileSelectMiscTextPointers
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
                FileSelectDrawText(FILE_SELECT_TEXT_VRAM_LOCATION_MENU_OPTIONS);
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
                FileSelectDrawText(FILE_SELECT_TEXT_VRAM_LOCATION_FILE_OPTIONS);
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
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_FILE_OPTIONS_CURSOR, 22, 103, 1);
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
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_FILE_OPTIONS_CURSOR);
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
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_CONTINUE_START_OVER_PANEL, 156, 120, 1);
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
                FileSelectDrawText(FILE_SELECT_TEXT_VRAM_LOCATION_SECONDARY_PANEL);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.inputStage = 10;
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_CONTINUE_START_OVER_CURSOR, 102, 105, 1);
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
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_CONTINUE_START_OVER_CURSOR);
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
                FileSelectDrawText(FILE_SELECT_TEXT_VRAM_LOCATION_SECONDARY_PANEL);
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
                FileSelectDrawText(FILE_SELECT_TEXT_VRAM_LOCATION_SECONDARY_PANEL);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(1.f / 15))
            {
                FILE_SELECT_DATA.dispcntAction = FILE_SELECT_DISPCNT_ACTION_ENABLE_BG0;
                FILE_SELECT_DATA.timer = 0;
                FILE_SELECT_DATA.inputStage = 22;
                FILE_SELECT_DATA.secondaryCursorPosition = 1;
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_COPY_OVER_EXISTING_FILE_CURSOR, sFileSelectCopyOverExistingFileCursorXPositions[gLanguage][1], 145, 1);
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
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_FILE_OPTIONS_CURSOR);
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
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_COPY_OVER_EXISTING_FILE_CURSOR);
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
                FileSelectDrawText(FILE_SELECT_TEXT_VRAM_LOCATION_SECONDARY_PANEL);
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
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_COPY_OVER_EXISTING_FILE_CURSOR);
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
                FileSelectDrawText(FILE_SELECT_TEXT_VRAM_LOCATION_SECONDARY_PANEL);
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
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_FILE_OPTIONS_CURSOR);
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_DELETE_ARROW);
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_COPY_OVER_EXISTING_FILE_CURSOR);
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
                FileSelectDrawText(FILE_SELECT_TEXT_VRAM_LOCATION_SECONDARY_PANEL);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(.2f))
            {
                FILE_SELECT_DATA.secondaryCursorPosition = 1;
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_ERASE_FILE_CURSOR, sFileSelectEraseFileCursorXPositions[gLanguage][1], 145, 1);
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
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_ERASE_FILE_CURSOR);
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
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_ERASE_FILE_CURSOR);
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
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_FILE_OPTIONS_CURSOR);
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_ERASE_FILE_CURSOR);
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
    else if (type == FILE_SELECT_OAM_TYPE_FILE_OPTIONS_CURSOR)
    {
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectCursorOam;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessFileOptionsCursor;
    }
    else if (type == FILE_SELECT_OAM_TYPE_DELETE_ARROW)
    {
        FILE_SELECT_DATA.oam[slot].priority = 1;
        FILE_SELECT_DATA.oam[slot].isDrawn = FALSE;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectFileOverlayOam_A;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessFileCopyCursor;
    }
    else if (type == FILE_SELECT_OAM_TYPE_COPY_OVER_EXISTING_FILE_CURSOR)
    {
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectCursorOam;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessCopyOverExistingFileCursor;
    }
    else if (type == FILE_SELECT_OAM_TYPE_ERASE_FILE_CURSOR)
    {
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectCursorOam;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessEraseFileCursor;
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
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessFileOverlayPart;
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
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessDownwardArrow;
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
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectSecondaryPanelOam_Opening;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessCopyFilePanel;
    }
    else if (type == FILE_SELECT_OAM_TYPE_ERASE_FILE_PANEL)
    {
        SoundPlay(SOUND_1FC);
        FILE_SELECT_DATA.oam[slot].priority = 1;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectSecondaryPanelOam_Opening;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessEraseFilePanel;
    }
    else if (type == FILE_SELECT_OAM_TYPE_AREA_NAME_1)
    {
        FILE_SELECT_DATA.oam[slot].priority = 3;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessOam_Empty;
    }
    else if (type == FILE_SELECT_OAM_TYPE_AREA_NAME_2)
    {
        FILE_SELECT_DATA.oam[slot].priority = 3;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessOam_Empty;
    }
    else if (type == FILE_SELECT_OAM_TYPE_AREA_NAME_3)
    {
        FILE_SELECT_DATA.oam[slot].priority = 3;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessOam_Empty;
    }
    else if (type == FILE_SELECT_OAM_TYPE_CORRUPTED_FILE_PANEL)
    {
        FILE_SELECT_DATA.oam[slot].priority = 2;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectSecondaryPanelOam_Idle;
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
    else if (type == FILE_SELECT_OAM_TYPE_CONTINUE_START_OVER_PANEL)
    {
        SoundPlay(SOUND_1FC);
        FILE_SELECT_DATA.oam[slot].priority = 1;
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectSecondaryPanelOam_Opening;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessContinueStartOverPanel;
    }
    else if (type == FILE_SELECT_OAM_TYPE_CONTINUE_START_OVER_CURSOR)
    {
        FILE_SELECT_DATA.oam[slot].pOam = sFileSelectCursorOam;
        FILE_SELECT_DATA.oam[slot].pFunction = FileSelectProcessContinueStartOverCursor;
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
 * @brief 9fad4 | 1bc | Processes the file options cursor on the file select menu
 */
void FileSelectProcessFileOptionsCursor(struct FileSelectOam *pOam)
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
 * @brief 9fc90 | 14c | Processes the file copy cursor on the file select menu
 */
void FileSelectProcessFileCopyCursor(struct FileSelectOam *pOam)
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
 * @brief 9fddc | 124 | Processes the "copy a file over an existing file" cursor on the file select menu
 */
void FileSelectProcessCopyOverExistingFileCursor(struct FileSelectOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        if (FILE_SELECT_DATA.secondaryCursorPosition == 0)
        {
            if (gChangedInput & KEY_RIGHT)
            {
                FILE_SELECT_DATA.secondaryCursorPosition = 1;
                pOam->xPosition = sFileSelectCopyOverExistingFileCursorXPositions[gLanguage][1];
                SoundPlay(SOUND_1FA);
            }
        }
        else if (FILE_SELECT_DATA.secondaryCursorPosition == 1)
        {
            if (gChangedInput & KEY_LEFT)
            {
                FILE_SELECT_DATA.secondaryCursorPosition = 0;
                pOam->xPosition = sFileSelectCopyOverExistingFileCursorXPositions[gLanguage][0];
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
 * @brief 9ff00 | 124 | Processes the erase file cursor on the file select menu
 */
void FileSelectProcessEraseFileCursor(struct FileSelectOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        if (FILE_SELECT_DATA.secondaryCursorPosition == 0)
        {
            if (gChangedInput & KEY_RIGHT)
            {
                FILE_SELECT_DATA.secondaryCursorPosition = 1;
                pOam->xPosition = sFileSelectEraseFileCursorXPositions[gLanguage][1];
                SoundPlay(SOUND_1FA);
            }
        }
        else if (FILE_SELECT_DATA.secondaryCursorPosition == 1)
        {
            if (gChangedInput & KEY_LEFT)
            {
                FILE_SELECT_DATA.secondaryCursorPosition = 0;
                pOam->xPosition = sFileSelectEraseFileCursorXPositions[gLanguage][0];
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
                DoSoundAction(SOUND_ACTION_ENABLE_STEREO);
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
                DoSoundAction(SOUND_ACTION_DISABLE_STEREO);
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
 * @brief a016c | 60 | Processes a file overlay part on the file select menu (unused?)
 */
void FileSelectProcessFileOverlayPart(struct FileSelectOam* pOam)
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
 * @brief a01cc | 4 | Processes the downward arrow on the corrupted file panel on the file select menu
 */
void FileSelectProcessDownwardArrow(struct FileSelectOam* pOam)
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
            pOam->pOam = sFileSelectSecondaryPanelOam_Idle;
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
                pOam->pOam = sFileSelectSecondaryPanelOam_Closing;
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
            pOam->pOam = sFileSelectSecondaryPanelOam_Idle;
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
                pOam->pOam = sFileSelectSecondaryPanelOam_Closing;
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
 * @brief a039c | 88 | Processes the continue/start over panel on the file select menu
 */
void FileSelectProcessContinueStartOverPanel(struct FileSelectOam* pOam)
{
    const struct FrameData* frame;

    if (pOam->stage == 0)
    {
        frame = &pOam->pOam[pOam->currentAnimationFrame];
        if (frame[0].timer == pOam->animationDurationCounter && frame[1].timer == 0)
        {
            pOam->animationDurationCounter = 0;
            pOam->currentAnimationFrame = 0;
            pOam->pOam = sFileSelectSecondaryPanelOam_Idle;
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
            pOam->pOam = sFileSelectSecondaryPanelOam_Closing;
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
 * @brief a0424 | f4 | Processes the continue/start over cursor on the file select menu
 */
void FileSelectProcessContinueStartOverCursor(struct FileSelectOam* pOam)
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

/**
 * @brief a051c | 520 | Draws energy, E-tanks and ingame time of a file on the file select screen
 */
void FileSelectDrawFileInfo(u8 file)
{
    struct SaveFileInfo* pFileInfo;
    const u8* charSrc;
    void* charDst;
    void* dst;
    const u16* pText;
    u32 width;
    u8 i;
    s32 flag;
    u32 timeDigits[4];
    u32 energyDigits[4];
    s32 etankInfo[4];

    pFileInfo = &gSaveFilesInfo[file];

    if (file == 0)
    {
        charDst = VRAM_BASE;
        charDst += 0x88C0;
    }
    else if (file == 1)
    {
        charDst = VRAM_BASE;
        charDst += 0x90C0;
    }
    else
    {
        charDst = VRAM_BASE;
        charDst += 0x98C0;
    }

    dst = charDst;

    FILE_SELECT_DATA.textTileX = 0;
    FILE_SELECT_DATA.indent = 0;

    if (pFileInfo->exists)
    {
        flag = TRUE;
    }
    else if (gSaveFilesInfo[file].completedGame == TRUE || gSaveFilesInfo[file].introPlayed == TRUE)
    {
        FILE_SELECT_DATA.fileInfo.currentEnergy = STARTING_ENERGY;
        pFileInfo = &FILE_SELECT_DATA.fileInfo;
        flag = TRUE;
    }
    else
    {
        FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_AREA_NAME_1 + file);
        FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_METROID_ICON_1 + file);

        // Clear the BG text graphics of that file
        DMA3_FILL_32(0, charDst, 0x300);
        DMA3_FILL_32(0, charDst + 0x400, 0x300);

        pText = sFileSelectEmptyOrCorruptedFileTextPointers[gLanguage][0];
        FILE_SELECT_DATA.textTileX = 8;

        while (*pText != CHAR_TERMINATOR)
        {
            if (*pText == 0x5A)
                width = TextGetCharacterWidth(*pText) + 2;
            else if (*pText == CHAR_SPACE)
                width = 8 - FILE_SELECT_DATA.indent;
            else
                width = 8;

            charDst = dst - (-FILE_SELECT_DATA.textTileX * 0x20); // Double negative needed for match
            TextDrawCharacter(*pText, charDst, width, FILE_SELECT_DATA.indent, 0);

            FILE_SELECT_DATA.indent += width;
            while (FILE_SELECT_DATA.indent >= 8)
            {
                FILE_SELECT_DATA.indent -= 8;
                FILE_SELECT_DATA.textTileX++;
            }

            pText++;
        }

        flag = FALSE;
    }

    if (flag)
    {
        if (gLanguage != 0) // Needed for matching asm...
            i = 0;

        // energyDigits[0] = energy thousands
        // energyDigits[1] = energy hundreds
        // energyDigits[2] = energy tens
        // energyDigits[3] = energy ones
        energyDigits[0] = DivArmDiv(1000, pFileInfo->currentEnergy);
        etankInfo[0] = energyDigits[1] = DivArmDiv(100, pFileInfo->currentEnergy);
        etankInfo[1] = energyDigits[1] = DivArmMod(10, energyDigits[1]);
        energyDigits[2] = DivArmDiv(10, pFileInfo->currentEnergy);
        energyDigits[2] = DivArmMod(10, energyDigits[2]);
        energyDigits[3] = pFileInfo->currentEnergy;
        energyDigits[3] = DivArmMod(10, energyDigits[3]);

        // Draw energy digits
        for (i = 2; i < ARRAY_SIZE(energyDigits); charDst += 0x20, i++)
        {
            charSrc = &sCharactersGfx[(energyDigits[i] + 0x50) * 0x20];

            DMA3_COPY_32(charSrc, charDst, 0x20 / sizeof(u32));
            DMA3_COPY_32(charSrc + 0x400, charDst + 0x400, 0x20 / sizeof(u32));
        }

        // Clear the space where E-tank and IGT graphics go
        DMA3_FILL_32(0, charDst, 0x200);
        DMA3_FILL_32(0, charDst + 0x400, 0x200);

        // etankInfo[0] = current E-tanks
        // etankInfo[1] = current E-tanks % 2
        // etankInfo[2] = max E-tanks
        // etankInfo[3] = max E-tanks % 2
        etankInfo[1] = DivArmMod(2, etankInfo[1]);
        etankInfo[2] = DivArmDiv(100, pFileInfo->maxEnergy);
        etankInfo[3] = DivArmMod(10, etankInfo[2]);
        etankInfo[3] = DivArmMod(2, etankInfo[3]);

        charSrc = charDst;
        charDst += 0x400;

        // Draw pairs of full E-tanks
        for (i = 0; i < etankInfo[0] - etankInfo[1]; charDst += 0x20, i += 2)
        {
            if (i == 10) // If bottom row full, switch to top row
                charDst -= 0x4A0;

            DMA3_COPY_32(sFileSelectEtankGfx_FullPair, charDst, sizeof(sFileSelectEtankGfx_FullPair) / sizeof(u32));
        }

        // If the number of full E-tanks is odd, draw the last full tank
        if (etankInfo[1] == 1)
        {
            if (i == 10) // If bottom row full, switch to top row
                charDst -= 0x4A0;

            // If all E-tanks are full
            if (etankInfo[2] == etankInfo[0])
            {
                DMA3_COPY_32(sFileSelectEtankGfx_FullSingle, charDst, sizeof(sFileSelectEtankGfx_FullSingle) / sizeof(u32));
            }
            else
            {
                DMA3_COPY_32(sFileSelectEtankGfx_FullEmptyPair, charDst, sizeof(sFileSelectEtankGfx_FullEmptyPair) / sizeof(u32));
            }

            i += 2;
            charDst += 0x20;
        }

        // Draw pairs of empty E-tanks
        for (; i < etankInfo[2] - etankInfo[3]; charDst += 0x20, i += 2)
        {
            if (i == 10) // If bottom row full, switch to top row
                charDst -= 0x4A0;

            DMA3_COPY_32(sFileSelectEtankGfx_EmptyPair, charDst, sizeof(sFileSelectEtankGfx_EmptyPair) / sizeof(u32));
        }

        // If the number of empty E-tanks is odd, draw the last empty tank
        if (etankInfo[3] == 1 && i < etankInfo[2])
        {
            if (i == 10) // If bottom row full, switch to top row
                charDst -= 0x4A0;

            DMA3_COPY_32(sFileSelectEtankGfx_EmptySingle, charDst, sizeof(sFileSelectEtankGfx_EmptySingle) / sizeof(u32));
        }

        charDst = (void*)charSrc + 0xC0;

        // timeDigits[0] = hours tens
        // timeDigits[1] = hours ones
        timeDigits[0] = DivArmDiv(10, pFileInfo->igtHours);
        timeDigits[0] = DivArmMod(10, timeDigits[0]);
        timeDigits[1] = pFileInfo->igtHours;
        timeDigits[1] = DivArmMod(10, timeDigits[1]);

        // Draw hours digits
        for (i = 0; i <= 1; charDst += 0x20, i++)
        {
            charSrc = &sCharactersGfx[(timeDigits[i] + 0x50) * 0x20];

            DMA3_COPY_32(charSrc, charDst, 0x20 / sizeof(u32));
            DMA3_COPY_32(charSrc + 0x400, charDst + 0x400, 0x20 / sizeof(u32));
        }

        // Draw colon between hours and minutes
        FILE_SELECT_DATA.textTileX = 10;
        charDst = dst + FILE_SELECT_DATA.textTileX * 0x20;
        width = TextGetCharacterWidth(0x5A) + 3;
        TextDrawCharacter(0x5A, charDst, width, FILE_SELECT_DATA.indent, 0);

        FILE_SELECT_DATA.indent += width;
        while (FILE_SELECT_DATA.indent >= 8)
        {
            FILE_SELECT_DATA.indent -= 8;
            FILE_SELECT_DATA.textTileX++;
        }

        // timeDigits[0] = minutes tens
        // timeDigits[1] = minutes ones
        timeDigits[0] = DivArmDiv(10, pFileInfo->igtMinutes);
        timeDigits[0] = DivArmMod(10, timeDigits[0]);
        timeDigits[1] = pFileInfo->igtMinutes;
        timeDigits[1] = DivArmMod(10, timeDigits[1]);

        // Draw minutes digits
        for (i = 0; i <= 1; i++)
        {
            charDst = dst - (-FILE_SELECT_DATA.textTileX * 0x20); // Double negative needed for match
            TextDrawCharacter(timeDigits[i] + 0x50, charDst, 8, FILE_SELECT_DATA.indent, 0);

            FILE_SELECT_DATA.indent += 8;
            while (FILE_SELECT_DATA.indent >= 8)
            {
                FILE_SELECT_DATA.indent -= 8;
                FILE_SELECT_DATA.textTileX++;
            }
        }

        FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_AREA_NAME_1 + file);
        FileSelectSetUpAreaNameOam(FILE_SELECT_OAM_TYPE_AREA_NAME_1 + file, 157, file * 16 + 32, pFileInfo->currentArea);
        FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_METROID_ICON_1 + file);

        if (gSaveFilesInfo[file].completedGame == TRUE)
            FileSelectSetupOam(FILE_SELECT_OAM_TYPE_METROID_ICON_1 + file, 220, file * 16 + 40, 1);
    }
}

/**
 * @brief a0a3c | 148 | Draws text to VRAM for the file select menu
 */
void FileSelectDrawText(FileSelectTextVramLocation location)
{
    const u16* pTileIndent;
    void* dst;
    u32 color;
    u32* charDst;
    u32 width;

    FILE_SELECT_DATA.textTileY = 0;
    FILE_SELECT_DATA.textTileX = 0;
    FILE_SELECT_DATA.indent = 0;

    if (FILE_SELECT_DATA.textId == FST_COUNT + MISC_TEXT_CONTINUE_START_OVER)
        pTileIndent = sFileSelectTextTileIndentPointers[gLanguage][5];
    else
        pTileIndent = sFileSelectTextTileIndentPointers[gLanguage][FILE_SELECT_DATA.textId];

    if (location == FILE_SELECT_TEXT_VRAM_LOCATION_MENU_OPTIONS)
    {
        dst = VRAM_BASE + 0x8000;
        color = 6;
    }
    else if (location == FILE_SELECT_TEXT_VRAM_LOCATION_FILE_OPTIONS)
    {
        dst = VRAM_BASE + 0xB000;
        color = 0;
    }
    else if (location == FILE_SELECT_TEXT_VRAM_LOCATION_SECONDARY_PANEL)
    {
        dst = VRAM_BASE + 0xC800;
        color = 0;
    }

    while (*FILE_SELECT_DATA.pText != CHAR_TERMINATOR)
    {
        if (*FILE_SELECT_DATA.pText == CHAR_NEWLINE)
        {
            FILE_SELECT_DATA.textTileX = 0;
            FILE_SELECT_DATA.textTileY += 2;
            FILE_SELECT_DATA.indent = 0;
            pTileIndent++;
            color = 0;
        }
        else
        {
            charDst = FILE_SELECT_DATA.textTileX * 0x20 + FILE_SELECT_DATA.textTileY * 0x400 + dst + *pTileIndent * 0x20;
            width = TextGetCharacterWidth(*FILE_SELECT_DATA.pText);
            TextDrawCharacter(*FILE_SELECT_DATA.pText, charDst, width, FILE_SELECT_DATA.indent, color);

            FILE_SELECT_DATA.indent += width;
            while (FILE_SELECT_DATA.indent >= 8)
            {
                FILE_SELECT_DATA.indent -= 8;
                FILE_SELECT_DATA.textTileX++;
            }
        }

        FILE_SELECT_DATA.pText++;
    }
}

/**
 * @brief a0b84 | 280 | Processes corrupted files on the file select menu
 */
boolu32 FileSelectProcessCorruptedFile(void)
{
    boolu32 finished;

    finished = FALSE;

    FileSelectProcessOam();

    switch (FILE_SELECT_DATA.corruptedFileProcessingStage)
    {
        case 0:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                FileSelectDrawText(FILE_SELECT_TEXT_VRAM_LOCATION_MENU_OPTIONS);
            }
            else if (FILE_SELECT_DATA.timer == 2 * DELTA_TIME)
            {
                if (!gSaveFilesInfo[0].corruptionFlag)
                    FileSelectDrawFileInfo(0);
                else
                    FileSelectDrawFileCorruptedText(0);
            }
            else if (FILE_SELECT_DATA.timer == 3 * DELTA_TIME)
            {
                if (!gSaveFilesInfo[1].corruptionFlag)
                    FileSelectDrawFileInfo(1);
                else
                    FileSelectDrawFileCorruptedText(1);
            }
            else if (FILE_SELECT_DATA.timer == 4 * DELTA_TIME)
            {
                if (!gSaveFilesInfo[2].corruptionFlag)
                    FileSelectDrawFileInfo(2);
                else
                    FileSelectDrawFileCorruptedText(2);

                FILE_SELECT_DATA.timer = 0;
                gWrittenToBldy = 14;
                FILE_SELECT_DATA.corruptedFileProcessingStage = 1;
            }
            break;

        case 1:
            if (gWrittenToBldy != 0)
                gWrittenToBldy--;
            else
                FILE_SELECT_DATA.corruptedFileProcessingStage = 2;
            break;

        case 2:
            for (; FILE_SELECT_DATA.corruptedFileSlot < SAVE_FILE_COUNT; FILE_SELECT_DATA.corruptedFileSlot++)
            {
                if (gSaveFilesInfo[FILE_SELECT_DATA.corruptedFileSlot].corruptionFlag)
                {
                    FILE_SELECT_DATA.corruptedFileProcessingStage = 3;
                    break;
                }
            }

            if (FILE_SELECT_DATA.corruptedFileSlot == SAVE_FILE_COUNT)
                FILE_SELECT_DATA.corruptedFileProcessingStage = 7;
            break;

        case 3:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(1.f / 6))
            {
                FILE_SELECT_DATA.corruptedFileProcessingStage = 4;
                FILE_SELECT_DATA.timer = 0;
                FileSelectSetupOam(FILE_SELECT_OAM_TYPE_CORRUPTED_FILE_PANEL, 122, 68, FALSE);
            }
            break;

        case 4:
            if (gSaveFilesInfo[FILE_SELECT_DATA.corruptedFileSlot].corruptionFlag == TRUE)
                FILE_SELECT_DATA.textId = FST_SAVE_DATA_A_CORRUPT_BACKUP + FILE_SELECT_DATA.corruptedFileSlot;
            else
                FILE_SELECT_DATA.textId = FST_SAVE_DATA_A_CORRUPT_ERASE + FILE_SELECT_DATA.corruptedFileSlot;

            FILE_SELECT_DATA.pText = sFileSelectTextPointers[gLanguage][FILE_SELECT_DATA.textId];
            FileSelectDrawCorruptionText(FILE_SELECT_TEXT_VRAM_LOCATION_FILE_OPTIONS);
            FileSelectSetupOam(FILE_SELECT_OAM_TYPE_DOWNWARD_ARROW, SCREEN_X_MIDDLE, 100, FALSE);
            FILE_SELECT_DATA.dispcntAction = 3;
            FILE_SELECT_DATA.corruptedFileProcessingStage = 5;
            break;

        case 5:
            if (gChangedInput & (KEY_A | KEY_B))
            {
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_DOWNWARD_ARROW);
                FileSelectDestroyOamOfType(FILE_SELECT_OAM_TYPE_CORRUPTED_FILE_PANEL);
                SoundPlay(SOUND_1FB);
                FILE_SELECT_DATA.dispcntAction = 4;
                Sram_SetCurrentFile(FILE_SELECT_DATA.corruptedFileSlot);
                FileSelectDrawFileInfo(FILE_SELECT_DATA.corruptedFileSlot);
                FILE_SELECT_DATA.corruptedFileProcessingStage = 6;
            }
            break;

        case 6:
            APPLY_DELTA_TIME_INC(FILE_SELECT_DATA.timer);
            if (FILE_SELECT_DATA.timer == DELTA_TIME)
            {
                DMA3_FILL_32(0, VRAM_BASE + 0xB000, 0x1800);
            }
            else if (FILE_SELECT_DATA.timer == CONVERT_SECONDS(1.f / 6))
            {
                FILE_SELECT_DATA.corruptedFileProcessingStage = 2;
                FILE_SELECT_DATA.timer = 0;
            }
            break;

        case 7:
            FILE_SELECT_DATA.timer = 0;
            finished = TRUE;
            break;
    }

    FileSelectDrawAllOam();

    return finished;
}

/**
 * @brief a0e04 | 114 | Draws file info text for a corrupted file on the file select menu
 */
void FileSelectDrawFileCorruptedText(u8 file)
{
    void* dst;
    void* tmpDst;
    const u16* pText;
    u32 width;

    if (file == 0)
    {
        dst = VRAM_BASE;
        dst += 0x88C0;
    }
    else if (file == 1)
    {
        dst = VRAM_BASE;
        dst += 0x90C0;
    }
    else
    {
        dst = VRAM_BASE;
        dst += 0x98C0;
    }

    tmpDst = dst;

    FILE_SELECT_DATA.textTileX = 0;
    FILE_SELECT_DATA.indent = 0;

    EMPTY_DO_WHILE

    DMA3_FILL_32(0, dst, 0x300);
    DMA3_FILL_32(0, dst + 0x400, 0x300);

    pText = sFileSelectEmptyOrCorruptedFileTextPointers[gLanguage][0];
    FILE_SELECT_DATA.textTileX = 8;

    while (*pText != CHAR_TERMINATOR)
    {
        if (*pText == 0x5A)
            width = TextGetCharacterWidth(*pText) + 3;
        else if (*pText == CHAR_SPACE)
            width = 8 - FILE_SELECT_DATA.indent;
        else
            width = 8;

        dst = tmpDst - (-FILE_SELECT_DATA.textTileX * 0x20); // Double negative needed for matching asm
        TextDrawCharacter(*pText, dst, width, FILE_SELECT_DATA.indent, 0);

        FILE_SELECT_DATA.indent += width;
        while (FILE_SELECT_DATA.indent >= 8)
        {
            FILE_SELECT_DATA.indent -= 8;
            FILE_SELECT_DATA.textTileX++;
        }

        pText++;
    }
}

/**
 * @brief a0f18 | f0 | Draws the "save data is corrupt" text for the file select menu
 */
void FileSelectDrawCorruptionText(FileSelectTextVramLocation location)
{
    void* dst;
    u32* charDst;
    u32 width;

    FILE_SELECT_DATA.textTileY = 0;
    FILE_SELECT_DATA.textTileX = 0;
    FILE_SELECT_DATA.indent = 0;

    if (location == FILE_SELECT_TEXT_VRAM_LOCATION_MENU_OPTIONS)
        dst = VRAM_BASE + 0x8000;
    else if (location == FILE_SELECT_TEXT_VRAM_LOCATION_FILE_OPTIONS)
        dst = VRAM_BASE + 0xB000;
    else if (location == FILE_SELECT_TEXT_VRAM_LOCATION_SECONDARY_PANEL)
        dst = VRAM_BASE + 0xC800;

    while (*FILE_SELECT_DATA.pText != CHAR_TERMINATOR)
    {
        if (*FILE_SELECT_DATA.pText == CHAR_NEWLINE)
        {
            FILE_SELECT_DATA.textTileX = 0;
            FILE_SELECT_DATA.textTileY += 2;
            FILE_SELECT_DATA.indent = 0;
        }
        else
        {
            // The casts are needed for matching asm
            charDst = (u32*)(FILE_SELECT_DATA.textTileX * 0x20 + FILE_SELECT_DATA.textTileY * 0x400);
            charDst = dst + (u32)charDst;
            width = TextGetCharacterWidth(*FILE_SELECT_DATA.pText);
            TextDrawCharacter(*FILE_SELECT_DATA.pText, charDst, width, FILE_SELECT_DATA.indent, 0);

            FILE_SELECT_DATA.indent += width;
            while (FILE_SELECT_DATA.indent >= 8)
            {
                FILE_SELECT_DATA.indent -= 8;
                FILE_SELECT_DATA.textTileX++;
            }
        }

        FILE_SELECT_DATA.pText++;
    }
}

/**
 * @brief a1008 | 34 | Destroys a file select menu oam of the given
 */
void FileSelectDestroyOamOfType(FileSelectOamType type)
{
    u8 slot;

    for (slot = 0; slot < ARRAY_SIZE(FILE_SELECT_DATA.oam); slot++)
    {
        if (FILE_SELECT_DATA.oam[slot].type == type)
        {
            FILE_SELECT_DATA.oam[slot].type = FILE_SELECT_OAM_TYPE_NONE;
            FILE_SELECT_DATA.oam[slot].isDrawn = FALSE;
            break;
        }
    }
}

/**
 * @brief a103c | 190 | Spawns an area name OAM for the file select menu
 */
void FileSelectSetUpAreaNameOam(FileSelectOamType type, s16 xPosition, s16 yPosition, s16 area)
{
    u8 slot;

    slot = FileSelectSetupOam(type, xPosition, yPosition, 1);

    switch (area)
    {
        case AREA_SECTOR_1:
            FILE_SELECT_DATA.oam[slot].pOam = sFileSelectAreaOamPointers[gLanguage][AREA_SECTOR_1];
            break;

        case AREA_SECTOR_2:
            FILE_SELECT_DATA.oam[slot].pOam = sFileSelectAreaOamPointers[gLanguage][AREA_SECTOR_2];
            break;

        case AREA_SECTOR_3:
            FILE_SELECT_DATA.oam[slot].pOam = sFileSelectAreaOamPointers[gLanguage][AREA_SECTOR_3];
            break;

        case AREA_SECTOR_4:
            FILE_SELECT_DATA.oam[slot].pOam = sFileSelectAreaOamPointers[gLanguage][AREA_SECTOR_4];
            break;

        case AREA_SECTOR_5:
            FILE_SELECT_DATA.oam[slot].pOam = sFileSelectAreaOamPointers[gLanguage][AREA_SECTOR_5];
            break;

        case AREA_SECTOR_6:
            FILE_SELECT_DATA.oam[slot].pOam = sFileSelectAreaOamPointers[gLanguage][AREA_SECTOR_6];
            break;

        case AREA_MAIN_DECK:
        default:
            FILE_SELECT_DATA.oam[slot].pOam = sFileSelectAreaOamPointers[gLanguage][AREA_MAIN_DECK];
            break;
    }
}

/**
 * @brief a11cc | 3c | Processes all active file select menu OAMs by running their handler functions
 */
void FileSelectProcessOam(void)
{
    u8 i;

    for (i = 0; i < ARRAY_SIZE(FILE_SELECT_DATA.oam); i++)
    {
        if (FILE_SELECT_DATA.oam[i].type != FILE_SELECT_OAM_TYPE_NONE)
            FILE_SELECT_DATA.oam[i].pFunction(&FILE_SELECT_DATA.oam[i]);
    }
}

/**
 * @brief a1208 | 40 | Draws all file select menu OAMs with active draw flags
 */
void FileSelectDrawAllOam(void)
{
    u8 i;

    for (i = 0; i < ARRAY_SIZE(FILE_SELECT_DATA.oam); i++)
    {
        if (FILE_SELECT_DATA.oam[i].isDrawn)
            FileSelectDrawOam(&FILE_SELECT_DATA.oam[i]);
    }

    ResetFreeOam();
    gNextOamSlot = 0;
}

/**
 * @brief a1248 | 188 | Draws an OAM for the file select menu
 */
void FileSelectDrawOam(struct FileSelectOam* pOam)
{
    const struct FrameData* frame;
    const u16* src;
    u16* dst;
    u16 partsCount;
    s32 i;
    u16 part1;
    u16 part2;
    u32 slot;
    u32 offset;
    u16 x;
    u16 y;

    dst = (u16*)&gOamData[gNextOamSlot];
    frame = &pOam->pOam[pOam->currentAnimationFrame];
    if (frame->timer == pOam->animationDurationCounter)
    {
        pOam->currentAnimationFrame++;
        pOam->animationDurationCounter = 0;
        frame++;
    }

    if (frame->timer == 0)
    {
        frame -= pOam->currentAnimationFrame;
        pOam->currentAnimationFrame = 0;
    }

    src = frame->pFrame;
    partsCount = *src++;

    for (i = 0; i < partsCount; i++)
    {
        part1 = *src++;
        part2 = *src++;

        *dst++ = part1;
        *dst++ = part2;
        *dst++ = *src++;

        slot = gNextOamSlot + i;

        if (pOam->xFlip == TRUE)
        {
            gOamData[slot].split.xFlip ^= TRUE;
            offset = sFileSelectOamXFlipOffsets[gOamData[slot].split.shape][gOamData[slot].split.size] * 8 + part2;
            x = MOD_AND(pOam->xPosition - offset, 512);
            y = MOD_AND(part1 + pOam->yPosition, 256);
        }
        else
        {
            y = MOD_AND(part1 + pOam->yPosition, 256);
            x = MOD_AND(part2 + pOam->xPosition, 512);
        }

        gOamData[slot].split.y = y;
        gOamData[slot].split.x = x;
        gOamData[slot].split.priority = pOam->priority;
        gOamData[slot].split.paletteNum += pOam->palette;
        gOamData[slot].split.tileNum += pOam->tile;
        gOamData[slot].split.objMode = pOam->objMode;

        dst++;
    }

    gNextOamSlot += partsCount;
    pOam->animationDurationCounter++;
}
