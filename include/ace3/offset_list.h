#ifndef ACE3_OFFSET_LIST_H
#define ACE3_OFFSET_LIST_H

#include "types.h"

/* The low halfword counts the 32-bit entries following the header word.
 * Relocation updates those entries in place and returns the first slot. */
s32 **relocateOffsetList(void *list);

#endif
