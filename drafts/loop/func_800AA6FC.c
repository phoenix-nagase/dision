/* claude-sonnet-5-5, round 1 of 4: size differs: retail 324, built 320 (65 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

extern int D_800BBAA4;
extern int D_800BBAA0;
extern volatile unsigned int *D_800BBA78;
extern volatile unsigned int *D_800BBA88;
extern volatile unsigned int *D_800BBA70;
extern volatile unsigned int *D_800BBA6C;
extern int D_800BBA8C;
extern int D_800BBA90;
extern int D_800BBA9C;
extern char gpuTimeoutFormat[];
extern int printf(const char *, ...);
extern int SetIntrMask(int);

int func_800AA6FC(void)
{
    int c;
    int *p;

    if (D_800BBAA0 < VSync(-1) || (c = D_800BBAA4++, c > 0xF0000)) {
        printf(gpuTimeoutFormat, (D_800BBA8C - D_800BBA90) & 0x3F, *D_800BBA6C, *D_800BBA78, *D_800BBA70);
        D_800BBA9C = SetIntrMask(0);
        D_800BBA90 = 0;
        D_800BBA8C = D_800BBA90;
        *D_800BBA78 = 0x401;
        *D_800BBA88 |= 0x800;
        *D_800BBA6C = 0x2000000;
        *D_800BBA6C = 0x1000000;
        SetIntrMask(D_800BBA9C);
        return -1;
    }
    return 0;
}
