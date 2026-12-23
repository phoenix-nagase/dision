#include "common.h"
#include "ace3/structs.h"

/* initStageFade clears the frame counter at +0x38. */
FadeState D_800C68A0;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(FadeState, f38) == 0x38, "fade frame counter");
#endif
