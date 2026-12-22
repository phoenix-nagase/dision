#include "common.h"

/* PutDispEnv indexes NTSC/PAL, then 256, 320, 384, 512 or 640 pixels. */
u16 gpuDisplayRanges[2][5][2] = {
    {{590, 3150}, {600, 3160}, {539, 3227}, {615, 3175}, {620, 3180}},
    {{610, 3170}, {624, 3184}, {560, 3248}, {635, 3195}, {640, 3200}},
};

/* GPU clocks per pixel in the same mode order. */
u8 gpuDotClocks[5] = {10, 8, 7, 5, 4};
