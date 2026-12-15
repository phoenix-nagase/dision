/* claude-sonnet-5-5, round 1 of 4: size differs: retail 668, built 672 (138 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

typedef struct { char b[4]; } U4;
extern int D_800B6574;
extern int D_800B6264;
extern int D_800C84D4[];
extern char D_800C9AF8[];
extern char D_800CA2F8[];
extern char D_800C7EF8[];
extern char D_80024F90[];
extern char D_80024FB0[];
extern char D_80024FCC[];
extern char D_80024FD0[];
extern char D_80024FD2[];
extern char D_80024FD4[];
extern char D_80024FF0[];
extern int func_800A5524(int a, int b, char *c);

int func_800A5288(int arg)
{
    char *p;
    char *e;
    char *n;
    int i;
    int off;
    union { U4 u; int i; } t;

    if (arg == D_800B6574) return 1;
    p = D_800C9AF8;
    if (func_800A5524(1, D_800C84D4[arg * 0x34 / 4], p) != 1) {
        if (D_800B6264 > 0) {
            printf(D_80024F90);
        }
        return -1;
    }
    if (D_800B6264 >= 2) printf(D_80024FB0);
    i = 0;
    off = 0;
    e = D_800C7EF8;
    n = e + 8;
    while (p < D_800C9AF8 + 0x800) {
        if (*(unsigned char *)p == 0) break;
        t.u = *(U4 *)(p + 2);
        CdIntToPos(t.i, (CdlLOC *)(D_800C7EF8 + off));
        *(U4 *)(D_800C7EF8 + 4 + off) = *(U4 *)(p + 10);
        if (i == 0) {
            *(short *)(D_800C7EF8 + 8) = *(unsigned short *)D_80024FCC;
        } else if (i == 1) {
            *(short *)(D_800C7EF8 + 0x20) = *(short *)D_80024FD0;
            *(char *)(D_800C7EF8 + 0x22) = *D_80024FD2;
        } else {
            memcpy(n, p + 0x21, *(unsigned char *)(p + 0x20));
            n[*(unsigned char *)(p + 0x20)] = 0;
        }
        if (D_800B6264 >= 2) {
            printf(D_80024FD4, (unsigned char)D_800C7EF8[off],
                   (unsigned char)D_800C7EF8[off + 1],
                   (unsigned char)D_800C7EF8[off + 2],
                   *(int *)(D_800C7EF8 + off + 4), n);
        }
        n += 0x18;
        off += 0x18;
        i++;
        p += *(unsigned char *)p;
        if (i >= 0x40) break;
        if (!(p < D_800CA2F8)) break;
    }
    D_800B6574 = arg;
    if (i < 0x40) {
        *(char *)(D_800C7EF8 + 8 + i * 0x18) = 0;
    }
    if (D_800B6264 >= 2) {
        printf(D_80024FF0, i);
    }
    return 1;
}
