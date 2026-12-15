/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 224, built 220 (39 word(s) differ word by word) */
#include "common.h"
#include "ace3/variables.h"

extern int D_800C6FD0[];
extern void func_80044188(char *, short, int *);
extern int func_80044034(void);

struct S_800BCEC0 {
    char pad0[0x61];
    unsigned char b61;
    char pad62;
    unsigned char b63;
    unsigned char b64;
    char pad65[0x27];
    char sub[0x10];
    short s9c;
};
extern struct S_800BCEC0 *D_800BCEC0;

void func_80049F38(int idx)
{
    int local;
    struct S_800BCEC0 *p;

    D_800C6FD0[idx] |= 0x20;
    p = &D_800BCEC0[idx];
    p->b61 = 1;
    switch (p->b64) {
    case 1:
        func_80044188(p->sub, p->s9c, &local);
        break;
    case 0:
        p->b64 = 1;
        break;
    case 2:
        if (func_80044034() == 0) {
            p->b64 = 3;
        }
        break;
    case 3:
        p->b63 = 0xFF;
        break;
    default:
        p->b64 = 0;
        break;
    }
}
