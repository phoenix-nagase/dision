/* claude-sonnet-5-5, round 5 of 7: size differs: retail 544, built 552 (125 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wC;
    s16 h10;
    s16 h12;
    s16 h14;
    s16 h16;
    s16 h18;
    s16 h1A;
} TT;

extern char *D_800BCF90;

void func_8008136C(s32 *p, s32 *q)
{
    int a = q[0];
    int b = q[1];
    int c = q[2];
    int x, y, z, r, r2;
    TT *t;
    TT *u;

    x = p[0] + ((rand() & 0x7F) << 11);
    y = p[1] + ((rand() & 0x7F) << 11);
    z = p[2] + ((rand() & 0x7F) << 11);
    r = rand();

    t = (TT *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
    if (t) {
        t->w0 = 0x280000;
        t->h18 = 0x210;
        t->w4 = x;
        t->w8 = y;
        t->wC = z;
        t->h16 = 0;
        t->h1A = (r & 0x3F) + 0x80;
    }
    if (r & 1) {
        t = (TT *)func_8007FDB4((s32 *)(D_800BCF90 + 0x600), 3, 7);
        if (t) {
            t->w0 = 0xCFFFF;
            t->w4 = x - a;
            t->w8 = y - b;
            t->wC = z - c;
            t->h18 = 0x100;
            t->h16 = 0;
            t->h1A = ((r >> 3) & 0x3F) + 0x58;
        }
    }
    if (r & 3) {
        u = (TT *)func_8007FDB4((s32 *)(D_800BCF90 + 0x1098), 10, 7);
        if (u) {
            u->w4 = x;
            u->w8 = y;
            u->wC = z;
            r2 = rand();
            u->h10 = (a >> 8) - 0x80 + (r2 & 0xFF);
            u->h12 = (b >> 8) - 0x80 + ((r2 >> 3) & 0xFF);
            u->h14 = (c >> 8) - 0x80 + ((r2 >> 6) & 0xFF);
            if (r2 & 1) {
                u->w0 = 0x120000;
                u->h16 = 0x8B;
                u->h18 = 0x1504;
                u->h1A = (r2 & 0x1F) + 0x64;
            } else {
                u->w0 = 0x1E0000;
                u->h16 = 0x18C;
                u->h1A = (r2 & 7) + 0x14;
                u->h18 = 0;
            }
        }
    }
}
