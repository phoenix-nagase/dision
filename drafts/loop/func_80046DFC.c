/* claude-sonnet-5-5, round 2 of 5: 5 word(s) differ */
#include "common.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int func_8004F4D8(int);
extern int func_8004ED9C(int);
extern int func_8004EE68(int);
extern int func_8004EF80(int);
extern int func_8004F034(int);
extern int func_8004F0C8(int);
extern int func_8004F570(int);
extern int func_8004FB28(int);
extern int func_8004FBA4(int);
extern int func_8004FC04(int);
extern int func_8004FCF0(int);
extern int func_8004FD38(int);
extern int func_8004FD9C(int);
extern int func_8004FF88(int);
extern int func_800500EC(int);
extern int func_80050134(int);
extern int func_80050184(int);
extern int func_800502D4(int);
extern int func_80050534(int);

void func_80046DFC(void)
{
    int i;
    unsigned char *p;
    unsigned inp;
    unsigned char s;
    int off;

    for (i = 2, off = 0x170; i < 0x20; i++, off += 0xB8) {
        inp = *(unsigned *)((unsigned *)D_800BCE5C)[i];
        p = (unsigned char *)D_800BCEC0 + off;
        if ((~inp & 0xC000) != 0)
            continue;
        if (p[0x1C] == 6)
            continue;
        if (p[0x3C] != p[0x3D]) {
            p[0x3C] = p[0x3D];
            p[0x3E] = 0;
        }
        s = p[0x3C];
        switch (s) {
        case 0: func_8004F4D8(i); break;
        case 1: func_8004ED9C(i); break;
        case 2: func_8004EE68(i); break;
        case 3: func_8004EF80(i); break;
        case 4: func_8004F034(i); break;
        case 5: func_8004F0C8(i); break;
        case 7: func_8004F570(i); break;
        case 10: func_8004FB28(i); break;
        case 11: func_8004FBA4(i); break;
        case 12: func_8004FC04(i); break;
        case 14: func_8004FCF0(i); break;
        case 15: func_8004FD38(i); break;
        case 16: func_8004FD9C(i); break;
        case 17: func_8004FF88(i); break;
        case 18: func_800500EC(i); break;
        case 19: func_80050134(i); break;
        case 20: func_80050184(i); break;
        case 21: func_800502D4(i); break;
        case 22: func_80050534(i); break;
        default: break;
        }
        if (p[0x3D] == 0xFF) {
            p[0x3C] = p[0x3D];
            *(unsigned *)p |= 0x200000;
        }
    }
}
