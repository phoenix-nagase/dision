/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 80, built 104 (24 word(s) differ word by word) */
#include "common.h"
#include "ovl1/structs.h"

extern int *D_800DDA48[];

void func_800D47B8(int idx)
{
    char *base;
    char *src, *dst, *end;
    int a, b, c, d;

    base = (char *)D_800DDA48[idx];
    src = *(char **)(base + 0x2EC);
    dst = *(char **)(base + 0x2F8);
    end = src + 0x480;
    do {
        a = *(int *)(src + 0);
        b = *(int *)(src + 4);
        c = *(int *)(src + 8);
        d = *(int *)(src + 12);
        *(int *)(dst + 0) = a;
        *(int *)(dst + 4) = b;
        *(int *)(dst + 8) = c;
        *(int *)(dst + 12) = d;
        src += 16;
        dst += 16;
    } while (src != end);
}
