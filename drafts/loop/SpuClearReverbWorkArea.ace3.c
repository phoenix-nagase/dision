/* claude-sonnet-5-5, round 1 of 4: size differs: retail 416, built 396 (98 word(s) differ word by word) (retail has 12 byte(s) of paddi */
#include "common.h"

extern int D_800B4D54[];
extern int D_800B47EC;
extern int D_800B47E0;
extern int D_800B47FC;
extern char D_800B4834[];
extern int D_800B474C;
extern int _SpuIsInAllocateArea_(int);
extern void _spu_t(int, ...);
extern int WaitEvent(int);

int SpuClearReverbWorkArea(unsigned mode)
{
    int saved = 0;
    int flag5 = 0;
    int s3, chunk;
    unsigned size, addr;
    int old;

    if (mode >= 10 || _SpuIsInAllocateArea_(D_800B4D54[mode]))
        return -1;

    if (mode == 0) {
        size = 0x10 << D_800B47EC;
        addr = 0xFFF0 << D_800B47EC;
    } else {
        int a = D_800B4D54[mode];
        size = (0x10000 - a) << D_800B47EC;
        addr = a << D_800B47EC;
    }
    old = D_800B47E0;
    if (old == 1) {
        D_800B47E0 = 0;
        flag5 = 1;
    }
    if (D_800B47FC) {
        saved = D_800B47FC;
        D_800B47FC = 0;
    }
    s3 = 1;
    do {
        if (size <= 0x400) {
            chunk = size;
            s3 = 0;
        } else {
            chunk = 0x400;
        }
        _spu_t(2, addr);
        _spu_t(1);
        _spu_t(3, D_800B4834, chunk);
        size -= 0x400;
        addr += 0x400;
        WaitEvent(D_800B474C);
    } while (s3);
    if (flag5)
        D_800B47E0 = old;
    if (saved) {
        D_800B47FC = saved;
        return 0;
    }
    return 0;
}
