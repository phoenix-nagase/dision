/* claude-sonnet-5-5, round 5 of 7: size differs: retail 512, built 496 (112 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

char *func_800CC938(char *buf)
{
    int cnt[6];
    int i, idx, m, v;
    int *q;
    unsigned char *p;
    unsigned char *base;

    q = &cnt[5];
    i = 5;
    do {
        *q = 0;
        i--;
        q--;
    } while (i >= 0);

    i = 1;
    base = (unsigned char *)D_800BCE60;
    p = base + i;
    for (; i < 0x38; i++, p++) {
        if (i == 0x13 || i == 0x31 || i == 0x36)
            continue;
        v = *(volatile unsigned char *)0 + 0;
        v = p[0xC1C];
        m = 5;
        if (v)
            m = v;
        v = p[0xC58];
        if (v && v < m)
            m = v;
        v = p[0xC94];
        if (v && v < m)
            m = v;
        cnt[m]++;
    }

    idx = 0;
    for (i = 0; i < cnt[1]; i++) {
        buf[idx] = 1;
        idx++;
    }
    for (i = 0; i < cnt[2]; i++) {
        buf[idx] = 2;
        idx++;
    }
    for (i = 0; i < cnt[3]; i++) {
        buf[idx] = 3;
        idx++;
    }
    for (i = 0; i < cnt[4]; i++) {
        buf[idx] = 4;
        idx++;
    }
    for (i = 0; i < cnt[5]; i++) {
        buf[idx] = 5;
        idx++;
    }
    while (idx < 0x34) {
        buf[idx] = 5;
        idx++;
    }
    return buf;
}
