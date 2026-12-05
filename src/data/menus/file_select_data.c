#include "data/menus/file_select_data.h"
#include "macros.h"
#include "constants/text.h"

const u16 sFileSelectText_Japanese_MenuOptions[] = INCTEXT("SAMUS DATA\n\n\n\nSOUND\nEXIT");
const u16 sFileSelectText_Japanese_FileOptions[] = INCTEXT("ゲームスタート\nデータコピー\nデータ消去");
const u16 sFileSelectText_Japanese_CopyPrompt[] = INCTEXT("コピー先を\n選択してください");
const u16 sFileSelectText_Japanese_CopyWarning[] = INCTEXT("コピー先にデータがありますが\nよろしいですか？\nはい　　　いいえ");
const u16 sFileSelectText_Japanese_EraseWarning[] = INCTEXT("このデータを\n消去しますか？\nはい　　　いいえ");
const u16 sFileSelectText_Japanese_SaveDataACorrupt_Backup[] = INCTEXT("Aのセーブデータが壊れました。\n少し前のセーブデータに戻します。");
const u16 sFileSelectText_Japanese_SaveDataBCorrupt_Backup[] = INCTEXT("Bのセーブデータが壊れました。\n少し前のセーブデータに戻します。");
const u16 sFileSelectText_Japanese_SaveDataCCorrupt_Backup[] = INCTEXT("Cのセーブデータが壊れました。\n少し前のセーブデータに戻します。");
const u16 sFileSelectText_Japanese_SaveDataACorrupt_Erase[] = INCTEXT("Aのセーブデータが完全に壊れました。\nセーブデータを消去します。");
const u16 sFileSelectText_Japanese_SaveDataBCorrupt_Erase[] = INCTEXT("Bのセーブデータが完全に壊れました。\nセーブデータを消去します。");
const u16 sFileSelectText_Japanese_SaveDataCCorrupt_Erase[] = INCTEXT("Cのセーブデータが完全に壊れました。\nセーブデータを消去します。");

const u16 sMiscText_Japanese_PressStart[] = INCTEXT_("PRESS START");
const u16 sMiscText_Japanese_SelectLanguage[] = INCTEXT_("言語選択");
const u16 sMiscText_Japanese_TryAgain[] = INCTEXT_("TRY AGAIN？");
const u16 sMiscText_Japanese_YesReturnToGame[] = INCTEXT_("YES (RETURN TO GAME)");
const u16 sMiscText_Japanese_NoGoToTitle[] = INCTEXT_("NO (GO TO TITLE)");
const u16 sMiscText_Japanese_ClearTime[] = INCTEXT_("CLEAR TIME");
const u16 sMiscText_Japanese_ItemCollectionRate[] = INCTEXT_("YOUR RATE FOR COLLECTING ITEMS IS ？？%");
const u16 sMiscText_Japanese_SeeYouNextMission[] = INCTEXT_("See you next mission");
const u16 sMiscText_Japanese_OperationComplete[] = INCTEXT_("The operation was completed succesfully");
const u16 sMiscText_Japanese_EraseDataLine1[] = INCTEXT_("すべての「サムスデータ」をけし");
const u16 sMiscText_Japanese_EraseDataLine2[] = INCTEXT_("しょきのじょうたいにもどしますか？");
const u16 sMiscText_Japanese_EraseDataConfirmLine1[] = INCTEXT_("ほんとうに　すべての「サムスデータ」を");
const u16 sMiscText_Japanese_EraseDataConfirmLine2[] = INCTEXT_("けしてもよろしいですか？");
const u16 sMiscText_Japanese_ContinueStartOver[] = INCTEXT_("つづきから\nはじめから");
static const u16 sMiscText_Japanese_End = CHAR_TERMINATOR;

