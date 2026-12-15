/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 216, built 232 (55 word(s) differ word by word) */
#include "common.h"

extern volatile unsigned char *D_80112DD0;
extern void *D_80112DC0;
extern unsigned char * volatile D_80112DC4;

extern int func_800DECA8(int a0, int a1);
extern void func_800DEE08(int a0, int a1, int a2, int a3);
extern void func_800DEDF0(int a0, int a1);
extern void func_800CF504(unsigned char a0, unsigned char a1);
extern void func_80027538(int a0);

void func_800CFF5C(void) {
    volatile unsigned char *p = D_80112DD0;
    unsigned char val = p[1];

    if (val == 0) {
        *(unsigned char *)p = 3;
        func_800DECA8(0, 4);
        func_800DEE08(0xB, 1, 0, 0x19);
        func_800DEDF0(0, 0x4011);
        func_800CF504(p[2], p[3]);
        *(unsigned char *)(*(int *)((char *)*(void **)D_80112DC0 + 0x5C) + 3) = 0;
    } else if (val == 1) {
        func_800DEDF0(0, 3);
        D_80112DC4[0x7C] = 0;
        D_80112DC4[0x7D] = 0;
        func_80027538(*(short *)((char *)D_80112DC4 + 0x108));
        *(short *)((char *)D_80112DC4 + 0x1C6) = 0;
    }
}
