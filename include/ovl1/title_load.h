#ifndef OVL1_TITLE_LOAD_H
#define OVL1_TITLE_LOAD_H

#include "common.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"
#include "psyq/string.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

const char *saveDifficultyNames[];
const char *saveMissionNames[];
const char *saveControlNames[];
extern const char missionLabel59[], missionLabel58[], missionLabel57[];
extern const char missionLabel56[], missionLabel55[], missionLabel54[];
extern const char missionLabel53[], missionLabel52[], missionLabel51[];
extern const char missionLabel50[], missionLabel48[], missionLabel47[];
extern const char missionLabel46[], missionLabel45[], missionLabel44[];
extern const char missionLabel43[], missionLabel42[], missionLabel41[];
extern const char missionLabel40[], missionLabel39[], missionLabel38[];
extern const char missionLabel37[], missionLabel36[], missionLabel35[];
extern const char missionLabel34[], missionLabel33[], missionLabel32[];
extern const char missionLabel31[], missionLabel30[], missionLabel29[];
extern const char missionLabel28[], missionLabel27[], missionLabel26[];
extern const char missionLabel25[], missionLabel24[], missionLabel23[];
extern const char missionLabel22[], missionLabel21[], missionLabel20[];
extern const char missionLabel19[], missionLabel18[], missionLabel17[];
extern const char missionLabel16[], missionLabel15[], missionLabel14[];
extern const char missionLabel13[], missionLabel12[], missionLabel11[];
extern const char missionLabel10[], missionLabel9[], missionLabel8[];
extern const char missionLabel7[], missionLabel6[], missionLabel5[];
extern const char missionLabel4[], missionLabel3[], missionLabel2[];
extern const char missionLabel1[], missionLabel0[], unitLabel5[];
extern const char unitLabel4[], unitLabel3[], unitLabel2[];
extern const char unitLabel1[], unitLabel0[];

void beginLoadCardScanWait(void);
void waitForLoadCardStatuses(void);
void checkForLoadCards(void);
void updateNoLoadCardPrompt(void);
void beginLoadPortSelection(void);
void selectLoadCardPort(void);
void checkLoadCardError(void);
void updateLoadCardErrorPrompt(void);
void checkLoadCardFormat(void);
void updateUnformattedCardPrompt(void);
void checkForMissingSaveFile(void);
void updateMissingSaveFilePrompt(void);
void beginAccountListRead(void);
void updateAccountListIndexRead(void);
void updateAccountListRead(void);
void updateAccountListReadError(void);
void beginAccountSelection(void);
void updateAccountSelection(void);
void beginSelectedAccountLoad(void);
void applySelectedAccount(void);
void updateSelectedAccountSaveReads(void);
void waitForSaveReadErrorExit(void);
void initFileSelection(void);
void updateFileSelection(void);
void initNewFileDifficulty(void);
void updateNewFileDifficulty(void);
void initFileDiscCheck(void);
void checkFileStageDisc(void);
void waitForFileDiscLidOpen(void);
void retryFileDiscCheck(void);
void initSecondaryMenu(void);
void dispatchSecondaryMenuPage(void);

#endif
