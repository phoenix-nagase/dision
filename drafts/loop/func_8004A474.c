/* z-ai/glm-5.3-flash, round 2 of 5: 52 word(s) differ */
#include "common.h"
#include "ace3/variables.h"

typedef struct {
    char pad00[0x08];
    int f08;
    char pad0C[0x04];
    int f10;
    char pad14[0x08];
    unsigned short f1C;
    char pad1E[0x45];
    unsigned char f63;
    unsigned char f64;
    char pad65[0x1F];
    short f84;
    char pad86[0x32];
} S_800BCEC0;

extern int *D_800BCE5C[];
extern S_800BCEC0 D_800BCEC0[];

void func_8004A474(int i)
{
    int *a1 = D_800BCE5C[i];
    S_800BCEC0 *a0 = &D_800BCEC0[i];
    unsigned char v = a0->f64;
    int r;

    if (v == 1) goto L540;
    if (v < 2) {
        if (v != 0) { a0->f64 = 0; return; }
    } else {
        if (v == 2) { a0->f63 = 0xFF; return; }
        a0->f64 = 0;
        return;
    }
    {
        int x = a1[4];
        if (x > 0) {
            r = -0x4000 - a0->f1C;
            a0->f84 = r;
            a0->f64 = 1;
            goto L540;
        }
        if (x >= 0) {
            if (x != 0) { a0->f64 = 1; goto L540; }
            if (a1[2] & 1) r = -0x4000; else r = 0x4000;
            a0->f84 = r;
            a0->f64 = 1;
            goto L540;
        }
        r = 0x4000 - a0->f1C;
        a0->f84 = r;
        a0->f64 = 1;
    }
L540:
    if (a0->f84 == 0) a0->f64 = 2;
}
