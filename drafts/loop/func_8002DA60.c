/* z-ai/glm-5.3-flash, round 3 of 6: 4 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct {
    int mode;
    int depth_left;
    short depth_right;
    short delay;
    int feedback;
    int reverb;
    int apf1;
    int apf2;
    int lin1;
    int lin2;
    int lout1;
    int lout2;
    int rin1;
    int rin2;
} SpuReverbMode;

extern int SpuSetReverbModeParam(SpuReverbMode *param);
extern int SpuSetReverb(int on_off);

void func_8002DA60(void)
{
    SpuReverbMode param;

    param.mode = 1;
    param.depth_left = 0;
    SpuSetReverbModeParam(&param);
    SpuSetReverb(0);
}
