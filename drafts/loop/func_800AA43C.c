/* claude-sonnet-5-5, round 1 of 4: size differs: retail 336, built 352 (68 word(s) differ word by word) */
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

extern unsigned char D_800CA350[0x100];
extern unsigned char D_800CA458[];
extern volatile unsigned int *D_800BBA78;
extern volatile unsigned int *D_800BBA88;
extern volatile unsigned int *D_800BBA6C;
extern volatile int D_800BBA90;
extern int D_800BBA8C;
extern int D_800BBA9C;
extern void *func_800AAD20(void *, int, int);
extern int func_800AA840(int);

int func_800AA43C(int mode)
{
    D_800BBA9C = SetIntrMask(0);
    D_800BBA90 = 0;
    D_800BBA8C = D_800BBA90;
    switch (mode & 7) {
    case 0:
    case 5:
        *D_800BBA78 = 0x401;
        *D_800BBA88 |= 0x800;
        *D_800BBA6C = 0;
        func_800AAD20(D_800CA350, 0, 0x100);
        func_800AAD20(D_800CA458, 0, 0x1800);
        break;
    case 1:
    case 3:
        *D_800BBA78 = 0x401;
        *D_800BBA88 |= 0x800;
        *D_800BBA6C = 0x2000000;
        *D_800BBA6C = 0x1000000;
        break;
    }
    SetIntrMask(D_800BBA9C);
    if ((mode & 7) == 0) {
        func_800AA840(mode);
    }
    return 0;
}
