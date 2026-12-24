#include "common.h"
#include "ace3/structs.h"

/* initStageFade clears the frame counter at +0x38. */
FadeState stageFade;

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(FadeState, drawFrames) == 0x38, "fade frame counter");
#endif
