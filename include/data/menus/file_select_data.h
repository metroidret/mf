#ifndef FILE_SELECT_DATA_H
#define FILE_SELECT_DATA_H

#include "types.h"

#include "constants/game_state.h"

#include "gba/memory.h"

extern const u32 sFileSelectFileOverlayTextTilemap[245];
extern const u32 sFileSelectFileActionPanelTextTilemap[155];
extern const u32 sFileSelectSecondaryPanelTextTilemap[154];

extern const u16 sFileSelectPal_73dac4[1 * PAL_ROW];

extern const u32 sFileSelectEtankGfx_EmptySingle[8];
extern const u32 sFileSelectEtankGfx_FullSingle[8];
extern const u32 sFileSelectEtankGfx_EmptyPair[8];
extern const u32 sFileSelectEtankGfx_FullEmptyPair[8];
extern const u32 sFileSelectEtankGfx_FullPair[8];

extern const u16 sFileSelectTextPal[1 * PAL_ROW];

extern const u8 sFileSelectOamXFlipOffsets[3][4];
extern const u8 sFileSelectCopyOverExistingFileCursorXPositions[LANGUAGE_COUNT][2];
extern const u8 sFileSelectEraseFileCursorXPositions[LANGUAGE_COUNT][2];

extern const u16 sFileSelectTextTileIndent_MenuOptions_Japanese[3];
extern const u16 sArray_73dbd2[3];
extern const u16 sFileSelectTextTileIndent_FileOptions_Japanese[3];
extern const u16 sFileSelectTextTileIndent_CopyErase_Japanese[3];
extern const u16 sFileSelectTextTileIndent_ContinueStartOver_Japanese[3];
extern const u16 sFileSelectTextTileIndent_MenuOptions_EnglishGermanItalian[3];
extern const u16 sArray_73dbf0[3];
extern const u16 sFileSelectTextTileIndent_FileOptions_Generic[3];
extern const u16 sFileSelectTextTileIndent_CopyErase_Generic[3];
extern const u16 sFileSelectTextTileIndent_ContinueStartOver_Generic[3];
extern const u16 sFileSelectTextTileIndent_MenuOptions_French[3];
extern const u16 sArray_73dc0e[3];
extern const u16 sFileSelectTextTileIndent_MenuOptions_Spanish[3];
extern const u16 sArray_73dc1a[3];

extern const u32 sFileSelectObjGfx[1413];

