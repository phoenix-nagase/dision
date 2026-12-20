#include "common.h"
#include "ace3/structs.h"

Unk800C68E0 D_800C68E0[32];
Unk800C6A60 D_800C6A60[64];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(D_800C68E0) == 0x180, "32 records");
_Static_assert(sizeof(D_800C6A60) == 0x300, "64 records");
#endif
