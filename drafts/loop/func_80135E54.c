/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: 2 word(s) differ */
#include "common.h"

extern void (*D_80194EAC)();

int func_80135E54(u8 *p)
{
    if (p[0x53] != 0) {
        if (p[0x46] == 2)
            return 1;
        p[0x46] = 0xFE;
        return 0;
    }
    D_80194EAC();
    return 0;
}
