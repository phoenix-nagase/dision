/* claude-sonnet-5-5, round 6 of 7: 8 word(s) differ, plus 2 relocated word(s) unchecked */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct { int state; int pad1[14]; short h[8]; int pad2; int a; int b; int pad3[2]; int cnt; } S50;
typedef struct { int pad0; int timer; char pad[0x98]; char flag; } S54;
typedef struct { int f0; int f1; int p[2]; int f4; int f5; } S48;
S50 *D_800BD050;
S54 *D_800BD054;
int *D_800BCDA0;
S48 *D_800BCE48;
extern int func_8005860C();
extern void func_80058800();
extern int func_8005889C(int);
extern int func_8005911C(int);
extern void func_80058864();
extern void func_80058888();

s32 func_800582F8(void)
{
    RECT r;
    RECT r2;
    int v;
    S48 *p;
    unsigned t;
    switch (D_800BD050->state) {
    case 0:
        v = func_80027478(0);
        func_8005860C(D_800BD050->a, D_800BD050->b, v, 0x47C0,
                      D_800BD050->h[0], D_800BD050->h[1], D_800BD050->h[2], D_800BD050->h[3],
                      D_800BD050->h[4], D_800BD050->h[5], D_800BD050->h[6], D_800BD050->h[7]);
        func_80058800();
        D_800BD050->state = 1;
        break;
    case 1:
        if (((int *)D_800BCE60)[1] == 0) {
            ((int *)D_800BCE60)[1] = 0;
            if (func_8005889C(1)) {
                D_800BD050->state = 2;
            } else {
                D_800BD050->cnt = D_800BD050->cnt - 1;
                if (D_800BD050->cnt <= 0)
                    D_800BD054->flag = 1;
                if (D_800BD054->flag) {
                    if (D_800BCDA0[1])
                        func_8002CC44(0xFF, 0, 0);
                    D_800BD050->state = 3;
                }
            }
        }
        D_800BD054->timer = D_800BD054->timer + 1;
        break;
    case 2:
        if (((int *)D_800BCE60)[0x4B] & 0x40)
            D_800BD054->flag = 1;
        if (func_8005911C(0)) {
            D_800BD050->state = 3;
            D_800BD054->timer = 0;
        }
        break;
    case 3:
        func_80058864();
        func_80058888();
        r.x = 0; r.y = 0; r.w = 0x140; r.h = 0x1E0;
        ClearImage(&r, 0, 0, 0);
        if (((int *)D_800BCE60)[1] == 0) {
            D_800BD050->state = 4;
        }
        return 0;
    case 4:
        r2.x = 0; r2.y = 0; r2.w = 0x140; r2.h = 0x1E0;
        ClearImage(&r2, 0, 0, 0);
        D_800BD050->state = 5;
        break;
    case 5:
        D_800BD050->state = 6;
        break;
    case 6:
        t = ((unsigned *)D_800BCE60)[0];
        p = D_800BCE48;
        ((unsigned *)D_800BCE60)[0] = t & 0xEFFFFFFF;
        p->f5 = 2;
        p->f1 = 0;
        p->f0 |= 5;
        D_800BD050->state = 7;
        break;
    case 7:
        D_800BD050->state = 8;
        break;
    case 8:
        D_800BD050->state = 9;
        break;
    case 9:
        return 1;
    }
    return 0;
}
