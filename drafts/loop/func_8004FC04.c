/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 236, built 240 (55 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern unsigned char *D_800BCEC0;
extern int *D_800BCE5C[];
extern char *D_800BCEF8;

void func_8004FC04(int idx)
{
    unsigned char *s;
    int *a1;
    int *pp;
    int v;
    short t;

    s = D_800BCEC0 + idx * 184;
    a1 = D_800BCE5C[idx];
    if (s[0x3E]) {
        v = 9;
    } else {
        pp = (int *)(D_800BCEF8 + idx * 64 + 0x14);
        switch (*pp) {
        case 1:
        case 3:
            v = 0x2B;
            break;
        default:
            t = *(short *)((char *)a1 + 0x48);
            if (t == 0x1A) {
                v = 0x2A;
            } else if (t == 0x2C) {
                v = 0x2C;
            } else {
                v = 0x28 + rand() % 3;
            }
            break;
        }
        s[0x63] = v;
        s[0x3E] = 1;
        v = 9;
    }
    s[0x61] = v;
}
