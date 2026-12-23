#include "common.h"
#include "psyq/libgpu.h"

/* Own only the slots used by jpn1 streams. Each full group descends
 * from image 17 to palette 0. The four extra tile flags reuse images. */
u_long *streamImageSources[18];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(streamImageSources) == 0x48, "stream image sources");
#endif
