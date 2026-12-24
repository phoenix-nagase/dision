#include "common.h"
#include "ace3/structs.h"

StreamChannels streamChannels;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(StreamChannels) == 0x204, "streamChannels extent");
#endif
