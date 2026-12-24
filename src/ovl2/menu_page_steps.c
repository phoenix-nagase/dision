#include "common.h"
#include "ovl2/menu_banks.h"

extern void beginSaveMenuPrompt(void);
extern void updateSaveMenuPrompt(void);
extern void beginSaveCardScanWait(void);
extern void waitForSaveCardStatuses(void);
extern void beginSaveNoCardPrompt(void);
extern void updateSaveNoCardPrompt(void);
extern void beginSavePortSelection(void);
extern int updateMenuPage3(void);
extern void checkSelectedCardAvailability(void);
extern void updateSelectedCardUnavailablePrompt(void);
extern void beginSelectedCardWait(void);
extern void waitForSelectedCardStatus(void);
extern void checkSelectedCardError(void);
extern int handleSelectedCardErrorInput(void);
extern void checkCardFormatRequired(void);
extern void transitionToCardFormatPrompt(void);
extern int updateCardFormatPrompt(void);
extern int formatSelectedCard(void);
extern void createSaveFileBeforeAccountSelection(void);
extern int writeSaveHeaderBeforeAccountSelection(void);
extern void writeEmptyAccountIndex(void);
extern int handleCardFormatSetupErrorInput(void);
extern void checkSaveFileBeforeAccountRead(void);
extern void readMenuAccountIndex(void);
extern void readOccupiedMenuAccounts(void);
extern void selectMatchingMenuAccount(void);
extern void prepareMatchingMenuAccount(void);
extern void readMenuAccountSaveSlots(void);
extern int handleSaveReadErrorInput(void);
extern void showNewAccountPrompt(void);
extern int updateNewAccountPrompt(void);
extern void checkSaveFileBeforeAccountSelection(void);
extern int checkSaveFileSpace(void);
extern int handleInsufficientSpaceInput(void);
extern int handleSaveFileSetupErrorInput(void);
extern void showAccountSlotMenu(void);
extern int updateAccountSlotMenu(void);
extern void checkAccountSlotForOverwrite(void);
extern int handleAccountOverwriteInput(void);
extern void checkSaveFileBeforeAccountWrite(void);
extern int createSaveFileForAccountWrite(void);
extern int writeSaveHeaderForAccountWrite(void);
extern void writeSelectedAccountIndex(void);
extern int writeMenuAccountRecord(void);
extern int handleAccountWriteErrorInput(void);
extern void func_800EA2E8(void);
extern int func_800EA3F4(void);
extern void func_800EA744(void);
extern int func_800EA8AC(void);
extern int updateMenuPage14(void);
extern void func_800EAF44(void);
extern void func_800EB064(void);
extern void func_800EB174(void);
extern int func_800EB280(void);

/* menuPageBanks selects the page, then DF8->f1 selects a step.
 * The dispatcher ignores results. Keep each callback's declared type. */
typedef void (*MenuStep)(void);
typedef int (*MenuResultStep)(void);

typedef struct {
    MenuStep step0;
    MenuResultStep step1;
} MenuStepPair;

MenuStep menuPage0Steps[2] = {beginSaveMenuPrompt, updateSaveMenuPrompt};

MenuStep menuPage1Steps[2] = {beginSaveCardScanWait, waitForSaveCardStatuses};

MenuStep menuPage2Steps[2] = {beginSaveNoCardPrompt, updateSaveNoCardPrompt};

MenuStepPair menuPage3Steps = {beginSavePortSelection, updateMenuPage3};

MenuStep menuPage4Steps[2] = {checkSelectedCardAvailability, updateSelectedCardUnavailablePrompt};

MenuStep menuPage5Steps[2] = {beginSelectedCardWait, waitForSelectedCardStatus};

MenuStepPair menuPage6Steps = {checkSelectedCardError, handleSelectedCardErrorInput};

struct {
    MenuStep step0;
    MenuStep step1;
    MenuResultStep step2;
    MenuResultStep step3;
    MenuStep step4;
    MenuResultStep step5;
    MenuStep step6;
    MenuResultStep step7;
} menuPage7Steps = {
    checkCardFormatRequired, transitionToCardFormatPrompt, updateCardFormatPrompt, formatSelectedCard,
    createSaveFileBeforeAccountSelection, writeSaveHeaderBeforeAccountSelection, writeEmptyAccountIndex, handleCardFormatSetupErrorInput
};

