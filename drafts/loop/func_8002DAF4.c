/* z-ai/glm-5.3-flash, round 3 of 6: 6 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern long SpuSetReverbDepth(void *attr);
extern long SpuSetReverb(long onoff);
extern long SpuSetReverbVoice(long onoff, unsigned long voices);
extern long SpuClearReverbWorkArea(long addr);
extern long D_800C65F4;

void func_8002DAF4(void)
{
    struct { int mode; int pad; short depth_l; short depth_r; } rev;

    rev.mode = 6;
    rev.depth_l = 0;
    rev.depth_r = 0;
    SpuSetReverbDepth(&rev);
    SpuSetReverb(0);
    SpuSetReverbVoice(0, 0xFFFFFF);
    SpuClearReverbWorkArea(D_800C65F4);
}
