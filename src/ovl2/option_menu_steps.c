#include "common.h"

extern int func_800DBAEC(u8 *);
extern int func_800DBC94(u8 *);
extern int func_800DBFC4(u8 *);

int (*optionMenuSteps[3])(u8 *) = {
    func_800DBAEC, func_800DBC94, func_800DBFC4
};
