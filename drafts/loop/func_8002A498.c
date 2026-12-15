/* claude-sonnet-5-5, round 2 of 5: size differs: retail 772, built 820 (202 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int *D_800BCBAC;
extern int *D_800BCBB0;
extern char *D_800BCBA8;

int func_8002A498(int a0)
{
    int *s = D_800BCBAC;
    unsigned f = s[0];

    if (f & 0x1000000) {
        if (!(f & 0x40000000)) {
        } else {
            s[10] = s[9] + ((**(int **)(D_800BCBA8 + 0x20) - s[17]) * 5) / 2;
        }
        s = D_800BCBAC;
        if (s[0] & 0x10) {
            s[0] &= ~0x10;
            s = D_800BCBAC;
        }
        if (s[5] <= 0 || **(int **)(D_800BCBA8 + 0x20) >= s[15]) {
            if (a0 == 2 && !(s[0] & 0x40000000)) {
                func_8002999C(1);
                D_800BCBAC[5] = 0;
                CdReadyCallback(0);
                CdControlF(9, 0);
                return 1;
            }
            s = D_800BCBAC;
        }
        if ((s[0] & 0x40) && a0 == 2) {
            unsigned v = s[0] & ~0x40;
            s[0] = v;
            if (!(v & 0x40000000))
                s[0] = v | 0x40000000;
            CdControlF(9, 0);
            return 1;
        }
        s = D_800BCBAC;
        if (!(s[0] & 0x40000000))
            return 0;
        s[16] = ((s[9] - s[4]) * 6) / 17 + **(int **)(D_800BCBA8 + 0x20) - s[17];
        return 0;
    } else {
        int c = 0;
        if ((int)f < 0) {
            unsigned n = ~f;
            if (n & 0x40000000)
                c = !(**(int **)(D_800BCBA8 + 0x20) < s[15]);
            if ((n & 0x40000010) == 0x40000010) {
                int t = s[12] - 1;
                s[12] = t;
                if ((~*(unsigned char *)(D_800BCBA8 + 0x28) & 2) || t <= 0)
                    c = 1;
            }
        }
        if (!c)
            return 0;
        func_8002999C(1);
        D_800BCBAC[5] = 0;
        CdReadyCallback(0);
        s = D_800BCBAC;
        s[0] &= 0x7FFFFFFF;
        CdSyncCallback(0);
        s = D_800BCBAC;
        s[1] = 0;
        *D_800BCBB0 = 0;
        if (s[2])
            ((void (*)(int))s[2])(-1);
        if (CdControl(9, 0, D_800BCBA8 + 0x28))
            return 1;
        CdReset(0);
        return 1;
    }
}
