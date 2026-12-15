/* z-ai/glm-5.3-flash, round 1 of 4: 9 word(s) differ */
#include "common.h"
#include "ace3/structs.h"

extern void SpuSetCommonAttr(void *attr);
extern void CdMix(void *mix);

void func_80025E38(void)
{
    struct {
        u32 mask;
        short vol_l, vol_r;
        int pad[2];
        short vol2_l, vol2_r;
        u32 f1;
        u32 f2;
    } attr;
    unsigned char mix[4];

    attr.mask = 0x3C3;
    attr.vol_l = 0x3FFF;
    attr.vol_r = 0x3FFF;
    attr.vol2_l = 0x7FFF;
    attr.vol2_r = 0x7FFF;
    attr.f1 = 1;
    attr.f2 = 1;
    SpuSetCommonAttr(&attr);

    mix[0] = 0xFF;
    mix[1] = 0;
    mix[2] = 0xFF;
    mix[3] = 0;
    CdMix(mix);
}
