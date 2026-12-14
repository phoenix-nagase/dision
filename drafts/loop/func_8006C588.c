/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 44, built 48 (8 word(s) differ word by word) */
#include "common.h"

extern int func_80027410(int);
extern void func_8006C530(void);
extern int D_800BD080;

void func_8006C588(void)
{
    D_800BD080 = func_80027410(0x3564);
    func_8006C530();
}