const u16 sFileSelectText_English_MenuOptions[] = INCTEXT("SAMUS DATA \n\n\n\nSOUND\nEXIT");
const u16 sFileSelectText_English_FileOptions[] = INCTEXT("START\nCOPY DATA\nERASE DATA");
const u16 sFileSelectText_English_CopyPrompt[] = INCTEXT("Where do you want\nto copy it to？");
const u16 sFileSelectText_English_CopyWarning[] = INCTEXT("Existing file will\nbe erased. OK？\nYes　　　No");
const u16 sFileSelectText_English_EraseWarning[] = INCTEXT("Erase this data？\n\nYes　　　No");
const u16 sFileSelectText_English_SaveDataACorrupt_Backup[] = INCTEXT("Save Data A is\ncorrupt. Using\nprevious data.");
const u16 sFileSelectText_English_SaveDataBCorrupt_Backup[] = INCTEXT("Save Data B is\ncorrupt. Using\nprevious data.");
const u16 sFileSelectText_English_SaveDataCCorrupt_Backup[] = INCTEXT("Save Data C is\ncorrupt. Using\nprevious data.");
const u16 sFileSelectText_English_SaveDataACorrupt_Erase[] = INCTEXT("The save data in\nfile A is corrupt.\nErasing data.");
const u16 sFileSelectText_English_SaveDataBCorrupt_Erase[] = INCTEXT("The save data in\nfile B is corrupt.\nErasing data.");
const u16 sFileSelectText_English_SaveDataCCorrupt_Erase[] = INCTEXT("The save data in\nfile C is corrupt.\nErasing data.");

const u16 sMiscText_English_PressStart[] = INCTEXT_("PRESS START");
const u16 sMiscText_English_SelectLanguage[] = INCTEXT_("SELECT LANGUAGE");
const u16 sMiscText_English_TryAgain[] = INCTEXT_("TRY AGAIN？");
const u16 sMiscText_English_YesReturnToGame[] = INCTEXT_("YES (RETURN TO GAME)");
const u16 sMiscText_English_NoGoToTitle[] = INCTEXT_("NO (GO TO TITLE)");
const u16 sMiscText_English_ClearTime[] = INCTEXT_("CLEAR TIME");
const u16 sMiscText_English_ItemCollectionRate[] = INCTEXT_("YOUR RATE FOR COLLECTING ITEMS IS ？？%");
const u16 sMiscText_English_SeeYouNextMission[] = INCTEXT_("See you next mission.");
const u16 sMiscText_English_OperationComplete[] = INCTEXT_("Operation complete.");
const u16 sMiscText_English_EraseDataLine1[] = INCTEXT_("Do you want to");
const u16 sMiscText_English_EraseDataLine2[] = INCTEXT_("erase all saved data？");
const u16 sMiscText_English_EraseDataConfirmLine1[] = INCTEXT_("Are you sure you want");
const u16 sMiscText_English_EraseDataConfirmLine2[] = INCTEXT_("to erase all saved data？");
const u16 sMiscText_English_ContinueStartOver[] = INCTEXT_("Continue\nStart Over");
static const u16 sMiscText_English_End = CHAR_TERMINATOR;

const u16 sFileSelectText_German_MenuOptions[] = INCTEXT("SAMUS' DATEN \n\n\n\nSOUND\nZURÜCK");
const u16 sFileSelectText_German_FileOptions[] = INCTEXT("START\nKOPIEREN\nLÖSCHEN");
const u16 sFileSelectText_German_CopyPrompt[] = INCTEXT("Diese Datei\nwohin kopieren？");
const u16 sFileSelectText_German_CopyWarning[] = INCTEXT("Bestehende Datei\nüberschreiben？\nJa 　　　Nein");
const u16 sFileSelectText_German_EraseWarning[] = INCTEXT("Diese Datei\nlöschen？\nJa 　　　Nein");
const u16 sFileSelectText_German_SaveDataACorrupt_Backup[] = INCTEXT("Datei A fehler-\nhaft. Vorherige\nDaten verwendet.");
const u16 sFileSelectText_German_SaveDataBCorrupt_Backup[] = INCTEXT("Datei B fehler-\nhaft. Vorherige\nDaten verwendet.");
const u16 sFileSelectText_German_SaveDataCCorrupt_Backup[] = INCTEXT("Datei C fehler-\nhaft. Vorherige\nDaten verwendet.");
const u16 sFileSelectText_German_SaveDataACorrupt_Erase[] = INCTEXT("Datei A ist be-\nschädigt. Datei\nwird gelöscht.");
const u16 sFileSelectText_German_SaveDataBCorrupt_Erase[] = INCTEXT("Datei B ist be-\nschädigt. Datei\nwird gelöscht.");
const u16 sFileSelectText_German_SaveDataCCorrupt_Erase[] = INCTEXT("Datei C ist be-\nschädigt. Datei\nwird gelöscht.");

