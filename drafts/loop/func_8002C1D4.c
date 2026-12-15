/* claude-sonnet-5-5, round 1 of 4: size differs: retail 272, built 276 (61 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern char *D_800BCBBC;
extern int func_8002A79C();
extern void func_8002BDB0();

int func_8002C1D4(unsigned char *p)
{
    int s0;
    int v;
    int *g;

    if (p[1] == 0) {
        g = (int *)D_800BCBBC;
        g[0x164 / 4] = 0xFF;
        func_800299D8(0xFF, g[0x160 / 4]);
        s0 = *(int *)(p + 0xC);
        if ((~*(short *)(p + 2)) & 0x1000)
            s0 &= ~0x1000;
        g = (int *)D_800BCBBC;
        g[0x168 / 4] = 0;
        g[0x174 / 4] = *(short *)(p + 2);
        v = func_8002A79C(func_8002995C(*(short *)(p + 2)), *(int *)(p + 4), *(int *)(p + 8), func_8002BDB0, s0);
        if (v == 1) {
            p[1] = v;
        }
        return 0;
    } else if (p[1] == 1) {
        g = (int *)D_800BCBBC;
        if (g[0x168 / 4] != 0) {
            if (g[0x16C / 4] == -2) {
                p[1] = 0;
            } else {
                g[0x174 / 4] = -1;
                return 1;
            }
        }
        return 0;
    }
    return 0;
}
