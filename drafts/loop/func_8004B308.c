/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 192, built 196 (48 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

extern char **D_800BCE5C;
extern unsigned char *D_800BCEC0;
extern void func_80081298(char *, char *, int);
extern void func_80038320(int);

void func_8004B308(int idx)
{
    char **tbl;
    unsigned char *p;
    char *ent;
    int a2;
    int b;

    tbl = D_800BCE5C;
    p = D_800BCEC0 + idx * 0xB8;
    b = p[0x64];
    a2 = 0;
    ent = tbl[idx];
    switch (b) {
    case 1:
        p[0x64] = 2;
        break;
    case 0:
        p[0x64] = 1;
        if (*(short *)(ent + 0x48) == 0x2C)
            a2 = 1;
        func_80081298(ent + 8, ent + 0x38, a2);
        break;
    case 2:
        func_80038320(idx);
        break;
    default:
        p[0x64] = 0;
        break;
    }
}
