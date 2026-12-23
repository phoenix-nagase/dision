#include "common.h"

/* crt0 subtracts this stack reserve from the top of RAM before sizing the heap. */
u32 D_80194E98 = 0x8000;