extern const struct FrameData sOam_7406f8[2];
extern const struct FrameData sOam_740708[2];
extern const struct FrameData sOam_740718[2];
extern const struct FrameData sOam_740728[2];
extern const struct FrameData sOam_740738[2];
extern const struct FrameData sOam_740748[3];
extern const struct FrameData sOam_740760[3];
extern const struct FrameData sOam_740778[3];
extern const struct FrameData sOam_740790[3];
extern const struct FrameData sOam_7407a8[3];
extern const struct FrameData sFileSelectAudioLogosOam_SelectingMono[2];
extern const struct FrameData sFileSelectAudioLogosOam_SelectingStereo[2];
extern const struct FrameData sFileSelectAudioLogosOam_MonoActive[2];
extern const struct FrameData sFileSelectAudioLogosOam_StereoActive[2];
extern const struct FrameData sFileSelectFileOverlayOam_CopyAtoB[4];
extern const struct FrameData sFileSelectFileOverlayOam_CopyAtoC[4];
extern const struct FrameData sFileSelectFileOverlayOam_CopyBtoA[4];
extern const struct FrameData sOam_740860[2];
extern const struct FrameData sOam_740870[2];
extern const struct FrameData sFileSelectDownwardArrowOam[5];
extern const struct FrameData sOam_7408a8[3];
extern const struct FrameData sFileSelectFileOverlayOam_None[2];
extern const struct FrameData sFileSelectFileOverlayUnderlineOam_1[2];
extern const struct FrameData sFileSelectFileOverlayUnderlineOam_2[2];
extern const struct FrameData sFileSelectAudioSelectorOam[5];
extern const struct FrameData sFileSelectFileActionPanelOam_Opening[5];
extern const struct FrameData sFileSelectFileActionPanelOam_Open[2];
extern const struct FrameData sFileSelectFileActionPanelOam_Closing[5];
extern const struct FrameData sFileSelectSecondaryPanelOam_Opening[5];
extern const struct FrameData sFileSelectSecondaryPanelOam_Idle[2];
extern const struct FrameData sFileSelectSecondaryPanelOam_Closing[5];
extern const struct FrameData sFileSelectAreaOam_Sector1_English[2];
extern const struct FrameData sFileSelectAreaOam_Sector2_English[2];
extern const struct FrameData sFileSelectAreaOam_Sector3_English[2];
extern const struct FrameData sFileSelectAreaOam_Sector4_English[2];
extern const struct FrameData sFileSelectAreaOam_Sector5_English[2];
extern const struct FrameData sFileSelectAreaOam_Sector6_English[2];
extern const struct FrameData sFileSelectAreaOam_MainDeck_English[2];
extern const struct FrameData sFileSelectSamusHeadOam_Idle[5];
extern const struct FrameData sFileSelectSamusHeadOam_Turning[9];
extern const struct FrameData sFileSelectFileOverlayOam_A[2];
extern const struct FrameData sFileSelectFileOverlayOam_B[2];
extern const struct FrameData sFileSelectFileOverlayOam_C[2];
extern const struct FrameData sFileSelectFileOverlayOam_CopyBtoC[4];
extern const struct FrameData sFileSelectFileOverlayOam_CopyCtoA[4];
extern const struct FrameData sFileSelectFileOverlayOam_CopyCtoB[4];
extern const struct FrameData sFileSelectCursorOam[5];
extern const struct FrameData sFileSelectCursorOam_Confirmed[5];
extern const struct FrameData sFileSelectMetroidIconOam[2];
extern const struct FrameData sFileSelectAreaOam_Sector1_German[2];
extern const struct FrameData sFileSelectAreaOam_Sector2_German[2];
extern const struct FrameData sFileSelectAreaOam_Sector3_German[2];
extern const struct FrameData sFileSelectAreaOam_Sector4_German[2];
extern const struct FrameData sFileSelectAreaOam_Sector5_German[2];
extern const struct FrameData sFileSelectAreaOam_Sector6_German[2];
extern const struct FrameData sFileSelectAreaOam_MainDeck_German[2];
extern const struct FrameData sFileSelectAreaOam_Sector1_French[2];
extern const struct FrameData sFileSelectAreaOam_Sector2_French[2];
extern const struct FrameData sFileSelectAreaOam_Sector3_French[2];
extern const struct FrameData sFileSelectAreaOam_Sector4_French[2];
extern const struct FrameData sFileSelectAreaOam_Sector5_French[2];
extern const struct FrameData sFileSelectAreaOam_Sector6_French[2];
extern const struct FrameData sFileSelectAreaOam_MainDeck_French[2];
extern const struct FrameData sFileSelectAreaOam_Sector1_Italian[2];
extern const struct FrameData sFileSelectAreaOam_Sector2_Italian[2];
extern const struct FrameData sFileSelectAreaOam_Sector3_Italian[2];
extern const struct FrameData sFileSelectAreaOam_Sector4_Italian[2];
extern const struct FrameData sFileSelectAreaOam_Sector5_Italian[2];
extern const struct FrameData sFileSelectAreaOam_Sector6_Italian[2];
extern const struct FrameData sFileSelectAreaOam_MainDeck_Italian[2];
extern const struct FrameData sFileSelectAreaOam_MainDeck_Spanish[2];

extern const u16 sFileSelectObjPal[16 * PAL_ROW];

extern const u16 sFileSelectText_Japanese_MenuOptions[];
extern const u16 sFileSelectText_Japanese_FileOptions[];
extern const u16 sFileSelectText_Japanese_CopyPrompt[];
extern const u16 sFileSelectText_Japanese_CopyWarning[];
extern const u16 sFileSelectText_Japanese_EraseWarning[];
extern const u16 sFileSelectText_Japanese_SaveDataACorrupt_Backup[];
extern const u16 sFileSelectText_Japanese_SaveDataBCorrupt_Backup[];
extern const u16 sFileSelectText_Japanese_SaveDataCCorrupt_Backup[];
extern const u16 sFileSelectText_Japanese_SaveDataACorrupt_Erase[];
extern const u16 sFileSelectText_Japanese_SaveDataBCorrupt_Erase[];
extern const u16 sFileSelectText_Japanese_SaveDataCCorrupt_Erase[];

extern const u16 sMiscText_Japanese_PressStart[];
extern const u16 sMiscText_Japanese_SelectLanguage[];
extern const u16 sMiscText_Japanese_TryAgain[];
extern const u16 sMiscText_Japanese_YesReturnToGame[];
extern const u16 sMiscText_Japanese_NoGoToTitle[];
extern const u16 sMiscText_Japanese_ClearTime[];
extern const u16 sMiscText_Japanese_ItemCollectionRate[];
extern const u16 sMiscText_Japanese_SeeYouNextMission[];
extern const u16 sMiscText_Japanese_OperationComplete[];
extern const u16 sMiscText_Japanese_EraseDataLine1[];
extern const u16 sMiscText_Japanese_EraseDataLine2[];
extern const u16 sMiscText_Japanese_EraseDataConfirmLine1[];
extern const u16 sMiscText_Japanese_EraseDataConfirmLine2[];
extern const u16 sMiscText_Japanese_ContinueStartOver[];

