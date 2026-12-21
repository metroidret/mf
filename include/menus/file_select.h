#ifndef FILE_SELECT_H
#define FILE_SELECT_H

#include "macros.h"

#include "constants/menus/file_select.h"

#include "structs/menus/file_select.h"

u32 FileSelectHandler(void);
void FileSelectInit(void);
void FileSelectVBlank(void);
void FileSelectInitVBlank(void);
u32 FileSelectInput(void);
u8 FileSelectSetupOam(FileSelectOamType type, s16 xPosition, s16 yPosition, u32 unused);
void FileSelectProcessSamusHead(struct FileSelectOam* pOam);
void FileSelectProcessFileOptionsCursor(struct FileSelectOam *pOam);
void FileSelectProcessFileCopyCursor(struct FileSelectOam *pOam);
void FileSelectProcessCopyOverExistingFileCursor(struct FileSelectOam* pOam);
void FileSelectProcessEraseFileCursor(struct FileSelectOam* pOam);
void FileSelectProcessAudioLogos(struct FileSelectOam* pOam);
void FileSelectProcessAudioSelect(struct FileSelectOam* pOam);
void FileSelectProcessFileOverlay(struct FileSelectOam* pOam);
void FileSelectProcessFileOverlayPart(struct FileSelectOam* pOam);
void FileSelectProcessDownwardArrow(struct FileSelectOam* pOam);
void FileSelectProcessFileActionPanel(struct FileSelectOam* pOam);
void FileSelectProcessCopyFilePanel(struct FileSelectOam* pOam);
void FileSelectProcessEraseFilePanel(struct FileSelectOam* pOam);
void FileSelectProcessContinueStartOverPanel(struct FileSelectOam* pOam);
void FileSelectProcessContinueStartOverCursor(struct FileSelectOam* pOam);
void FileSelectProcessOam_Empty(struct FileSelectOam* pOam);
void FileSelectDrawFileInfo(u8 file);
void FileSelectDrawText(FileSelectTextVramLocation location);
boolu32 FileSelectProcessCorruptedFile(void);
void FileSelectDrawFileCorruptedText(u8 file);
void FileSelectDrawCorruptionText(FileSelectTextVramLocation location);
void FileSelectDestroyOamOfType(FileSelectOamType type);
void FileSelectSetUpAreaNameOam(FileSelectOamType type, s16 xPosition, s16 yPosition, s16 area);
void FileSelectProcessOam(void);
void FileSelectDrawAllOam(void);
void FileSelectDrawOam(struct FileSelectOam* pOam);

#endif /* FILE_SELECT_H */
