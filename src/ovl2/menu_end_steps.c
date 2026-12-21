#include "common.h"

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
