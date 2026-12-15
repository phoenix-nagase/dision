/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: size differs: retail 184, built 192 (27 word(s) differ word by word) */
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

extern char D_80122A4C[];
extern void func_80125D2C();
extern int D_80192FC8[];
extern void *D_80192F20;

int MoveImage(RECT *rect, int x, int y)
{
    int *p;
    char *drv;
    int arg0;
    int (*fn)(int, void *, int, int);

    func_80125D2C(D_80122A4C, rect);
    if (rect->w == 0) return -1;
    if (rect->h != 0) {
        p = D_80192FC8;
        p[1] = (y << 16) | (x & 0xffff);
        p[0] = *(int *)rect;
        p[2] = *((int *)rect + 1);

        drv = (char *)D_80192F20;
        arg0 = *(int *)(drv + 0x18);
        fn = *(int (**)(int, void *, int, int))(drv + 8);
        return fn(arg0, p - 2, 0x14, 0);
    }
    return -1;
}