struct {
    MenuStep step0;
    MenuStep step1;
    MenuStep step2;
    MenuStep step3;
    MenuStep step4;
    MenuStep step5;
    MenuResultStep step6;
} menuPage8Steps = {
    checkSaveFileBeforeAccountRead, readMenuAccountIndex, readOccupiedMenuAccounts, selectMatchingMenuAccount,
    prepareMatchingMenuAccount, readMenuAccountSaveSlots, handleSaveReadErrorInput
};

MenuStepPair menuPage9Steps = {showNewAccountPrompt, updateNewAccountPrompt};

struct {
    MenuStep step0;
    MenuResultStep step1;
    MenuResultStep step2;
    MenuStep step3;
    MenuResultStep step4;
    MenuStep step5;
    MenuResultStep step6;
} menuPage10Steps = {
    checkSaveFileBeforeAccountSelection, checkSaveFileSpace, handleInsufficientSpaceInput, createSaveFileBeforeAccountSelection,
    writeSaveHeaderBeforeAccountSelection, writeEmptyAccountIndex, handleSaveFileSetupErrorInput
};

MenuStepPair menuPage11Steps = {showAccountSlotMenu, updateAccountSlotMenu};

struct {
    MenuStep step0;
    MenuResultStep step1;
    MenuStep step2;
    MenuResultStep step3;
    MenuResultStep step4;
    MenuStep step5;
    MenuResultStep step6;
    MenuResultStep step7;
} menuPage12Steps = {
    checkAccountSlotForOverwrite, handleAccountOverwriteInput, checkSaveFileBeforeAccountWrite, createSaveFileForAccountWrite,
    writeSaveHeaderForAccountWrite, writeSelectedAccountIndex, writeMenuAccountRecord, handleAccountWriteErrorInput
};

MenuStepPair menuPage13Steps = {func_800EA2E8, func_800EA3F4};

struct {
    MenuStep step0;
    MenuResultStep step1;
    MenuResultStep step2;
} menuPage14Steps = {func_800EA744, func_800EA8AC, updateMenuPage14};

struct {
    MenuStep step0;
    MenuStep step1;
    MenuStep step2;
    MenuResultStep step3;
} menuPage15Steps = {
    func_800EAF44, func_800EB064, func_800EB174, func_800EB280
};

extern void func_800EB388(void);
extern void func_800EB42C(void);
extern void func_800EB4F4(void);
extern void func_800EB57C(void);
extern int checkStageDisc(void);
extern int func_800EB944(void);
extern int func_800EB98C(void);

/* Pages 16 through 18 of the dispatch table at 0x8010B30C. */
void (*menuPage16Steps[2])(void) = {func_800EB388, func_800EB42C};
void (*menuPage17Steps[2])(void) = {func_800EB4F4, func_800EB57C};
int (*stageDiscSteps[3])(void) = {checkStageDisc, func_800EB944, func_800EB98C};

/* The entries point at objects. Page banks have different lengths and
 * some contain both void and integer-returning steps. */
const void *menuPageBanks[19] = {
    &menuPage0Steps,  &menuPage1Steps,  &menuPage2Steps,  &menuPage3Steps,
    &menuPage4Steps,  &menuPage5Steps,  &menuPage6Steps,  &menuPage7Steps,
    &menuPage8Steps,  &menuPage9Steps,  &menuPage10Steps, &menuPage11Steps,
    &menuPage12Steps, &menuPage13Steps, &menuPage14Steps, &menuPage15Steps,
    &menuPage16Steps, &menuPage17Steps, &stageDiscSteps
};

extern void func_800EB9EC(void);
extern int func_800EBBD0(void);
extern void func_800EBC3C(void);
extern void func_800EBD48(void);

MenuBank6 menuBank6 = {
    {func_800EB9EC, func_800EBBD0, func_800EBC3C, func_800EBD48}
};
