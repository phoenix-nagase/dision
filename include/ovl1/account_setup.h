#ifndef OVL1_ACCOUNT_SETUP_H
#define OVL1_ACCOUNT_SETUP_H

#include "common.h"
#include "psyq/string.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"
#include "ace3/offset_list.h"

extern char titleEasyLabel[];
extern char titleNormalLabel[];
extern char titleHardLabel[];
extern DisplayControl *displayControl;
extern char *menuPortStorage;

void beginIntroMenu(void);
void updateIntroMenu(void);
void beginIntroDiscCheck(void);
void updateIntroDiscCheck(void);
void beginAccountNameEntry(void);
void updateAccountNameEntry(void);
void beginAccountNameConfirmation(void);
void updateAccountNameConfirmation(void);
void beginDifficultyMenu(void);
void updateDifficultyMenu(void);
void beginSoundOptionsPrompt(void);
void updateSoundOptionsPrompt(void);
void beginSoundOptions(void);
void updateSoundOptions(void);
void beginScreenPositionAdjustment(void);
void updateScreenPositionAdjustment(void);
void beginScreenPositionPrompt(void);
void updateScreenPositionPrompt(void);
void beginAccountSavePrompt(void);
void updateAccountSavePrompt(void);

#endif
