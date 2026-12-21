#include "common.h"
#include "psyq/libspu.h"

SpuCommonAttr gameSpuCommon;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(SpuCommonAttr) == 40, "SPU common attributes");
#endif
