/* claude-sonnet-5-5, round 5 of 7: size differs: retail 548, built 580 (48 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

int func_8005F510(int *a, int *b, int c, int *out)
{
    int d;
    int t;

    d = c - a[1];
    if (b[1] > 0) {
        if (c < a[1]) return 0;
        out[0] = b[0] * d / b[1];
        out[1] = d;
        out[2] = b[2] * d / b[1];
    } else if (b[1] < 0) {
        if (a[1] < c) return 0;
        out[0] = b[0] * d / b[1];
        out[1] = d;
        out[2] = b[2] * d / b[1];
    } else {
        if (c != a[1]) return 0;
        out[0] = b[0];
        out[1] = d;
        out[2] = b[2];
    }
    t = b[0];
    if (t >= 0 ? t < out[0] : out[0] < t) {
        out[0] = t;
        out[1] = b[1];
    }
    t = b[2];
    if (t >= 0 ? t < out[2] : out[2] < t) {
        out[2] = t;
        out[1] = b[1];
    }
    return out[1] != b[1];
}
