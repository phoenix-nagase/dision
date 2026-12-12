#ifndef COMMON_H
#define COMMON_H

#include "types.h"

/* include_asm.h, macro.inc and labels.inc are splat's, written by the first
   split; the split assembly uses macro.inc's glabel/endlabel/nonmatching
   macros, so the assembly INCLUDE_ASM pulls in needs it. */
#define INCLUDE_ASM_USE_MACRO_INC 1
#include "include_asm.h"

/* REGION_JAPAN: the Japanese releases, the first (REGION_JPN) and Rev 1
   (REGION_JPN1, the reference). The Makefile defines REGION_<TAG> for the
   release it builds. */
#if defined(REGION_JPN) || defined(REGION_JPN1)
#define REGION_JAPAN 1
#endif

#endif /* COMMON_H */
