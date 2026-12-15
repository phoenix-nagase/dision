/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 22 word(s) differ */
#include "common.h"

extern int (*D_80194EC4)();
extern void func_80135E00();
extern void func_80135E54();

int _padSetMainMode(u8 *p, int a1, int a2)
{
    u8 mode;
    u8 cur;

    mode = a1;
    if (D_80194EC4() != 0)
        return 0;

    cur = p[0xE4];
    p[0x46] = 1;
    *(void **)(p + 0x14) = (void *)func_80135E00;
    *(void **)(p + 0x18) = (void *)func_80135E54;
    p[0x51] = a1;
    p[0x52] = a2;
    p[0x53] = (mode == cur);
    return 1;
}
