/* claude-sonnet-5-5, round 3 of 6: 58 word(s) differ */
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

typedef struct { char p0; unsigned char f1; char p2[6]; int f8; int fC; } GE_t;
extern GE_t D_800BB964;
extern volatile int D_800BBA8C;
extern volatile int D_800BBA90;
extern int D_800BBA94;
extern volatile unsigned int *D_800BBA78;
extern volatile unsigned int *D_800BBA6C;
extern char D_800CA458[];
extern char D_800CA45C[];
extern char D_800CA460[];
extern char D_800CA464[];
extern int func_800AA6C8();
extern int func_800AA6FC();
extern int func_800AA1DC();

int func_800A9F2C(int (*func)(), unsigned long *param, int size, int cbdata)
{
    int i;
    unsigned long *src;
    func_800AA6C8();
    while (((D_800BBA8C + 1) & 0x3F) == D_800BBA90) {
        if (func_800AA6FC())
            return -1;
        func_800AA1DC();
    }
    D_800BBA94 = SetIntrMask(0);
    D_800BB964.f8 = 1;
    if (D_800BB964.f1 == 0 ||
        (D_800BBA8C == D_800BBA90 && (*D_800BBA78 & 0x1000000) == 0 &&
         D_800BB964.fC == 0)) {
        while ((*D_800BBA6C & 0x4000000) == 0)
            ;
        func(param, cbdata);
        SetIntrMask(D_800BBA94);
        return 0;
    }
    DMACallback(2, func_800AA1DC);
    if (size) {
        src = param;
        for (i = 0; i < size / 4; i++) {
            *(unsigned long *)(i * 4 + (D_800BBA8C * 0x60 + (int)D_800CA464)) = *src++;
        }
        *(int *)(D_800CA45C + D_800BBA8C * 0x60) = (int)(D_800CA464 + D_800BBA8C * 0x60);
    } else {
        *(int *)(D_800CA45C + D_800BBA8C * 0x60) = (int)param;
    }
    *(int *)(D_800CA460 + D_800BBA8C * 0x60) = cbdata;
    *(int *)(D_800CA458 + D_800BBA8C * 0x60) = (int)func;
    D_800BBA8C = (D_800BBA8C + 1) & 0x3F;
    SetIntrMask(D_800BBA94);
    func_800AA1DC();
    return (D_800BBA8C - D_800BBA90) & 0x3F;
}
