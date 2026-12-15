/* deepseek/deepseek-v4.1-flash-1214, round 1 of 2: size differs: retail 404, built 432 (107 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libcd.h"

struct S_A {
    int pad[10];
    int f28;
    int f2c;
};

struct S_B {
    int flags;
    int pad0[3];
    int f10;
    int f14;
    int *f18;
    int pad1;
    int f20;
    int f24;
    int pad2[3];
    int f34;
};

extern struct S_A *D_800BCBA8;
extern struct S_B *D_800BCBAC;

void func_80029A44(u_char com, int *param)
{
    struct S_A *p1;
    struct S_B *p2;
    int status;
    int size;
    int pos;
    int tmp;
    CdlLOC loc;

    p1 = D_800BCBA8;
    p1->f28 = param[0];
    p1->f2c = param[1];
    status = 0;
    size = 0x200;
    if (com == 1) {
        p2 = D_800BCBAC;
        tmp = p2->flags | 0x1000000;
        p2->flags = tmp;
        if (tmp & 0x10)
            p2->flags = tmp & ~0x10;
        CdGetSector(&loc, 3);
        pos = CdPosToInt(&loc);
        p2 = D_800BCBAC;
        if (p2->f24 == 0) {
            if (pos != p2->f10)
                status = 3;
        } else {
            if (pos != p2->f24 + 1)
                status = 4;
        }
        p2 = D_800BCBAC;
        if (p2->f14 < size)
            size = p2->f14;
        p2->f24 = pos;
        CdGetSector(p2->f18, size);
        p2 = D_800BCBAC;
        p2->f18 += size;
        p2->f14 -= size;
        if (p2->f14 > 0)
            goto done;
        CdReadyCallback(0);
        CdControlF(9, 0);
    } else {
        status = 2;
    }
done:
    if (status != 0) {
        p2 = D_800BCBAC;
        p2->f20 = 0xFF;
        p2->f34 = status;
        p2->flags = (p2->flags | 0x20) & ~0x10;
        if (p2->f24 != 0) {
            p2->f10 = p2->f24 + 1;
            p2->f24 = 0;
        }
        CdReadyCallback(0);
        CdControlF(9, 0);
    }
}
