#include "common.h"
const char menuCardDirectoryPattern[] = "bu%1d0:*.*";
#if defined(REGION_USA) && __GNUC__ == 2 && !defined(M2CTX)
/* FAKE(asm): the US disc has one nonzero byte after the terminating NUL.
 * Preserve it as unmatched data before the next word-aligned input. */
__asm__(".pushsection .rodata, 1\n"
        "nonmatching menuCardPatternTail, 1\n"
        "dlabel menuCardPatternTail\n"
        ".incbin \"disc/usa/ovl1.text\", 0xA3, 1\n"
        "enddlabel menuCardPatternTail\n"
        ".popsection\n");
#endif