extern const u16 sFileSelectText_English_MenuOptions[];
extern const u16 sFileSelectText_English_FileOptions[];
extern const u16 sFileSelectText_English_CopyPrompt[];
extern const u16 sFileSelectText_English_CopyWarning[];
extern const u16 sFileSelectText_English_EraseWarning[];
extern const u16 sFileSelectText_English_SaveDataACorrupt_Backup[];
extern const u16 sFileSelectText_English_SaveDataBCorrupt_Backup[];
extern const u16 sFileSelectText_English_SaveDataCCorrupt_Backup[];
extern const u16 sFileSelectText_English_SaveDataACorrupt_Erase[];
extern const u16 sFileSelectText_English_SaveDataBCorrupt_Erase[];
extern const u16 sFileSelectText_English_SaveDataCCorrupt_Erase[];

extern const u16 sMiscText_English_PressStart[];
extern const u16 sMiscText_English_SelectLanguage[];
extern const u16 sMiscText_English_TryAgain[];
extern const u16 sMiscText_English_YesReturnToGame[];
extern const u16 sMiscText_English_NoGoToTitle[];
extern const u16 sMiscText_English_ClearTime[];
extern const u16 sMiscText_English_ItemCollectionRate[];
extern const u16 sMiscText_English_SeeYouNextMission[];
extern const u16 sMiscText_English_OperationComplete[];
extern const u16 sMiscText_English_EraseDataLine1[];
extern const u16 sMiscText_English_EraseDataLine2[];
extern const u16 sMiscText_English_EraseDataConfirmLine1[];
extern const u16 sMiscText_English_EraseDataConfirmLine2[];
extern const u16 sMiscText_English_ContinueStartOver[];

extern const u16 sFileSelectText_German_MenuOptions[];
extern const u16 sFileSelectText_German_FileOptions[];
extern const u16 sFileSelectText_German_CopyPrompt[];
extern const u16 sFileSelectText_German_CopyWarning[];
extern const u16 sFileSelectText_German_EraseWarning[];
extern const u16 sFileSelectText_German_SaveDataACorrupt_Backup[];
extern const u16 sFileSelectText_German_SaveDataBCorrupt_Backup[];
extern const u16 sFileSelectText_German_SaveDataCCorrupt_Backup[];
extern const u16 sFileSelectText_German_SaveDataACorrupt_Erase[];
extern const u16 sFileSelectText_German_SaveDataBCorrupt_Erase[];
extern const u16 sFileSelectText_German_SaveDataCCorrupt_Erase[];

extern const u16 sMiscText_German_PressStart[];
extern const u16 sMiscText_German_SelectLanguage[];
extern const u16 sMiscText_German_TryAgain[];
extern const u16 sMiscText_German_YesReturnToGame[];
extern const u16 sMiscText_German_NoGoToTitle[];
extern const u16 sMiscText_German_ClearTime[];
extern const u16 sMiscText_German_ItemCollectionRate[];
extern const u16 sMiscText_German_SeeYouNextMission[];
extern const u16 sMiscText_German_OperationComplete[];
extern const u16 sMiscText_German_EraseDataLine1[];
extern const u16 sMiscText_German_EraseDataLine2[];
extern const u16 sMiscText_German_EraseDataConfirmLine1[];
extern const u16 sMiscText_German_EraseDataConfirmLine2[];
extern const u16 sMiscText_German_ContinueStartOver[];

extern const u16 sFileSelectText_French_MenuOptions[];
extern const u16 sFileSelectText_French_FileOptions[];
extern const u16 sFileSelectText_French_CopyPrompt[];
extern const u16 sFileSelectText_French_CopyWarning[];
extern const u16 sFileSelectText_French_EraseWarning[];
extern const u16 sFileSelectText_French_SaveDataACorrupt_Backup[];
extern const u16 sFileSelectText_French_SaveDataBCorrupt_Backup[];
extern const u16 sFileSelectText_French_SaveDataCCorrupt_Backup[];
extern const u16 sFileSelectText_French_SaveDataACorrupt_Erase[];
extern const u16 sFileSelectText_French_SaveDataBCorrupt_Erase[];
extern const u16 sFileSelectText_French_SaveDataCCorrupt_Erase[];

