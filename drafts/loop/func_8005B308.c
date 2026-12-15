/* claude-sonnet-5-5, round 3 of 6: 14 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct { int f0; int f4; int f8; int fc; unsigned char b10, b11, b12; char p[3]; int f14; } GB;
typedef struct { int f0; int f4; int f8; char p[0x40]; short w4C; short h4E; int f50; int f54; int f58; } GC;
typedef struct { short a; short b; int c; } GE;
typedef struct { int f0; int f4; } GD;
GB *D_800BCE48;
GC *D_800BD050;
extern GE *D_800BCD94;
GD *D_800BCDA0;
extern RECT D_800BCDAC;

int func_8005B308(void)
{
    RECT r1;
    RECT r2;
    unsigned char *q = (unsigned char *)D_800BCE60;

    if (D_800BCE60->f4 == 0) {
        return 0;
    }
    D_800BCE60->f0 |= 0x10000000;
    D_800BCE48->b10 = 0;
    D_800BCE48->f14 = 0;
    D_800BCE48->f4 = 1;
    D_800BCE48->b11 = 0;
    D_800BCE48->b12 = 0;
    D_800BCE48->f0 |= 9;
    D_800BD050 = func_80027410(100);
    D_800BD050->f4 = (int)func_80027410(0x2000);
    D_800BD050->f8 = (int)func_80027410(0x2000);
    D_800BD050->f0 = 0;
    D_800BD050->w4C = 0x140;
    D_800BD050->h4E = 0x1E0;
    D_800BD050->f50 = D_800BCD94[((unsigned char *)D_800BCE60)[0x3A8]].a;
    D_800BD050->f54 = 0;
    r1 = D_800BCDAC;
    D_800BD050->f58 = (int)func_80027410(0x2800);
    StoreImage(&r1, (u_long *)D_800BD050->f58);
    r2.x = 0;
    r2.y = 0;
    r2.w = 0x140;
    r2.h = 0x1E0;
    ClearImage(&r2, 0, 0, 0);
    DrawSync(0);
    if (((unsigned char *)D_800BCE60)[0x39C] & ((unsigned char *)D_800BCE60)[0x3A7]) {
        D_800BCDA0->f4 = D_800BCD94[((unsigned char *)D_800BCE60)[0x3A8]].b == 1;
    } else {
        D_800BCDA0->f4 = 0;
    }
    if (D_800BCDA0->f4 != 0) {
        func_8002CC44(10, 0, 0);
    }
    return 0x4000000;
}
