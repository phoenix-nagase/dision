/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: 6 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern u8 *D_800BCF90;

Unk800BCF90_3968 *func_80082FF0(void) {
    u8 *base;
    Unk800BCF90_3968 *ret;
    u32 bits;
    int mask;
    u32 tmp;

    base = D_800BCF90;
    ret = (Unk800BCF90_3968 *)(base + 0x3968);
    bits = *(u32 *)(base + 0x3964);
    if ((int)bits < 0) return 0;
    mask = 1;
    tmp = bits & (bits >> 16);
    if (tmp & mask) {
        do {
            mask <<= 1;
            ret++;
        } while (tmp & mask);
    }
    *(u32 *)(base + 0x3964) = (bits | mask) | (mask << 16);
    return ret;
}
