/* deepseek/deepseek-v4.1-flash-1214, round 4 of 7: size differs: retail 120, built 116 (23 word(s) differ word by word) */
#include "common.h"

extern char *D_800B47C4;
extern short D_800B476C;
extern short D_800B476E;

typedef struct {
    unsigned int mask;
    int pad;
    unsigned short depth;
    unsigned short delay;
} SpuReverbAttr;

int SpuSetReverbDepth(SpuReverbAttr *attr) {
    unsigned int mask = attr->mask;
    unsigned int zero = mask < 1;
    char *p;
    unsigned short d;

    if (zero || (mask & 2)) {
        p = D_800B47C4;
        d = attr->depth;
        *(short *)(p + 0x184) = d;
        D_800B476C = attr->depth;
    }

    if (zero || (mask & 4)) {
        p = D_800B47C4;
        d = attr->delay;
        *(short *)(p + 0x186) = d;
        D_800B476E = attr->delay;
    }

    return 0;
}
