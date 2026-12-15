/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 288, built 296 (44 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libcd.h"

void func_8002895C(short *p, unsigned char *q)
{
    int i;
    int x, y, a, b, v;

    for (i = 0; i < 4; i++) {
        x = q[0];
        y = q[2];

        if (*p < x) {
            *p = x;
        }
        if (y < *p) {
            *p = y;
        }

        a = q[1];
        b = q[3];

        v = (short)((unsigned short)*p - a);

        if (b < v) {
            *p = ((v - b) << 13) / ((y - a - b) << 1) - 1;
        } else if (v < -b) {
            *p = ((v + b) << 13) / -((x - a + b) << 1);
        } else {
            *p = 0;
        }

        q += 4;
        p++;
    }
}
