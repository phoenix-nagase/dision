#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
extern char D_8010A880[];
extern int func_800D1588(int, int, char *, int, int);
void func_800D47DC(void)
{
    unsigned char *q;
    unsigned char *r;
    int s0;
    int s3;
    int v;
    int t;

    q = D_80112DDC + 0x88;
    r = D_80112DDC + 0xA0;
    s0 = 0;
    switch (q[3]) {
    case 0:
    case 6:
    case 8:
        s3 = r[0];
        break;
    default:
        s3 = 0;
        break;
    }
    s0 |= 1 << D_80112DDC[0x1E];
    s0 >>= 4;
    s0 &= 1;
    s0++;
    v = func_800D1588(0x28, 0x14F, D_8010A880 + (q[3] + s3) * 8, s0, *(int *)(D_80112DDC + 8));
    *(int *)(D_80112DDC + 8) = v;
    t = q[3] + 1;
    t -= s3;
    v = func_800D1588(0x7A, 0x14F, D_8010A880 + t * 8, s0, v);
    *(int *)(D_80112DDC + 8) = v;
}
