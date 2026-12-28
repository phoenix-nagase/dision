#include "common.h"
#include "sdk_internal.h"

CardFormatEntry cardFormatEntries[15];
int cardReplacementSectors[20];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(CardFormatEntry) == 32, "card directory stride");
_Static_assert(__builtin_offsetof(CardFormatEntry, next) == 8, "card chain link");
#endif
