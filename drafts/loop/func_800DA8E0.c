/* z-ai/glm-5.3-flash, round 1 of 4: 34 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

extern int *D_800DD9DC;

void func_800DA8E0(void)
{
    int *s;
    int i;
    short *p;
    short *q;
    unsigned short v;

    s = D_800DD9DC;
    for (i = 0; i < 16; i++) {
        p = (short *)(i + s[18]);
        if (*p == 1) {
            q = (short *)(i + s[16]);
            if (*q < *(short *)(i + s[17])) {
                v = *(unsigned short *)q;
                *q = v + 1;
            } else {
                *p = 2;
            }
        }
        p = (short *)(i + s[18]);
        if (*p == 3) {
            q = (short *)(i + s[16]);
            if (*q > 0) {
                v = *(unsigned short *)q;
                *q = v - 1;
            } else {
                *p = 0;
            }
        }
    }
}
