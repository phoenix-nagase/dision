/* deepseek/deepseek-v4.1-flash-1214, round 4 of 5: size differs: retail 552, built 572 (141 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libcd.h"

extern u8 *D_800BCBA4;

void func_80029734(u8 *out)
{
    int max1 = 0;
    int max2 = 0;
    u8 *p = D_800BCBA4;
    int i;
    int count;
    int type;
    int val;

    for (i = 0; i < 6; i++, p += 4) {
        count = p[0];
        if (count == 0)
            continue;
        type = p[1];
        val = p[2];
        switch (type) {
        case 1:
        case 2:
        case 3:
        case 9:
            if (p[1] & 1) {
                if (max1 < val)
                    max1 = val;
            }
            if (p[1] & 2) {
                if (max2 < val)
                    max2 = val;
                p[2] = val - (val >> 2);
            }
            break;
        case 16:
            if (max2 < val)
                max2 = val;
            p[2] = val - (val >> 3);
            break;
        case 20:
            if (max1 < val)
                max1 = val;
            if (max2 < (val >> 1))
                max2 = val >> 1;
            p[2] = val - (val >> 4);
            break;
        case 30:
            if (max1 < (val >> 1))
                max1 = val >> 1;
            if (max2 < val)
                max2 = val;
            p[2] = val - (val >> 5);
            break;
        case 180:
            if (max1 < val)
                max1 = val;
            if (max2 < val)
                max2 = val;
            if (count < 6)
                p[2] = val - (val >> 4);
            break;
        case 161:
            if (max1 < val)
                max1 = val;
        case 5:
        case 160:
            if (max2 < val)
                max2 = val;
            break;
        case 250:
            if (max1 < val)
                max1 = val;
            if (max2 < val)
                max2 = val;
            if (count < 0x39)
                p[2] = val - (val >> 5);
            break;
        case 0:
        case 4:
            break;
        default:
            break;
        }
        count--;
        p[0] = count;
        if (count == 0)
            p[1] = 0;
    }
    if (max1 >= 0x100)
        max1 = 0xFF;
    if (max2 >= 0x100)
        max2 = 0xFF;
    out[0] = max1;
    out[1] = max2;
}
