/* claude-sonnet-5-5, round 5 of 7: 78 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern short D_800B6DD4[];

s32 func_80083DFC(void *arg0, void *arg1)
{
    int *a = (int *)arg0;
    int *b = (int *)arg1;
    int dx = a[0] - b[0];
    int dy = a[1] - b[1];
    int dz = a[2] - b[2];
    int x = dx >> 12;
    int y = dy >> 12;
    int z = dz >> 12;
    int shift = 0;
    int ax, ay, az, sum, s, lz, n;

    ax = x;
    if (ax < 0) ax = -ax;
    ay = y;
    if (ay < 0) ay = -ay;
    sum = ax + ay;
    az = z;
    if (az < 0) az = -az;
    sum = sum + az;
    if (sum > 0x58000) {
        return 0x100000;
    }
    if (sum > 0xB000) {
        x = dx >> 15;
        y = dy >> 15;
        z = dz >> 15;
        shift = 3;
    }
    s = x * x + y * y + z * z;
    if (s <= 0) {
        return 0;
    }
    lz = 0;
    n = s;
    while (n > 0) {
        n <<= 1;
        lz++;
    }
    lz &= 0xFE;
    if (lz < 0x18) {
        s >>= 0x18 - lz;
    } else {
        s <<= lz - 0x18;
    }
    n = D_800B6DD4[s - 0x40];
    return ((n << ((0x1F - lz) >> 1)) >> 12) << shift;
}
