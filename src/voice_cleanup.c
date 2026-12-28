#include "common.h"

/* _SsVmInit clears one byte. _SsVmFlush reads it as signed before
 * testing the silent-voice history. */
s8 skipSilentVoiceCleanup;

#if __GNUC__ == 2 && !defined(M2CTX)
/* FAKE(asm): Keep the seven unowned bytes in the same BSS input.
 * A separate input would round the next address to a word boundary.
 * Subsection 1 follows the compiler's byte in subsection 0. */
__asm__(".pushsection .bss, 1\n"
        "nonmatching D_801CEC09, 7\n"
        "dlabel D_801CEC09\n"
        ".space 7\n"
        "enddlabel D_801CEC09\n"
        ".popsection\n");
#endif
