/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 144, built 140 (33 word(s) differ word by word) */
#include "common.h"

extern char D_800BCE60[];
extern char D_800BCE50[];
extern int *D_80112DC4;
extern int func_80027338(int);

void func_800CEA6C(void) {
    int *p;
    int *q;
    int t;

    if (*(int *)(D_800BCE60 + 0x44) == 1)
        return;
    t = *(int *)(D_800BCE50 + 0x60);
    p = D_80112DC4;
    p[10] = t;
    q = (int *)func_80027338(t);
    p = D_80112DC4;
    p[0x75] = func_80027338(q[0]);
    p = D_80112DC4;
    p[0x77] = func_80027338(q[1]);
    p = D_80112DC4;
    *(short *)((char *)p + 0x1C6) = 3;
}
