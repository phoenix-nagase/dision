#include "types.h"

/* DecDCTvlc2 saves these registers after a DC value. A null input
 * restores them and resumes at the first AC lookup. */
typedef struct {
    const u16 *input;
    u16 *output;
    u32 bits;
    u32 bitOffset;
    u32 quantScaleBits;
    u32 block;
    s32 dc[3];
} VlcResume;

#if defined(__clang__) && __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(VlcResume) == 0x24, "VLC register save area");
_Static_assert(__builtin_offsetof(VlcResume, dc) == 0x18, "VLC DC predictors");
#endif

/* DecDCTvlcSize2 doubles the requested word count for sizes above one.
 * The output end comes from the frame header and survives a pause. */
u32 vlcLimitHalfwords = 0xFFFFFF;
VlcResume vlcResume = {0};
u16 *vlcOutputEnd = 0;
