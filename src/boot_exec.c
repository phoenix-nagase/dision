#include "common.h"
#include "psyq/kernel.h"

struct EXEC bootExec;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(struct EXEC) == 60, "boot executable record");
_Static_assert(__builtin_offsetof(struct XF_HDR, exec) == 16, "executable header offset");
_Static_assert(__builtin_offsetof(struct EXEC, s_addr) == 32, "boot stack address");
#endif
