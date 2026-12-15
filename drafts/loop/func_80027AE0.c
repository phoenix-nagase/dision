/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: size differs: retail 324, built 328 (57 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"

extern u32 D_800BCE68;
extern int func_8002877C();

int func_80027AE0(char *fmt, ...)
{
    char buf[512];
    char *ap;
    int len;
    int x, y;
    int i, start;
    int ret;
    unsigned char c;

    ap = (char *)&fmt + 4;
    x = D_800BCE68 & 0xFFFF;
    y = D_800BCE68 >> 16;
    len = func_8002877C(buf, fmt, ap);
    start = 0;
    for (i = 0; i < len; i++) {
        c = buf[i];
        if (c == 9) {
            buf[i] = 0;
            ret = (unsigned short)func_80027608(x, y, buf + start);
            start = i + 1;
            x += (((ret - x) / 6 + 4) >> 2) * 24;
        } else if (c == 10) {
            buf[i] = 0;
            func_80027608(x, y, buf + start);
            start = i + 1;
            y += 6;
            x = 0x10;
        }
    }
    ret = (unsigned short)func_80027608(x, y, buf + start);
    return D_800BCE68 = (y << 16) | ret;
}
