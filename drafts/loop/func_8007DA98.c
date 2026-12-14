/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 48, built 52 (8 word(s) differ word by word) */
#include "common.h"

extern int func_80027410(int);
extern void func_8007DA1C(void);
extern int D_800BD0B0;

void func_8007DA98(void)
{
    D_800BD0B0 = func_80027410(0x1C248);
    func_8007DA1C();
}
