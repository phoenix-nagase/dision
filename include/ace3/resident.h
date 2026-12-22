#ifndef ACE3_RESIDENT_H
#define ACE3_RESIDENT_H

#include "types.h"
#include "../structs.h"

/* Entry points in ACE3.BIN also called from the overlay slot. */
void func_8002722C(void *images, s32 count);
u32 func_80027538(u32 address);
s32 func_8002D6E0(int unused);
void func_80030F64(SVECTOR *rot, SVECTOR *delta);

s32 func_8002B9EC(u_int **data, Unk8002B9EC **header);
int func_8002BBE0(Unk8002B9EC *header);

int func_8002C63C(int *ids, int count);
void func_8002C82C(int *ids, int count, int address, void (*done)(s32));

#endif
