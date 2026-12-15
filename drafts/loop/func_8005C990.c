/* claude-sonnet-5-5, round 1 of 4: size differs: retail 440, built 424 (108 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8005C990(void *a0)
{
    SPRT *p = (SPRT *)a0;
    SPRT *q;
    int i;

    p->u0 = 0x82;
    p->w = 0x36;
    p->h = 0x10;
    p->code = 0x64;
    p->x0 = 0xEF;
    p->clut = 0x7F98;
    p->v0 = 0xF;
    p->y0 = 0x60;
    ((u_char *)p)[3] = 4;
    p->code = 0x64 | 2;
    q = p + 1;
    CatPrim(p, q);

    p = q;
    p->u0 = 0xB8;
    p->w = 0x13;
    p->code = 0x64;
    p->h = 0x29;
    ((u_char *)p)[3] = 4;
    p->clut = 0x7F98;
    p->v0 = 0xF;
    p->x0 = 0x125;
    p->y0 = 0x60;
    p->code = 0x64 | 2;
    p++;

    for (i = 2; i < 7; i++) {
        p->code = 0x64;
        p->code = 0x64 | 2;
        ((u_char *)p)[3] = 4;
        p->clut = 0x7F98;
        p->u0 = 0x24;
        p->v0 = 0x2D;
        p->w = 6;
        p->h = 0xA;
        p->x0 = 0x12E;
        if (i < 6)
            *(u32 *)p = (*(u32 *)p & 0xFF000000) | ((u32)(p + 1) & 0xFFFFFF);
        p++;
    }

    for (i = 7; i < 13; i++) {
        p->code = 0x64;
        ((u_char *)p)[3] = 4;
        p->clut = 0x7F98;
        p->code = 0x64 | 2;
        p++;
    }
}
