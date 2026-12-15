#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
Unk800BCB98 *D_800BCB98;

char *func_80027608(int x, int y, char *str)
{
    u8 *s = (u8 *)str;
    s32 c = *s++;
    Unk800BCB98 *g = D_800BCB98;
    s32 n = g->f0;
    Unk800BCB98_4 *e = &g->f4[n];
    s32 clut = g->fE14[g->fE20];
    s32 u;
    s32 v;

    while (c != 0) {
        n++;
        if (n >= 0x1C3) {
            n--;
            break;
        }
        c -= 0x20;
        u = c & 0xF;
        v = c >> 4;
        u = u * 4 + u * 2;
        v = (v * 4 + v * 2 + 0x40) << 8;
        e->f0 = (x & 0xFFFF) | (y << 16);
        x += 6;
        e->f4 = u | v | clut;
        e++;
        c = *s++;
    }
    D_800BCB98->f0 = n;
    return (char *)x;
}
