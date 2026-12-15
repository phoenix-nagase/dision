/* claude-sonnet-5-5, round 3 of 6: 20 word(s) differ, plus 2 relocated word(s) unchecked */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char *D_80112DB0;
extern int func_800EC6B4();

void func_800EDCC0(unsigned a0)
{
    RECT a[2];
    RECT b[2];
    RECT *p = a;

    p[0].x = 0x380;
    p[0].y = 0x100;
    p[1].x = 0x300;
    p[1].y = 1;
    switch (a0) {
    case 0:
    case 1:
    case 6:
        p[0].w = 0x50;
        p[0].h = 0x50;
        break;
    case 3:
        p[0].w = 0x90;
        p[0].h = 0x40;
        break;
    case 4:
    case 9:
        p[0].w = 0x80;
        p[0].h = 0x60;
        break;
    case 5:
        p[0].w = 0xA0;
        p[0].h = 0x40;
        break;
    case 2:
        p[0].w = 0xA0;
        p[0].h = 0x50;
        break;
    }
    b[0].x = p[0].x;
    b[0].y = p[0].y;
    b[0].w = p[0].w;
    b[0].h = p[0].h;
    b[1].x = p[1].x;
    b[1].y = p[1].y;
    b[1].w = 0x100;
    b[1].h = 1;
    *(int *)(D_80112DB0 + 0xF3C) =
        func_800EC6B4(&b[0], D_80112DB0 + 0x1674, &b[1], D_80112DB0 + 0x1654,
                      *(int *)(D_80112DB0 + 0xF34), *(int *)(D_80112DB0 + 0x1650));
}
