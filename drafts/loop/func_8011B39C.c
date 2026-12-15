/* claude-sonnet-5-5, round 4 of 7: size differs: retail 756, built 748 (172 word(s) differ word by word) */
#include "common.h"
#include "ovl3/structs.h"

extern char D_80119FCC[];
extern char D_8011B258[];
extern char D_8011B274[];
extern int D_8011E8F4;
extern unsigned short D_8011E8F8;

typedef struct { short a, b; unsigned short c, d; short e; unsigned char f, g, h; char pad; } Ent;
typedef struct { char x[0x1282]; } B1;
typedef struct { char x[0x1A]; } S1A;
typedef struct { B1 t; char pad[0xE]; S1A v; char pad2[6]; S1A w; } Buf;

void func_8011B39C(char *p)
{
    Buf buf;
    Ent *e;
    int i;
    int *q;
    short *r;

    buf.t = *(B1 *)D_80119FCC;
    buf.v = *(S1A *)D_8011B258;
    buf.w = *(S1A *)D_8011B274;
    *(short *)(p + 0x1532) = 0;
    *(short *)(p + 0x1534) = 0;
    e = (Ent *)&buf;
    q = (int *)p;
    r = (short *)p;
    for (i = 0; i < 0x153; i++) {
        int v;
        q[0] = e->a;
        q[0x153] = e->b + 0x2A8;
        r[0x54C] = e->c;
        r[0x69F] = e->d;
        p[0xFE4 + i] = e->f;
        p[0x1137 + i] = e->h;
        *(unsigned short *)(p + 0x1530) = (D_8011E8F8 << 6) | ((D_8011E8F4 >> 4) & 0x3F);
        switch (e->e) {
        case 0: v = 0x27; break;
        case 1: v = 0x2A; break;
        case 2: v = 0x2B; break;
        case 3: v = 0x2C; break;
        case 4: v = 0x3B; break;
        case 5: v = 0x37; break;
        case 6: v = 0x3A; break;
        case 7: v = 0x2D; break;
        case 8: v = 0x2E; break;
        case 9: v = 0x3C; break;
        case 10: v = 0x2F; break;
        case 11: v = 0x3D; break;
        case 12: v = 0x3E; break;
        default: goto next;
        }
        r[0x945] = v;
    next:
        r++;
        q++;
        e++;
    }
    *(int *)(p + 0x1538) = 0;
}
