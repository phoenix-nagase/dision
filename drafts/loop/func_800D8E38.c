/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 252, built 240 (45 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

extern int func_80027410(int);
extern int func_800AFD08(void *, int);
extern int func_800271A0(void *);
extern int func_800A8440(RECT *, void *);
extern int func_800A8194(int);
extern int func_80027538(int);

void func_800D8E38(void *a0, void *a1, u32 *a2)
{
    RECT rect;
    int v;
    int i;
    u32 *src;
    u32 *dst;
    u32 *clr;

    rect.x = 0x1B0;
    rect.y = 0x38;
    rect.w = 0x10;
    rect.h = 8;
    v = func_80027410(0x10000);
    if (*(u32 *)a0 == 0x1A7A6C55)
    {
        func_800AFD08(a0, v);
        a0 = (void *)v;
    }
    func_800271A0(a0);
    src = (u32 *)a0 + 5;
    dst = (u32 *)a1;
    clr = a2;
    for (i = 0; i < 8; i++)
    {
        *dst++ = *src++;
        *clr++ = 0xCE73CE73;
    }
    func_800A8440(&rect, a2);
    func_800A8194(0);
    func_80027538(v);
}
