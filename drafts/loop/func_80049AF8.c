/* claude-sonnet-5-5, round 3 of 6: 6 word(s) differ, plus 2 relocated word(s) unchecked */
#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int func_80044034(int);
extern int func_80044474(int, void *);
extern int func_80044360(int, void *);

int func_80049AF8(int i)
{
    char *s1;
    char *s0;
    int d;
    int lim;

    s1 = (char *)D_800BCE5C[i];
    D_800C6FD0[i] |= 0x20;
    s0 = (char *)D_800BCEC0 + i * 0xB8;
    switch (*(unsigned char *)(s0 + 0x64)) {
    case 0:
        if (func_80044034(i) == 0)
            *(unsigned char *)(s0 + 0x64) = 1;
        break;
    case 1:
        if (func_80044474(i, s0 + 0x68) == 0)
            *(unsigned char *)(s0 + 0x64) = 2;
        break;
    case 2:
        if (func_80044034(i) == 0)
            *(unsigned char *)(s0 + 0x64) = 3;
        break;
    case 3:
        func_80044360(i, s0 + 0x68);
        lim = 0x3FFFF;
        d = *(int *)(s1 + 0xC) - *(int *)(s0 + 0x6C);
        if (d < 0)
            d = -d;
        if (!(lim < d))
            *(unsigned char *)(s0 + 0x64) = 0;
        break;
    case 4:
        if (func_80044034(i) == 0)
            *(unsigned char *)(s0 + 0x63) = 0xFF;
        break;
    default:
        *(unsigned char *)(s0 + 0x64) = 0;
        break;
    }
}
