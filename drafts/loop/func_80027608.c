/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 192, built 196 (49 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern int *D_800BCB98;

int func_80027608(int arg, int color, char *p)
{
    int *base = D_800BCB98;
    int count = base[0];
    int idx = base[904];
    int *dst = (int *)((char *)base + count * 8 + 4);
    int val = *(int *)((char *)base + 0xE14 + idx * 4);
    int b = *(unsigned char *)p;
    int c16, n0, n1;

    p++;
    if (b != 0) {
        c16 = color << 16;
        do {
            count++;
            if (count >= 0x1C3) {
                count--;
                break;
            }
            b -= 0x20;
            n0 = (b & 0xF) * 6;
            n1 = (b >> 4) * 6 + 0x40;
            *dst = (arg & 0xFFFF) | c16;
            arg += 6;
            dst[1] = n0 | (n1 << 8) | val;
            dst += 2;
            b = *(unsigned char *)p++;
        } while (b != 0);
    }
    *(int *)(*(int * volatile *)&D_800BCB98) = count;
    return arg;
}
