#include "common.h"
#include "psyq/libcd.h"

CdlFILE bootFile;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(CdlFILE) == 24, "CD search result");
_Static_assert(__builtin_offsetof(CdlFILE, size) == 4, "CD file size");
#endif
