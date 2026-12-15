/* claude-sonnet-5-5, round 2 of 2: size differs: retail 196, built 200 (32 word(s) differ word by word) */
#include "common.h"

extern int D_800B46D0;
extern int D_800B4708;
extern int (*D_800B4690)(void *);
extern int (*D_800B468C)(void *, int);
extern int _padSioRW2(void *, int);

int func_8009C8AC(void *p)
{
    int a = 0;
    int r;

    if (D_800B46D0 != 0) {
        if ((**(unsigned char **)((char *)p + 0x3C) >> 4) == 8) {
            a = *((unsigned char *)p + 0x37) == 0;
        }
    }
    D_800B4708 = a;
    if (a == 0) {
        D_800B4690(p);
    }
    r = D_800B468C(p, D_800B4708);
    r = _padSioRW2(p, r & 0xFF);
    if (r == 0x5A || r == 0) {
        return r;
    }
    if (r >= 0) {
        return -4;
    }
    return r;
}
