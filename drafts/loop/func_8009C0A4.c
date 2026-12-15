/* claude-sonnet-5-5, round 2 of 2: 56 word(s) differ */
#include "common.h"

extern volatile int D_800B46C8;
extern int (*D_800B470C[1])(void *);
extern void (*D_800B4684)();
extern void setRC2wait(int);
extern int _padClrIntSio0(void);

void func_8009C0A4(int *p)
{
    int r;
    int c;

    r = D_800B470C[D_800B46C8++](p);
    if (r < 0) {
        D_800B4684();
        return;
    }
    c = D_800B46C8;
    if (c != 0) {
        if (c != 3 || **(unsigned char **)((char *)p + 0x3C) != 0x80) {
            setRC2wait(0x3C);
            if (_padClrIntSio0() == 0) {
                D_800B4684(-3);
            }
        }
        c = D_800B46C8;
    }
    if (c >= 5) {
        D_800B46C8 = c - 1;
    }
}
