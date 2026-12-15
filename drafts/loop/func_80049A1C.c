/* z-ai/glm-5.3-flash, round 2 of 5: 32 word(s) differ */
#include "common.h"
#include "ace3/variables.h"

extern int D_800C6FD0[];
extern char *D_800BCEC0;
extern void func_80044188(int, char *, short, void *);
extern int func_80044034(void);

void func_80049A1C(int idx)
{
    int local[2];
    char *s;
    int c;

    D_800C6FD0[idx] |= 0x20;
    s = D_800BCEC0 + idx * 0xB8;
    c = *(unsigned char *)(s + 0x64);
    switch (c) {
    default:
        *(s + 0x64) = 0;
        break;
    case 0:
        *(s + 0x64) = 1;
        break;
    case 1:
        func_80044188(idx, s + 0x8C, *(short *)(s + 0x9C), local);
        break;
    case 2:
        if (func_80044034() == 0) {
            *(s + 0x64) = 3;
        }
        break;
    case 3:
        *(s + 0x63) = 0xFF;
        break;
    }
}
