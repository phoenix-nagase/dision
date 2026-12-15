/* z-ai/glm-5.3-flash, round 2 of 5: size differs: retail 168, built 172 (28 word(s) differ word by word) */
#include "common.h"

extern int func_8008721C(void);
extern int func_800873E0(int, int, int);
typedef struct { s16 f00; s16 f02; int f04; int f08; int f0C; int pad10; s16 f14; s16 f16; } St_33C0;
extern St_33C0 *func_8007FDB4(char *, int, int);
extern St_33C0 *D_800BCF90;

void func_80087584(int a0, int a1, int a2)
{
    int p1;
    int p2;
    int p3;
    St_33C0 *s;

    p1 = a0;
    p2 = a1;
    p3 = a2;
    func_8008721C();
    func_800873E0(p1, p2, p3);
    s = func_8007FDB4((char *)D_800BCF90 + 0x33C0, 1, 6);
    if (s != 0) {
        int r;
        int t;

        r = rand();
        t = (r & 3) + 12;
        s->f00 = 0;
        s->f02 = t;
        s->f04 = p1;
        s->f08 = p2;
        s->f0C = p3;
        s->f14 = 0;
        s->f16 = (r & 0xFF) + 0x4B0;
    }
}