const u16 sMiscText_German_PressStart[] = INCTEXT_("DRÜCKE START!");
const u16 sMiscText_German_SelectLanguage[] = INCTEXT_("SPRACHE AUSWÄHLEN");
const u16 sMiscText_German_TryAgain[] = INCTEXT_("ERNEUTER VERSUCH？");
const u16 sMiscText_German_YesReturnToGame[] = INCTEXT_("JA (ZURÜCK ZUM SPIEL)");
const u16 sMiscText_German_NoGoToTitle[] = INCTEXT_("NEIN (ZURÜCK ZUM TITEL)");
const u16 sMiscText_German_ClearTime[] = INCTEXT_("BENÖTIGTE ZEIT:");
const u16 sMiscText_German_ItemCollectionRate[] = INCTEXT_("GEFUNDENE ITEMS: ？？%");
const u16 sMiscText_German_SeeYouNextMission[] = INCTEXT_("Bis zur nächsten Mission!");
const u16 sMiscText_German_OperationComplete[] = INCTEXT_("Operation abgeschlossen.");
const u16 sMiscText_German_EraseDataLine1[] = INCTEXT_("Alle gespeicherten");
const u16 sMiscText_German_EraseDataLine2[] = INCTEXT_("Daten löschen？");
const u16 sMiscText_German_EraseDataConfirmLine1[] = INCTEXT_("Wirklich alle gespeicher-");
const u16 sMiscText_German_EraseDataConfirmLine2[] = INCTEXT_("ten Daten löschen？");
const u16 sMiscText_German_ContinueStartOver[] = INCTEXT_("Spiel fortsetzen\nNeues Spiel");
static const u16 sMiscText_German_End = CHAR_TERMINATOR;

const u16 sFileSelectText_French_MenuOptions[] = INCTEXT("DONNEES DE SAMUS \n\n\n\nSON\nQUITTER");
const u16 sFileSelectText_French_FileOptions[] = INCTEXT("JOUER\nCOPIER\nEFFACER");
const u16 sFileSelectText_French_CopyPrompt[] = INCTEXT("Où voulez-vous\ncopier le fichier？");
const u16 sFileSelectText_French_CopyWarning[] = INCTEXT("Ecraser le fichier\nexistant？\nOui　　　Non");
const u16 sFileSelectText_French_EraseWarning[] = INCTEXT("Effacer ces\ndonnées？\nOui　　　Non");
const u16 sFileSelectText_French_SaveDataACorrupt_Backup[] = INCTEXT("Fichier A corrompu.\nUtilisation du\nfichier précédent.");
const u16 sFileSelectText_French_SaveDataBCorrupt_Backup[] = INCTEXT("Fichier B corrompu.\nUtilisation du\nfichier précédent.");
const u16 sFileSelectText_French_SaveDataCCorrupt_Backup[] = INCTEXT("Fichier C corrompu.\nUtilisation du\nfichier précédent.");
const u16 sFileSelectText_French_SaveDataACorrupt_Erase[] = INCTEXT("Données du fichier\nA corrompues.\nEff. en cours.");
const u16 sFileSelectText_French_SaveDataBCorrupt_Erase[] = INCTEXT("Données du fichier\nB corrompues.\nEff. en cours.");
const u16 sFileSelectText_French_SaveDataCCorrupt_Erase[] = INCTEXT("Données du fichier\nC corrompues.\nEff. en cours.");

