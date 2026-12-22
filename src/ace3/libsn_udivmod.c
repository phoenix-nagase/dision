#include "common.h"

/* Bit length of the highest nonzero byte during divisor normalization. */
const u8 divByteWidths[256] = {
    0, 1, 2, 2,
    [4 ... 7] = 3,
    [8 ... 15] = 4,
    [16 ... 31] = 5,
    [32 ... 63] = 6,
    [64 ... 127] = 7,
    [128 ... 255] = 8,
};


INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libsn_udivmod", __udivmoddi4);
