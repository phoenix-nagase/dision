/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 248, built 256 (57 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

extern char D_800B1FC0[];
extern void *D_800BCE54;
extern void *D_800BCE5C;
extern void *D_800BCEF8;

void func_8004DB40(void)
{
    char **pp;
    char *q;
    unsigned char c;
    int cm;
    int i;
    char *e;
    u32 v;
    int h;
    char *s0;
    int b;

    pp = (char **)D_800BCE54;
    q = pp[2];
    c = *(u8 *)(q + (int)D_800B1FC0);
    cm = c & 0xF0;
    for (i = 2; i < 0x20; i++) {
        e = ((char **)D_800BCE5C)[i];
        v = *(u32 *)e;
        if (!(v & 0x4000))
            continue;
        h = *(s16 *)(e + 0x4E);
        if (h <= 0)
            continue;
        s0 = *(char **)((char *)D_800BCEF8 + i * 64 + 0xC);
        b = *(u8 *)(s0 + 0x1D);
        if (b == c || b == cm)
            func_8004E0FC(i);
        b = *(u8 *)(s0 + 0x1E);
        if (b == c || b == cm)
            func_8004E124(i);
    }
}
