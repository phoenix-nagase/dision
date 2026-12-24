#include "common.h"
#include "ace3/structs.h"

StreamCursor streamCursor;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(StreamCursor) == 0x44, "streamCursor extent");
#endif
