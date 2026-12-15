/* claude-sonnet-5-5, round 5 of 7: 110 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8008591C(void *);

void func_80085EAC(int *s, short *t, int *a2)
{
    int v = *a2;
    int mode = s[3];
    int *p = (int *)s[1];
    int h = v >> 16;
    short w = v;
    int x, u, fl;
    short w2;

    if (h == 0)
        h = 1;
    ((short *)p)[7] = ((mode + 0x104) << 6) | 0x16;
    if (mode == 3)
        x = w << 3;
    else
        x = w * 6;
    x = x / h;
    x = x << 5;
    u = 0;
    if (mode >= 2) {
        if (mode == 3)
            u = 0x40;
        else
            u = 0x20;
    }
    ((short *)p)[6] = (u << 8) | x;
    ((short *)p)[10] = (u << 8) | (x + 0x1F);
    ((short *)p)[14] = ((u + 0x1F) << 8) | x;
    ((short *)p)[18] = ((u + 0x1F) << 8) | (x + 0x1F);
    fl = s[2];
    p[1] = s[0x18];
    if (!(fl & 1)) {
        ((short *)p)[11] = ((fl & 3) << 5) | 0x18;
        p[10] = 0xE1000220;
        p[0] = ((int *)s[0])[t[2]] | 0x0A000000;
        ((int *)s[0])[t[2]] = (unsigned)p & 0xFFFFFF;
        s[1] = (int)(p + 11);
    } else {
        ((short *)p)[11] = 0x38;
        p[0] = ((int *)s[0])[t[2]] | 0x09000000;
        ((int *)s[0])[t[2]] = (unsigned)p & 0xFFFFFF;
        s[1] = (int)(p + 10);
    }
    w2 = ((unsigned short *)t)[3];
    ((short *)s)[10] = w2;
    if (u < 0x40)
        w2 += (w2 >> 1);
    ((short *)s)[11] = w2;
    ((short *)s)[12] = 0;
    ((short *)s)[13] = (((w2 >> 3) - w2) >> 1);
    s[7] = *(int *)t;
    func_8008591C(s);
}
