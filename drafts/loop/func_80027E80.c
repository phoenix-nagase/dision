/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 500, built 504 (117 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"

int func_80027E80(u8 *buf, u8 *str, u32 flags, int c, int a, int b, int n)
{
    int len;
    int i;
    int j;

    len = ((flags >> 9) & 1) + (n + (c != 0));
    if (flags & 0x180)
        len += 2;

    i = len;
    if (i < b)
        i = b;

    if (!(flags & 0x60) && i < a) {
        for (j = i; j < a; j++)
            func_80027C24(0x20, buf);
    }

    if (c != 0) {
        func_80027C24(c, buf);
    } else if (flags & 0x380) {
        func_80027C24(0x30, buf);
        if (flags & 0x80)
            func_80027C24(0x78, buf);
        else if (flags & 0x100)
            func_80027C24(0x58, buf);
        else if (flags & 0x400)
            func_80027C24(0x62, buf);
    }

    j = len;
    if ((flags & 0x60) == 0x40) {
        if (i < a) {
            for (j = i; j < a; j++)
                func_80027C24(0x30, buf);
        }
        j = len;
    }

    for (; j < b; j++)
        func_80027C24(0x30, buf);

    for (j = n; j > 0; j--)
        func_80027C24(*str++, buf);

    if ((flags & 0x20) && i < a) {
        for (j = i; j < a; j++)
            func_80027C24(0x20, buf);
    }

    return i < a ? a : i;
}
