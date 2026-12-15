/* claude-sonnet-5-5, round 2 of 5: size differs: retail 284, built 292 (60 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BD0B8;

void func_8007DC3C(volatile unsigned *a0, char *a1)
{
    int v;

    switch ((*a0 >> 7) & 7) {
    case 0:
        *(int *)(D_800BD0B8 + 0x14) = 1;
        break;
    case 1:
        a1 += (*a0 >> 5) & 0x7E0;
        if ((*a0 >> 16) & 1) {
            *(unsigned *)a1 |= 0x14000;
        } else {
            *(unsigned *)a1 &= 0xFFFEBFFF;
        }
        break;
    case 2:
        a1 += (*a0 >> 5) & 0x7E0;
        a1[4] = ((volatile unsigned char *)a0)[2];
        a1[5] = ((volatile unsigned char *)a0)[3];
        break;
    case 3:
        a1 += (*a0 >> 5) & 0x7E0;
        *(unsigned short *)(a1 + 6) = (*a0 >> 16) & 0x7FFF;
        break;
    case 4:
        v = (*a0 >> 10) & 0x3F;
        if (v == 0) {
            v = -1;
        }
        *(int *)(D_800BD0B8 + 0x1840) = v;
        *(int *)(D_800BD0B8 + 0x1830) = 0;
        *(int *)(D_800BD0B8 + 0x1834) = 0;
        *(int *)(D_800BD0B8 + 0x1838) = 0;
        break;
    }
}
