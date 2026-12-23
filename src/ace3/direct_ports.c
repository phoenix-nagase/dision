#include "common.h"
#include "sdk_internal.h"

PadPort directPadPorts[2];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(directPadPorts) == 0x1E0, "direct pad ports");
#endif
