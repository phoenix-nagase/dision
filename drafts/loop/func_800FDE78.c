/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 192, built 220 (54 word(s) differ word by word) */
#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern void *D_80112E1C;
extern void func_800FD770(int, int);

void func_800FDE78(void) {
    struct { unsigned char f0; unsigned char f1; short f2; unsigned char f4; unsigned char f5; } *p;
    char *q;
    int i;

    p = (void *)D_80112E1C;
    if (p->f2 == 1) {
        func_800DEDF0(0, 0x8000003);
        p->f0 = 3;
        p = (void *)D_80112E1C;
        func_800FD770(p->f5, p->f4);
    }
    p = (void *)D_80112E1C;
    if (p->f2 == 2) {
        p->f1 = p->f2;
    }
    for (i = 0x31; i < 0x39; i++) {
        q = *(char **)((char *)*D_80112DC0 + 0x5C);
        q[i] = 0;
    }
    q = *(char **)((char *)*D_80112DC0 + 0x5C);
    q[0x2F] = 0;
}
