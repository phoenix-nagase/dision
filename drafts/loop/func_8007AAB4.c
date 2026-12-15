/* claude-sonnet-5-5, round 4 of 7: size differs: retail 412, built 416 (88 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern short D_800104AC[];
extern void func_80079DAC(void *a, void *b, void *c);

int func_8007AAB4(int *a0, int *st, int flag)
{
    int r = 0;
    int v[3];
    char *p;

    if (st[0] == 0) {
        st[7] = 0;
        st[0] = 1;
        st[8] = flag;
        st[10] = 0;
        st[9] = *(int *)((char *)D_800BCE60 + 0x24) & 0xF;
    } else if (st[0] != 1) {
        return r;
    }
    func_80083DFC((void *)a0[0], (void *)a0[1]);
    if (st[10] != 0) {
        st[10] = st[10] - 1;
    }
    p = (char *)a0[0];
    v[0] = D_800104AC[*(unsigned short *)(p + 0x14) & 0x3FFF] * 10;
    v[2] = 0xFFFB0000;
    v[1] = ((D_800104AC[*(unsigned short *)(p + 0x10) & 0x3FFF] * 15) >> 1) + 0xFFFEC000;
    func_80079DAC(a0, v, st + 1);
    if (st[9] & 8) {
        if (st[9] & 4) {
            *(unsigned short *)(st + 6) = *(unsigned short *)((char *)a0[0] + 0x14);
        } else {
            *(unsigned short *)(st + 6) = -*(unsigned short *)((char *)a0[0] + 0x14);
        }
    }
    st[7] = st[7] + 1;
    if (flag != 0) {
        if (st[7] < st[8]) {
            return r;
        }
        r = 1;
    }
    return r;
}
