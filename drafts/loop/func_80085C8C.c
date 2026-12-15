/* claude-sonnet-5-5, round 5 of 7: size differs: retail 544, built 444 (133 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_8008591C(void *);

void func_80085C8C(int *a0, short *a1, int *a2)
{
    int v = *a2;
    unsigned char *prim = (unsigned char *)a0[1];
    int hi = v >> 16;
    int lo = (short)v;
    int tp;
    int sh;
    int fl;
    int *ot;

    if (hi == 0)
        hi = 1;
    tp = (lo << 12) / hi;
    sh = a0[3];
    a0[4] += lo << (sh + 5);
    fl = a0[2];
    if (!(fl & 1)) {
        *(short *)(prim + 0x16) = ((fl & 3) << 5) | 0x17;
        *(int *)(prim + 0x28) = 0xE1000220;
        ot = (int *)a0[0];
        *(int *)prim = ot[a1[2]] | 0x0A000000;
        ot = (int *)a0[0];
        ot[a1[2]] = (unsigned)prim & 0xFFFFFF;
        a0[1] = (int)(prim + 0x2C);
    } else {
        *(short *)(prim + 0x16) = 0x37;
        ot = (int *)a0[0];
        *(int *)prim = ot[a1[2]] | 0x09000000;
        ot = (int *)a0[0];
        ot[a1[2]] = (unsigned)prim & 0xFFFFFF;
        a0[1] = (int)(prim + 0x28);
    }
    if (sh < 8)
        a0[4] = 0;
    sh = (sh < 17);
    prim[0xC] = prim[0x1C] = ((tp & 3) << 6) >> sh;
    prim[0x14] = prim[0x24] = ((((tp & 3) << 6) + 0x40) >> sh) - 1;
    prim[0xD] = prim[0x15] = ((tp >> 2) << 6) >> sh;
    prim[0x1D] = prim[0x25] = ((((tp >> 2) << 6) + 0x40) >> sh) - 1;
    *(short *)(prim + 0xE) = 0x40D6;
    a0[6] = 0;
    a0[7] = a2[0];
    func_8008591C(a0);
}
