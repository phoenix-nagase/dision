/* claude-sonnet-5-5, round 3 of 6: size differs: retail 352, built 340 (73 word(s) differ word by word) (retail has 8 byte(s) of paddin */
#include "common.h"

extern volatile int D_801948F4;
extern volatile unsigned short D_801948F0;
extern volatile int D_80194900;
extern volatile int D_80194910;
extern char D_80194948[];
extern volatile int D_80194860;
extern void _spu_t(int, ...);
extern int WaitEvent(int);

int SpuWrite0(unsigned int size)
{
    volatile int saved_irq;
    int saved;
    int flag;
    int last;
    int total;
    unsigned int addr;
    unsigned int n;

    saved = D_801948F4;
    saved_irq = 0;
    flag = 0;
    if (saved == 1) {
        D_801948F4 = 0;
        flag = 1;
    }
    last = 1;
    addr = D_801948F0 << D_80194900;
    if (D_80194910) {
        saved_irq = D_80194910;
        D_80194910 = 0;
    }
    total = 0;
    do {
        if (size <= 0x400) {
            n = 0x400;
        } else {
            n = (size >> 6) << 6;
            if (n < size) {
                last = 0;
                n += 0x40;
            }
        }
        _spu_t(2, addr);
        _spu_t(1);
        _spu_t(3, D_80194948, n);
        size -= 0x400;
        addr += 0x400;
        total += n;
        WaitEvent(D_80194860);
    } while (!last);
    if (flag)
        D_801948F4 = saved;
    if (saved_irq)
        D_80194910 = saved_irq;
    return total;
}
