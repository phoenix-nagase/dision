#include "common.h"
#include "psyq/libspu.h"
#include "sdk_internal.h"

extern volatile unsigned short *D_800B47C4;
extern struct SpuReverbState spuReverbState;

int SpuSetReverbDepth(SpuReverbDepth *attr)
{
    u32 mask = attr->mask;
    int all = mask == 0;

    if (all || (mask & 2)) {
        D_800B47C4[0xC2] = attr->left;
        spuReverbState.left = attr->left;
    }
    if (all || (mask & 4)) {
        D_800B47C4[0xC3] = attr->right;
        spuReverbState.right = attr->right;
    }
    return 0;
}
