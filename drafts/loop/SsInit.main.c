/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 2 word(s) differ */
#include "common.h"

extern void ResetCallback(void);
extern void func_801318F8(void);
extern void SpuClearReverbWorkArea(int);
extern void _SsInit(void);

void SsInit(void)
{
    ResetCallback();
    func_801318F8();
    SpuClearReverbWorkArea(7);
    _SsInit();
}
