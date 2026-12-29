#include "common.h"
#include "ace3/structs.h"

#ifdef REGION_INTERNATIONAL
/* initCaptionStyle resets the position, texture, color and final word. */
CaptionStyle captionStyle;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(CaptionStyle) == 16, "caption style extent");
_Static_assert(__builtin_offsetof(CaptionStyle, fC) == 12, "caption control word");
#endif
#endif

VECTOR predictedPositions[32];
