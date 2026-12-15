/* claude-sonnet-5-5, round 1 of 4: size differs: retail 252, built 244 (46 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern void func_800A8440(RECT *, void *);

void func_800D8E38(s32 *a0, s32 *a1, s32 *a2)
{
    RECT rect;
    s32 v;
    int i;
    int n;
    s32 *s;
    s32 *d;
    s32 *c;

    rect.x = 0x1B0;
    rect.y = 0x38;
    rect.w = 0x10;
    rect.h = 8;
    v = func_80027410(0x10000);
    if (*a0 == 0x1A7A6C55) {
        func_800AFD08(a0, v);
        a0 = (s32 *)v;
    }
    func_800271A0((s32)a0);
    n = 8;
    i = 0;
    s = a0;
    d = a1;
    c = a2;
    do {
        *d = s[5];
        s++;
        i++;
        *c = 0xCE73CE73;
        c++;
        d++;
    } while (i < n);
    func_800A8440(&rect, a2);
    func_800A8194(0);
    func_80027538(v);
}
