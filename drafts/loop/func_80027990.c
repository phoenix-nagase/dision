/* deepseek/deepseek-v4.1-flash-1214, round 2 of 5: 54 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"

extern int func_8002877C(char *, char *, char *);

int func_80027990(int a0, int a1, char *a2, ...)
{
    char buf[512];
    char *ap;
    int x;
    int i;
    int y;
    int count;
    int orig_x;
    int start;
    int r;

    x = a0;
    i = 0;
    y = a1;
    ap = (char *)&a2 + 4;
    count = func_8002877C(buf, a2, ap);
    orig_x = x;
    start = i;
    if (count <= 0) goto end;
    for (; i < count; i++) {
        unsigned char c = buf[i];
        if (c == 9) {
            buf[i] = 0;
            r = (int)func_80027608(x, y, buf + start);
            start = i + 1;
            x = (((short)((short)(r - x) / 6) + 4) >> 2) * 24;
        } else if (c == 10) {
            buf[i] = 0;
            r = (int)func_80027608(x, y, buf + start);
            start = i + 1;
            y += 6;
            x = (short)orig_x;
        }
    }
end:
    r = (int)func_80027608(x, y, buf + start);
    return (r & 0xFFFF) | (y << 16);
}
