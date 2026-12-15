/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 108, built 104 (17 word(s) differ word by word) */
#include "common.h"

extern void _spu_Fr_();
extern u16 *D_800B47C4;

int SpuReadDecodedData(u32 addr, int mode)
{
    int a;
    int b;

    if (mode == 5) {
        a = 0;
        b = 0x20;
    } else if (mode == 6) {
        addr += 0x800;
        a = 0x100;
        b = 0x20;
    } else {
        a = 0;
        b = 0x40;
    }

    _spu_Fr_(addr, a, b);
    return (D_800B47C4[0xD7] & 0x800) != 0;
}
