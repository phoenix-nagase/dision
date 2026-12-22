#include "common.h"

/* Formatting initializes the first ten bytes and clears the rest. */
typedef struct {
    u32 status, size;
    u16 next;
    u8 rest[22];
} CardFormatEntry;

CardFormatEntry cardFormatEntries[15];
int cardReplacementSectors[20];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(CardFormatEntry) == 32, "card directory stride");
_Static_assert(__builtin_offsetof(CardFormatEntry, next) == 8, "card chain link");
#endif
