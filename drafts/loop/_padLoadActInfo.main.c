/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: 25 word(s) differ */
#include "common.h"

extern int (*padBusyHook)();
extern void func_80135900();
extern void receivePadActInfo();

typedef struct {
    int f0;
    int f4;
    int f8;
    int pad0[2];
    void (*f14)();
    void (*f18)();
    unsigned char pad1[0x2A];
    unsigned char f46;
    unsigned char f47;
    unsigned char pad2;
    unsigned char f49;
    unsigned char pad3[0x99];
    unsigned char fE3;
    unsigned char pad4[5];
    unsigned char fE9;
} PadActInfo;

int _padLoadActInfo(PadActInfo *info, int size)
{
    int n;
    int x;
    int y;

    if (size == 0) return 0;
    if (info->f4 != 0) return 0;

    if (padBusyHook() == 0) {
        n = (size + 3) >> 2;
        info->f49 = 4;
        info->f46 = 1;
        info->f14 = func_80135900;
        x = info->fE3;
        info->f18 = receivePadActInfo;
        y = info->fE9;
        info->f0 = n * 4;
        n *= 4;
        info->f47 = 0;
        n += ((x + 1) >> 1) << 2;
        info->f4 = n;
        n += (y * 5 + 3) & 0xFFC;
        info->f8 = n;
        return 1;
    }

    return 0;
}
