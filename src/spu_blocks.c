#include "common.h"
#include "sdk_internal.h"

SpuBlock bootSpuBlocks[32 + 1];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(bootSpuBlocks) == 0x108, "SPU allocation records");
#endif
