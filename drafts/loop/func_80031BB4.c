/* claude-sonnet-5-5, round 4 of 7: 19 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int func_80030D54(int a, int b);
extern int func_80083F40(int, int, int);

void func_80031BB4(VECTOR *v, SVECTOR *out)
{
    int x, y, z;
    int ax, az, s, r, sh, a, b;
    int lim;

    lim = 0xAFFFF;
    x = v->vx;
    z = v->vz;
    y = v->vy;

    ax = x;
    if (ax < 0)
        ax = -ax;
    az = z;
    if (az < 0)
        az = -az;
    s = ax + az;
    if (s <= lim) {
        int px = x;
        int pz = z;
        sh = 0;
        if (s > 0xB000) {
            px = x >> 4;
            pz = z >> 4;
            sh = 4;
        }
        r = func_80083F40(px, 0, pz) << sh;
    } else {
        r = 0x100000;
    }
    a = func_80030D54(-y, r);
    b = func_80030D54(x, z);
    if (a > 0x1000) {
        a = 0x2000 - a;
        b += 0x2000;
    }
    if (a < -0x1000) {
        a = -0x2000 - a;
        b += 0x2000;
    }
    if (b >= 0x2000)
        b -= 0x4000;
    if (b < -0x2000)
        b += 0x4000;
    out->vx = a;
    out->vy = b;
    out->vz = 0;
}
