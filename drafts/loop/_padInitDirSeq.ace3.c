/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 12 word(s) differ */
#include "common.h"

extern void func_8009E464(void);
extern void func_8009E8B8(void);
extern void func_8009E574(void);

extern void (*D_800B469C)(void);
extern void (*D_800B46A0)(void);
extern void (*D_800B46A4)(void);

void _padInitDirSeq(void)
{
    D_800B469C = func_8009E464;
    D_800B46A0 = func_8009E8B8;
    D_800B46A4 = func_8009E574;
}
