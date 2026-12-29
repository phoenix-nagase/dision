#ifndef DISION_REGION_H
#define DISION_REGION_H

/* REGION_JAPAN: the Japanese releases, the first (REGION_JPN) and Rev 1
   (REGION_JPN1, the reference). The Makefile defines REGION_<TAG> for the
   release it builds. */
#if defined(REGION_JPN) || defined(REGION_JPN1)
#define REGION_JAPAN 1
#elif defined(REGION_USA) || defined(REGION_EUR)
#define REGION_INTERNATIONAL 1
#ifdef REGION_USA
#define RESIDENT_ASM "asm/usa/ace3/nonmatchings"
#define OVL2_ASM "asm/usa/ovl2/nonmatchings/ovl2"
#define OVL3_ASM "asm/usa/ovl3/nonmatchings/ovl3"
#define INTL_OVL2_ASM "asm/usa/ovl2/nonmatchings/international/ovl2"
#else
#define RESIDENT_ASM "asm/eur/ace3/nonmatchings"
#define OVL2_ASM "asm/eur/ovl2/nonmatchings/ovl2"
#define OVL3_ASM "asm/eur/ovl3/nonmatchings/ovl3"
#define INTL_OVL2_ASM "asm/eur/ovl2/nonmatchings/international/ovl2"
#endif
#endif

#endif