extern const u16 sMiscText_French_PressStart[];
extern const u16 sMiscText_French_SelectLanguage[];
extern const u16 sMiscText_French_TryAgain[];
extern const u16 sMiscText_French_YesReturnToGame[];
extern const u16 sMiscText_French_NoGoToTitle[];
extern const u16 sMiscText_French_ClearTime[];
extern const u16 sMiscText_French_ItemCollectionRate[];
extern const u16 sMiscText_French_SeeYouNextMission[];
extern const u16 sMiscText_French_OperationComplete[];
extern const u16 sMiscText_French_EraseDataLine1[];
extern const u16 sMiscText_French_EraseDataLine2[];
extern const u16 sMiscText_French_EraseDataConfirmLine1[];
extern const u16 sMiscText_French_EraseDataConfirmLine2[];
extern const u16 sMiscText_French_ContinueStartOver[];

extern const u16 sFileSelectText_Italian_MenuOptions[];
extern const u16 sFileSelectText_Italian_FileOptions[];
extern const u16 sFileSelectText_Italian_CopyPrompt[];
extern const u16 sFileSelectText_Italian_CopyWarning[];
extern const u16 sFileSelectText_Italian_EraseWarning[];
extern const u16 sFileSelectText_Italian_SaveDataACorrupt_Backup[];
extern const u16 sFileSelectText_Italian_SaveDataBCorrupt_Backup[];
extern const u16 sFileSelectText_Italian_SaveDataCCorrupt_Backup[];
extern const u16 sFileSelectText_Italian_SaveDataACorrupt_Erase[];
extern const u16 sFileSelectText_Italian_SaveDataBCorrupt_Erase[];
extern const u16 sFileSelectText_Italian_SaveDataCCorrupt_Erase[];

extern const u16 sMiscText_Italian_PressStart[];
extern const u16 sMiscText_Italian_SelectLanguage[];
extern const u16 sMiscText_Italian_TryAgain[];
extern const u16 sMiscText_Italian_YesReturnToGame[];
extern const u16 sMiscText_Italian_NoGoToTitle[];
extern const u16 sMiscText_Italian_ClearTime[];
extern const u16 sMiscText_Italian_ItemCollectionRate[];
extern const u16 sMiscText_Italian_SeeYouNextMission[];
extern const u16 sMiscText_Italian_OperationComplete[];
extern const u16 sMiscText_Italian_EraseDataLine1[];
extern const u16 sMiscText_Italian_EraseDataLine2[];
extern const u16 sMiscText_Italian_EraseDataConfirmLine1[];
extern const u16 sMiscText_Italian_EraseDataConfirmLine2[];
extern const u16 sMiscText_Italian_ContinueStartOver[];

extern const u16 sFileSelectText_Spanish_MenuOptions[];
extern const u16 sFileSelectText_Spanish_FileOptions[];
extern const u16 sFileSelectText_Spanish_CopyPrompt[];
extern const u16 sFileSelectText_Spanish_CopyWarning[];
extern const u16 sFileSelectText_Spanish_EraseWarning[];
extern const u16 sFileSelectText_Spanish_SaveDataACorrupt_Backup[];
extern const u16 sFileSelectText_Spanish_SaveDataBCorrupt_Backup[];
extern const u16 sFileSelectText_Spanish_SaveDataCCorrupt_Backup[];
extern const u16 sFileSelectText_Spanish_SaveDataACorrupt_Erase[];
extern const u16 sFileSelectText_Spanish_SaveDataBCorrupt_Erase[];
extern const u16 sFileSelectText_Spanish_SaveDataCCorrupt_Erase[];

extern const u16 sMiscText_Spanish_PressStart[];
extern const u16 sMiscText_Spanish_SelectLanguage[];
extern const u16 sMiscText_Spanish_TryAgain[];
extern const u16 sMiscText_Spanish_YesReturnToGame[];
extern const u16 sMiscText_Spanish_NoGoToTitle[];
extern const u16 sMiscText_Spanish_ClearTime[];
extern const u16 sMiscText_Spanish_ItemCollectionRate[];
extern const u16 sMiscText_Spanish_SeeYouNextMission[];
extern const u16 sMiscText_Spanish_OperationComplete[];
extern const u16 sMiscText_Spanish_EraseDataLine1[];
extern const u16 sMiscText_Spanish_EraseDataLine2[];
extern const u16 sMiscText_Spanish_EraseDataConfirmLine1[];
extern const u16 sMiscText_Spanish_EraseDataConfirmLine2[];
extern const u16 sMiscText_Spanish_ContinueStartOver[];

extern const u16 sFileSelectEmptyFileText[];
extern const u16 sFileSelectSectorAbbreviationText_Unused[];

extern const u32 sFileSelectBgGfx[4171];
extern const u32 sFileSelectBgTilemap[368];
extern const u16 sFileSelectBgPal[16 * PAL_ROW];

#endif /* FILE_SELECT_DATA_H */
