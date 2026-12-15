/* claude-sonnet-5-5, round 5 of 7: size differs: retail 548, built 540 (137 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_8006358C(char *a0)
{
    int i, n;
    int *list;
    unsigned char *q;
    int *vtx;
    short *z;
    char *prim;
    char *clut;
    unsigned int *ot;
    unsigned int *tag;
    int op;
    int z4;
    int t1, t2, t3;
    int *p;
    unsigned int w;
    int i0, i1, i2, i3;

    prim = *(char **)(a0 + 4);
    list = *(int **)(a0 + 8);
    ot = *(unsigned int **)(a0 + 0x3F8);
    clut = *(char **)(a0 + 0x3F0);
    vtx = (int *)(a0 + 0x10);
    z = (short *)(a0 + 0x2A4);
    gte_ldrgb((void *)0x3C808080);
    n = list[0];
    q = (unsigned char *)(list + 6);
    for (i = 0; i < n; i++, q += 0x18) {
        w = *(unsigned int *)(q - 0x10);
        i0 = w & 0xFF;
        w >>= 8;
        i1 = w & 0xFF;
        w >>= 8;
        i2 = w & 0xFF;
        i3 = w >> 8;
        t1 = vtx[i0];
        t2 = vtx[i1];
        t3 = vtx[i2];
        gte_ldsxy3(t1, t2, t3);
        gte_nclip();
        gte_stopz(&op);
        if (op <= 0) {
            gte_nclip();
            gte_stopz(&op);
            if (op >= 0)
                continue;
        }
        z4 = ((z[i0] + z[i1] + z[i2] + z[i3]) >> 2) >> *(int *)(a0 + 0xC);
        z4 -= *(short *)(a0 + 0x3F6);
        if ((unsigned)(z4 + 0x4B) >= 0x98)
            continue;
        p = (int *)(clut + q[-12] * 8);
        gte_ldrgb3(0, 0, 0);
        tag = ot + z4;
        *(unsigned *)prim = *tag | 0x0C000000;
        *tag = (unsigned)prim & 0xFFFFFF;
        *(int *)(prim + 4) = p[0];
        *(int *)(prim + 8) = *(int *)(q - 8);
        prim += 0x34;
    }
    *(char **)(a0 + 4) = prim;
}
