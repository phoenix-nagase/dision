/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 140, built 144 (33 word(s) differ word by word) */
#include "common.h"

extern char D_80024874[];

typedef struct { int a, b, c, d; } St_80089BB4;

void func_80089BB4(void *p, unsigned int idx)
{
    int buf[21];
    St_80089BB4 *s = (St_80089BB4 *)D_80024874;
    St_80089BB4 *d = (St_80089BB4 *)buf;
    St_80089BB4 *e = s + 5;

    while (s != e)
    {
        *d = *s;
        d++;
        s++;
    }
    *(int *)d = *(int *)s;

    if (idx < 0x15)
        ((void (*)(int, int, int))buf[idx])(((int *)p)[0], ((int *)p)[1], ((int *)p)[2]);
}
