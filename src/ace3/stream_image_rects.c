#include "common.h"
#include "psyq/libgpu.h"

/* Own only the slots used by jpn1 streams. Each full group descends
 * from image 17 to palette 0. The four extra tile flags reuse images. */
RECT streamImageRects[18];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(streamImageRects) == 0x90, "stream image rects");
#endif
