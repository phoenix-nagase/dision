/* deepseek/deepseek-v4.1-flash-1214, round 4 of 7: 24 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libapi.h"
#include "psyq/libgpu.h"

extern u8 D_800C1350[];

u8 *func_80027C3C(unsigned long long value, int flags, int enable, int base, int *outLen, u8 *digits)
{
    u8 *p = D_800C1350;
    int bits;
    int mask;
    int pad[10];

    switch (base) {
    case 2:
        bits = 1;
        mask = bits;
        break;
    case 8:
        bits = 3;
        mask = 7;
        break;
    case 16:
        bits = 4;
        mask = 15;
        break;
    default:
        bits = 0;
        mask = bits;
        break;
    }

    if (enable) {
        if (flags & 4) {
            if (bits) {
                do {
                    *--p = digits[value & mask];
                    value >>= bits;
                } while (value);
            } else {
                do {
                    unsigned long long q = value / base;
                    unsigned int r = value - q * base;
                    *--p = digits[r];
                    value = q;
                } while (value);
            }
        } else {
            unsigned int v = (unsigned int)value;
            if (bits) {
                do {
                    *--p = digits[v & mask];
                    v >>= bits;
                } while (v);
            } else {
                do {
                    unsigned int q = v / base;
                    unsigned int r = v - q * base;
                    *--p = digits[r];
                    v = q;
                } while (v);
            }
        }
    }

    *outLen = D_800C1350 - p;
    return p;
}
