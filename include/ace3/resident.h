#ifndef ACE3_RESIDENT_H
#define ACE3_RESIDENT_H

#include "types.h"

/* Entry points in ACE3.BIN also called from the overlay slot. */
void func_8002722C(void *images, s32 count);
u32 func_80027538(u32 address);
s32 func_8002D6E0(int unused);

#endif