const u16 sMiscText_French_PressStart[] = INCTEXT_("APPUYEZ SUR START");
const u16 sMiscText_French_SelectLanguage[] = INCTEXT_("SELECTIONNEZ LA LANGUE");
const u16 sMiscText_French_TryAgain[] = INCTEXT_("RECOMMENCER LA PARTIE？");
const u16 sMiscText_French_YesReturnToGame[] = INCTEXT_("OUI (POUR REJOUER)");
const u16 sMiscText_French_NoGoToTitle[] = INCTEXT_("NON (POUR QUITTER LE JEU)");
const u16 sMiscText_French_ClearTime[] = INCTEXT_("DUREE DE LA MISSION");
const u16 sMiscText_French_ItemCollectionRate[] = INCTEXT_("TAUX D'OBJETS COLLECTES:？？%");
const u16 sMiscText_French_SeeYouNextMission[] = INCTEXT_("A bientôt!");
const u16 sMiscText_French_OperationComplete[] = INCTEXT_("Mission accomplie.");
const u16 sMiscText_French_EraseDataLine1[] = INCTEXT_("Effacer toutes les");
const u16 sMiscText_French_EraseDataLine2[] = INCTEXT_("données sauvegardées？");
const u16 sMiscText_French_EraseDataConfirmLine1[] = INCTEXT_("Etes-vous sûr de ");
const u16 sMiscText_French_EraseDataConfirmLine2[] = INCTEXT_("vouloir tout effacer？");
const u16 sMiscText_French_ContinueStartOver[] = INCTEXT_("Continuer\nRecommencer");
static const u16 sMiscText_French_End = CHAR_TERMINATOR;

const u16 sFileSelectText_Italian_MenuOptions[] = INCTEXT("DATI DI SAMUS \n\n\n\nAUDIO\nESCI");
const u16 sFileSelectText_Italian_FileOptions[] = INCTEXT("INIZIA\nCOPIA DATI\nCANC. DATI");
const u16 sFileSelectText_Italian_CopyPrompt[] = INCTEXT("Dove vuoi copiare\nquesti dati？");
const u16 sFileSelectText_Italian_CopyWarning[] = INCTEXT("Il file verrà\nsovrascritto. OK？\nSì　　　No");
const u16 sFileSelectText_Italian_EraseWarning[] = INCTEXT("Cancellare i dati？\n\nSì　　　No");
const u16 sFileSelectText_Italian_SaveDataACorrupt_Backup[] = INCTEXT("Dati salvati A sono\ncorrotti. In uso\ndati precedenti.");
const u16 sFileSelectText_Italian_SaveDataBCorrupt_Backup[] = INCTEXT("Dati salvati B sono\ncorrotti. In uso\ndati precedenti.");
const u16 sFileSelectText_Italian_SaveDataCCorrupt_Backup[] = INCTEXT("Dati salvati C sono\ncorrotti. In uso\ndati precedenti.");
const u16 sFileSelectText_Italian_SaveDataACorrupt_Erase[] = INCTEXT("Dati salvati nel\nfile A corrotti.\nCanc. in corso.");
const u16 sFileSelectText_Italian_SaveDataBCorrupt_Erase[] = INCTEXT("Dati salvati nel\nfile B corrotti.\nCanc. in corso.");
const u16 sFileSelectText_Italian_SaveDataCCorrupt_Erase[] = INCTEXT("Dati salvati nel\nfile C corrotti.\nCanc. in corso.");

const u16 sMiscText_Italian_PressStart[] = INCTEXT_("PREMI START");
const u16 sMiscText_Italian_SelectLanguage[] = INCTEXT_("SELEZIONA LINGUA");
const u16 sMiscText_Italian_TryAgain[] = INCTEXT_("RIPROVARE？");
const u16 sMiscText_Italian_YesReturnToGame[] = INCTEXT_("SÌ (RITORNA AL GIOCO)");
const u16 sMiscText_Italian_NoGoToTitle[] = INCTEXT_("NO (VAI A SCHERMO TITOLO )");
const u16 sMiscText_Italian_ClearTime[] = INCTEXT_("TEMPO COMPLETAMENTO");
const u16 sMiscText_Italian_ItemCollectionRate[] = INCTEXT_("PERCENTUALE STRUMENTI RACCOLTI: ？？%");
const u16 sMiscText_Italian_SeeYouNextMission[] = INCTEXT_("Alla prossima missione.");
const u16 sMiscText_Italian_OperationComplete[] = INCTEXT_("Operazione completata.");
const u16 sMiscText_Italian_EraseDataLine1[] = INCTEXT_("Vuoi cancellare");
const u16 sMiscText_Italian_EraseDataLine2[] = INCTEXT_("tutti i dati salvati？");
const u16 sMiscText_Italian_EraseDataConfirmLine1[] = INCTEXT_("Saranno cancellati tutti");
const u16 sMiscText_Italian_EraseDataConfirmLine2[] = INCTEXT_("i dati. Procedere？");
const u16 sMiscText_Italian_ContinueStartOver[] = INCTEXT_("Prosegui\nRicomincia");
static const u16 sMiscText_Italian_End = CHAR_TERMINATOR;

