#include "common.h"

/* Reverb work area start, in eight-byte units, indexed by mode. */
int spuReverbStarts[10] = {
    0xFFFE, 0xFB28, 0xFC18, 0xF6F8, 0xF204,
    0xEA44, 0xE128, 0xCFF8, 0xCFF8, 0xF880,
};
