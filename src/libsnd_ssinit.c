#include "common.h"

/* _SsInit clears 32 rows of 16 words each, walking each row backwards. */
unsigned int soundInitRows[32][16];

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libsnd_ssinit", _SsInit);
