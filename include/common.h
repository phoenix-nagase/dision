#ifndef COMMON_H
#define COMMON_H

#include "types.h"

/* GCC may emit more constants without switching sections. Restore the
 * caller's section after including a disc-backed read-only object. */
#if !defined(M2CTX) && !defined(PERMUTER)
#define INCLUDE_RODATA(FOLDER, NAME) \
    __asm__( /* FAKE(asm): Include disc data and restore the compiler's section. */ \
        ".pushsection .rodata\n" \
        "    .include \"" FOLDER "/" #NAME ".s\"\n" \
        ".popsection" \
    )
#endif

/* include_asm.h, macro.inc and labels.inc are splat's, written by the first
   split; the split assembly uses macro.inc's glabel/endlabel/nonmatching
   macros, so the assembly INCLUDE_ASM pulls in needs it. */
#define INCLUDE_ASM_USE_MACRO_INC 1
#include "include_asm.h"

/* Only the GCC 2.8 game objects use the ASPSX branch convention.
 * The split SDK assembly uses the standard gas encoding of b. */
#if __GNUC__ == 2 && __GNUC_MINOR__ == 8 && !defined(M2CTX)
__asm__(".include \"psx_branch.inc\"\n"); /* FAKE(asm): ASPSX branch encoding for compiler-generated shifts. */
#endif

/* REGION_JAPAN: the Japanese releases, the first (REGION_JPN) and Rev 1
   (REGION_JPN1, the reference). The Makefile defines REGION_<TAG> for the
   release it builds. */
#if defined(REGION_JPN) || defined(REGION_JPN1)
#define REGION_JAPAN 1
#elif defined(REGION_USA) || defined(REGION_EUR)
#define REGION_INTERNATIONAL 1
#endif

#endif /* COMMON_H */
