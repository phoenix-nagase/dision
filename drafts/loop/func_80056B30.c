/* z-ai/glm-5.3-flash, round 4 of 7: size differs: retail 88, built 84 (21 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern void DecDCTReset(int);
extern int DecDCTvlcSize2(int);
extern void DecDCToutCallback(void (*)(void));
extern void DecDCTvlcBuild(void *);
extern void func_80057170(void);
extern char D_800BD048[];

void func_80056B30(void)
{
    DecDCTReset(0);
    DecDCTvlcSize2(0);
    DecDCToutCallback(func_80057170);
    DecDCTvlcBuild(D_800BD048 + 0x30);
    *(unsigned char *)(D_800BD048 + 4) = 0;
    *(unsigned char *)(D_800BD048 + 3) = 1;
}
