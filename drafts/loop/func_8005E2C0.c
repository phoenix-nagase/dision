/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 92, built 100 (19 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int *D_800BD060;
extern int func_80027410(int);
extern void func_8005E10C(int);

void func_8005E2C0(void)
{
    int i;

    D_800BD060 = (int *)func_80027410(8);
    for (i = 0; i < 2; i++) {
        int t = func_80027410(0x424);
        D_800BD060[i] = t;
        func_8005E10C(t);
    }
}
