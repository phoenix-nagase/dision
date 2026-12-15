/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: size differs: retail 508, built 552 (137 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"

struct S800BCE60 {
    int f0;
    int pad[10];
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
};

struct S800B0134 {
    int (**funcs)();
    int f4;
    int f8;
    int fC;
};

extern struct S800BCE60 *D_800BCE60;
extern struct S800B0134 D_800B0134[];
extern int (*D_800B4674[])();
extern void func_800273FC();

int func_80026350(void) {
    int ret;
    if (D_800BCE60->f34 == D_800BCE60->f38) {
        ret = D_800B0134[D_800BCE60->f2C].funcs[D_800BCE60->f30](D_800BCE60->f34, D_800BCE60);
    } else {
        ret = D_800B4674[D_800BCE60->f30](D_800BCE60->f34, D_800BCE60->f3C);
        if (ret & 0x02000000) {
            D_800BCE60->f30 = 0;
            D_800BCE60->f38 = D_800BCE60->f34;
        }
    }
    if (ret == 0) {
        return 0;
    }
    if (ret & 0x20000000) {
        D_800BCE60->f2C = ret & 0xFF;
        D_800BCE60->f30 = 0;
    } else if (ret & 0x08000000) {
        D_800BCE60->f30 = 0;
        D_800BCE60->f2C++;
    } else if (ret & 0x10000000) {
        D_800BCE60->f30 = ret & 0xFF;
    } else if (ret & 0x04000000) {
        D_800BCE60->f30++;
    }
    if (ret & 0x28000000) {
        D_800BCE60->f34 = D_800B0134[D_800BCE60->f2C].f4;
        D_800BCE60->f3C = D_800B0134[D_800BCE60->f2C].f8;
        D_800BCE60->f40 = D_800B0134[D_800BCE60->f2C].fC;
        if (D_800BCE60->f34 < 0) {
            D_800BCE60->f38 = -1;
        }
    }
    if (ret & 0x40000000) {
        func_800273FC(D_800BCE60->f40);
        D_800BCE60->f0 |= 8;
    }
    return 0;
}
