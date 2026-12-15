/* claude-sonnet-5-5, round 2 of 2: size differs: retail 276, built 280 (64 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void func_800807A4(void *, void *, int);

void func_8007FCA0(int mode, int *in)
{
    int p[3];
    int pad;
    int q[3];
    int p0, p1, p2;
    int a, b, c;
    unsigned w;
    unsigned s;
    unsigned r;

    p0 = in[1] << 12;
    p1 = in[2] << 12;
    p2 = in[3] << 12;
    p[0] = p0;
    p[1] = p1;
    p[2] = p2;
    a = in[1] >> 20;
    c = in[3] >> 20;
    q[0] = a << 12;
    q[2] = c << 12;
    b = in[2] >> 20;
    q[1] = b << 12;
    if (mode == 0) {
        w = in[4];
        func_800807A4(p, q, (w & 0xFFF) | (((w >> 12) & 0xFFF) << 16));
    } else if (mode == 1) {
        w = in[4];
        s = w & 0xFFF;
        r = (w >> 12) & 0xFFF;
        if (s != 0) {
            q[0] = q[0] << s;
            q[1] = q[1] << s;
            q[2] = q[2] << s;
        }
        q[0] = q[0] + p0;
        q[2] = q[2] + p2;
        q[1] = q[1] + p1;
        func_80083054(p, q, r, ((unsigned char *)in)[2]);
    }
}
