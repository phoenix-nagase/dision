/* z-ai/glm-5.3-flash, round 1 of 4: 44 word(s) differ */
#include "common.h"

typedef struct {
    char pad0[0x120];
    int f120;
    char pad1[0x278];
    unsigned char f39C;
    char pad2[0x5BD];
    unsigned char f95A;
} S;

extern S *D_800BCE60;

int func_800DBFC4(unsigned char *a1)
{
    S *ptr;
    unsigned char t;

    if (a1[0] == 0) {
        ptr = D_800BCE60;
        ptr->f39C = 1;
    } else {
        ptr = D_800BCE60;
        ptr->f39C = 0;
    }

    t = a1[1];
    if (t == 2) {
        ptr = D_800BCE60;
        ptr->f120 &= -4;
    } else if (t == 1) {
        ptr = D_800BCE60;
        ptr->f120 = (ptr->f120 | 1) & -3;
    } else if (t == 0) {
        ptr = D_800BCE60;
        ptr->f120 |= 3;
    }

    t = a1[2];
    if (t == 0) {
        ptr = D_800BCE60;
        ptr->f95A = 0;
    } else if (t == 1) {
        ptr = D_800BCE60;
        ptr->f95A = t;
    }

    return 2;
}
