/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 54 word(s) differ */
#include "common.h"

extern int D_800B46C8;
extern int (*D_800B470C[])(void *);
extern void (*D_800B4684)(int);
extern void setRC2wait(int);
extern int _padClrIntSio0(void);

void func_8009C0A4(void *p)
{
    int r;
    int v;

    r = D_800B470C[D_800B46C8++](p);

    if (r < 0) {
        D_800B4684(r);
        return;
    }

    v = D_800B46C8;
    if (v != 0) {
        if (v == 3) {
            if (*(unsigned char *)(*(int *)((char *)p + 0x3C)) == 0x80)
                goto L14C;
        }
        setRC2wait(0x3C);
        if (_padClrIntSio0() == 0)
            D_800B4684(-3);
    L14C:
        v = D_800B46C8;
    }
    if (v >= 5)
        D_800B46C8 = v - 1;
}
