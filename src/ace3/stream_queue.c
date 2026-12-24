#include "common.h"
#include "ace3/structs.h"

StreamQueue streamQueue;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(StreamQueue) == 0x184, "streamQueue extent");
#endif
