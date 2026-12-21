#include "common.h"
#include "ace3/structs.h"

Unk800C6E90 *objectPaths[4];
Unk800C6EA0 D_800C6EA0;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(objectPaths) == 16, "path table");
_Static_assert(sizeof(Unk800C6EA0) == 48, "object transform and control");
_Static_assert(__builtin_offsetof(Unk800C6EA0, f2C) == 44, "control flags");
#endif
