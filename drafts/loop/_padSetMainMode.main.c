/* claude-sonnet-5-5, round 4 of 7: 20 word(s) differ */
#include "common.h"

extern int (*D_80194EC4)();
extern void func_80135E00();
extern void func_80135E54();

int _padSetMainMode(u8 *p, int a1, int a2)
{
    unsigned char m = a1;

    if (D_80194EC4() == 0) {
        p[0x46] = 1;
        *(void **)(p + 0x14) = (void *)func_80135E00;
        *(void **)(p + 0x18) = (void *)func_80135E54;
        p[0x51] = a1;
        p[0x52] = a2;
        p[0x53] = (m == p[0xE4]);
        return 1;
    }
    return 0;
}
