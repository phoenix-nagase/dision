/* z-ai/glm-5.3-flash, round 4 of 7: 15 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char D_800C6A60[];
extern int D_800C6FD0[];
extern int **D_800BCE5C;

void func_8004ECC4(int idx, unsigned char *p)
{
    char *q = D_800C6A60 + idx * 12;
    int b;

    if (p[5] == 1) {
        q[0] |= 0x10;
    }

    b = p[4];
    if (b == 0) {
        q[1] = 0;
    } else if (b == 1) {
        q[1] = b;
    }

    if (D_800C6FD0[idx] & 0x100) {
        q[2] = 1;
        return;
    } else {
        int **t = D_800BCE5C;
        int flags = *t[idx];

        if (flags & 0x40) {
            q[2] = 2;
            return;
        }
        if (flags & 0x100) {
            q[2] = 3;
        } else {
            q[2] = 0;
        }
    }
}
