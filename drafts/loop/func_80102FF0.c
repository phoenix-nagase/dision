/* z-ai/glm-5.3-flash, round 4 of 7: 13 word(s) differ */
#include "common.h"

typedef struct {
    short pad0;
    short f2;
    short f4;
    short pad6;
    short f8;
    short padA;
    unsigned short fC;
    unsigned short padE;
    unsigned short f10;
    short pad12;
    short pad14;
    short f16;
} S;

typedef struct {
    unsigned char pad[0x9DC];
    S *f9DC[0x20];
} T;

extern T *D_80112DAC;
int func_800A60F8(short arg);
int func_800A61C8(short arg);

void func_80102FF0(void)
{
    S *s0;
    int i;
    int d1;
    int d2;
    int r;

    for (i = 0; i < 0x20; i++) {
        s0 = D_80112DAC->f9DC[i];
        if (s0->f2 == 2 && s0->f4 > 0) {
            r = func_800A60F8(s0->f16);
            d1 = s0->f8 * r / 4096;
            r = func_800A61C8(s0->f16);
            d2 = s0->f8 * r / 4096;
            s0->fC = s0->fC + d1;
            s0->f4 = s0->f4 - 1;
            s0->f10 = s0->f10 + d2;
        }
    }
}