const u16 sFileSelectText_Spanish_MenuOptions[] = INCTEXT("DATOS DE SAMUS\n\n\n\nSONIDO\nSALIR");
const u16 sFileSelectText_Spanish_FileOptions[] = INCTEXT("JUGAR\nCOPIAR\nBORRAR");
const u16 sFileSelectText_Spanish_CopyPrompt[] = INCTEXT("¿Dónde copiar\nlos datos？");
const u16 sFileSelectText_Spanish_CopyWarning[] = INCTEXT("¿Sobrescribir los\ndatos existentes？\nSí　　　No");
const u16 sFileSelectText_Spanish_EraseWarning[] = INCTEXT("¿Borrar los datos？\n\nSí　　　No");
const u16 sFileSelectText_Spanish_SaveDataACorrupt_Backup[] = INCTEXT("Archivo A dañado.\nUsando datos\nanteriores...");
const u16 sFileSelectText_Spanish_SaveDataBCorrupt_Backup[] = INCTEXT("Archivo B dañado.\nUsando datos\nanteriores...");
const u16 sFileSelectText_Spanish_SaveDataCCorrupt_Backup[] = INCTEXT("Archivo C dañado.\nUsando datos\nanteriores...");
const u16 sFileSelectText_Spanish_SaveDataACorrupt_Erase[] = INCTEXT("Datos de archivo A\ndañados.\nBorrando datos...");
const u16 sFileSelectText_Spanish_SaveDataBCorrupt_Erase[] = INCTEXT("Datos de archivo B\ndañados.\nBorrando datos...");
const u16 sFileSelectText_Spanish_SaveDataCCorrupt_Erase[] = INCTEXT("Datos de archivo C\ndañados.\nBorrando datos...\n");

const u16 sMiscText_Spanish_PressStart[] = INCTEXT_("PULSA START");
const u16 sMiscText_Spanish_SelectLanguage[] = INCTEXT_("ELIGE IDIOMA");
const u16 sMiscText_Spanish_TryAgain[] = INCTEXT_("¿INTENTAR DE NUEVO？");
const u16 sMiscText_Spanish_YesReturnToGame[] = INCTEXT_("SÍ (CONTINUAR)");
const u16 sMiscText_Spanish_NoGoToTitle[] = INCTEXT_("NO (SALIR)");
const u16 sMiscText_Spanish_ClearTime[] = INCTEXT_("TIEMPO INVERTIDO");
const u16 sMiscText_Spanish_ItemCollectionRate[] = INCTEXT_("PORCENTAJE DE OBJETOS: ？？%");
const u16 sMiscText_Spanish_SeeYouNextMission[] = INCTEXT_("Hasta la próxima misión.");
const u16 sMiscText_Spanish_OperationComplete[] = INCTEXT_("Misión cumplida.");
const u16 sMiscText_Spanish_EraseDataLine1[] = INCTEXT_("¿Quieres borrar todos");
const u16 sMiscText_Spanish_EraseDataLine2[] = INCTEXT_("los datos guardados？");
const u16 sMiscText_Spanish_EraseDataConfirmLine1[] = INCTEXT_("¿Seguro que quieres");
const u16 sMiscText_Spanish_EraseDataConfirmLine2[] = INCTEXT_("borrar todos los datos？");
const u16 sMiscText_Spanish_ContinueStartOver[] = INCTEXT_("Continuar\nEmpezar");
static const u16 sMiscText_Spanish_End = CHAR_TERMINATOR;


static const u8 sBlob_742f66_7478a0[] = INCBIN_U8("data/Blob_742f66_7478a0.bin");
