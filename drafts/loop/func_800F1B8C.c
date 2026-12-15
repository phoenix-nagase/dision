/* z-ai/glm-5.3-flash, round 4 of 7: 8 word(s) differ */
#include "common.h"

extern void func_800EE9E4(void);
extern void func_800F0244(unsigned char);
extern void func_8002CC44(unsigned char, int, int);
extern int func_800F072C(void);
extern char *D_80112DB0;
extern char *D_80112DC4;
extern char D_8010B400[];

int func_800F1B8C(void)
{
    char *base;
    char *p;
    char *q;
    int idx;
    int t;
    int a1;
    int a2;

    func_800EE9E4();
    p = D_80112DB0;
    base = D_8010B400;
    idx = *(short *)(*(int *)(p + 0x189C));
    func_800F0244(*(unsigned char *)(base + idx * 8 + 6));
    p = D_80112DB0;
    idx = *(short *)(*(int *)(p + 0x189C));
    q = D_80112DC4;
    *(int *)(q + 0x12C) = *(short *)(base + idx * 8 + 2);
    p = D_80112DB0;
    t = *(int *)(p + 0x189C);
    *(int *)(p + 0x10) = 0;
    q = D_80112DC4;
    a1 = *(int *)(q + 0xB0);
    a2 = *(int *)(q + 0xB4);
    idx = *(short *)t;
    func_8002CC44(*(unsigned char *)(base + idx * 8 + 4), a1, a2);
    if (func_800F072C() != 0) {
        q = D_80112DC4;
        *(short *)(q + 0x86) = 0xA;
        p = D_80112DB0;
        *(int *)(p + 0xF44) = 0xB4;
    } else {
        q = D_80112DC4;
        *(short *)(q + 0x86) = 0xB;
    }
    q = D_80112DC4;
    *(int *)(q + 0x128) = 0;
    return 1;
}
