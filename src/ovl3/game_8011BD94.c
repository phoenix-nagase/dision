#include "common.h"
#include "ovl3/structs.h"
#include "ovl3/functions.h"
#include "ace3/resident.h"
#include "psyq/libgpu.h"

/* Used by this file alone; defined in another. */
extern struct S_800BD054 *D_800BD054;
#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(struct S_800BD054, fA0) == 0xA0, "movie stop flag");
_Static_assert(__builtin_offsetof(struct S_800BD054, fCC) == 0xCC &&
               __builtin_offsetof(struct S_800BD054, fD0) == 0xD0 &&
               __builtin_offsetof(struct S_800BD054, fD4) == 0xD4, "movie request");
#endif
extern Ovl3State *D_800BD050;

extern Unk800BCE60 *D_800BCE60;
extern Unk800BCE48 *D_800BCE48;
extern RECT ovl3FirstClear;
extern RECT ovl3SecondClear;
extern int func_80027478(int);
extern int func_8011C05C(int, int, int, unsigned int, short, short, short, short, short, short, short, short);
extern void func_8011C260(void);
extern int func_8011C2F0(int);
extern int func_8011CB5C(int);
extern int func_8011C2B4(void);
extern int func_8011C2D8(void);
extern int func_800A8318(RECT *, u_char, u_char, u_char);

int func_8011BD94(void)
{
    int v;
    switch (D_800BD050->state) {
    case 0:
        v = func_80027478(0);
        func_8011C05C(D_800BD050->f58, D_800BD050->f5C, v, 0xD740,
                      D_800BD050->s[0], D_800BD050->s[1], D_800BD050->s[2],
                      D_800BD050->s[3], D_800BD050->s[4], D_800BD050->s[5],
                      D_800BD050->s[6], D_800BD050->s[7]);
        func_8011C260();
        D_800BD050->state = 1;
        break;
    case 1:
        if (D_800BCE60->f4 == 0) {
            D_800BCE60->f4 = 0;
            if (func_8011C2F0(1)) {
                D_800BD050->state = 2;
            } else if (D_800BD054->fA0 == 1) {
                D_800BD050->state = 3;
            }
        }
        D_800BD054->f4 = D_800BD054->f4 + 1;
        break;
    case 2:
        if (D_800BCE60->input.fC & 0x40)
            D_800BD054->fA0 = 1;
        if (func_8011CB5C(0))
            D_800BD050->state = 3;
        break;
    case 3:
        func_8011C2B4();
        func_8011C2D8();
        ovl3FirstClear.x = 0;
        ovl3FirstClear.w = 0x140;
        ovl3FirstClear.y = 0;
        ovl3FirstClear.h = 0xF0;
        func_800A8318(&ovl3FirstClear, 0, 0, 0);
        if (D_800BCE60->f4 != 0)
            return 0;
        D_800BD050->state = 4;
        break;
    case 4:
        func_8011C2D8();
        ovl3SecondClear.x = 0;
        ovl3SecondClear.w = 0x140;
        ovl3SecondClear.y = 0;
        ovl3SecondClear.h = 0xF0;
        func_800A8318(&ovl3SecondClear, 0, 0, 0);
        D_800BD050->state = 5;
        break;
    case 5:
        D_800BCE60->f0 &= 0xEFFFFFFF;
        D_800BCE48->f4 = 0;
        D_800BCE48->f14 = 2;
        D_800BCE48->f0 |= 5;
        return 1;
    }
    return 0;
}

int func_8011C05C(int a0, int a1, int a2, unsigned int a3, short q0, short q1, short q2, short q3, short q4, short q5, short q6, short q7)
{
    struct {
        int f0;
        int f4;
        int f8;
        int fc;
        short s[8];
    } l;
    int n;

    D_800BD054 = (void *)a2;
    a2 += 0xD8;
    n = (a3 + 3) / 4 * 4;
    l.fc = a2;
    a2 += n;
    l.f4 = a0;
    l.f8 = n;
    l.f0 = a1;
    l.s[0] = q0;
    l.s[1] = q1;
    l.s[2] = q2;
    l.s[3] = q3;
    l.s[4] = q4;
    l.s[5] = q5;
    l.s[6] = q6;
    l.s[7] = q7;
    func_8011C100(&l);
    func_8002C6A8(0, 0);
    return a2;
}

void func_8011C100(void *arg)
{
    int *a = arg;
    struct S_800BD054 *p;
    int i, j, k;

    p = D_800BD054;
    p->fCC = a[1];
    p->fD0 = a[2];
    p->fD4 = a[3];
    p->fA1 = *(unsigned char *)a;
    D_800BD054->f9E = 0;
    D_800BD054->f9F = 0;
    D_800BD054->fA0 = 0;
    D_800BD054->fA = 0;
    D_800BD054->fC = 0;
    D_800BD054->f4 = 0;
    D_800BD054->f1 = 0;
    D_800BD054->f0 = 0;
    D_800BD054->f10 = 0;
    D_800BD054->f8 = 0;
    D_800BD054->f10 = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            D_800BD054->sub[i][j].a = 0;
            D_800BD054->sub[i][j].b = 0;
            D_800BD054->sub[i][j].c = 0;
            for (k = 0; k < 4; k++) {
                D_800BD054->sub[i][j].d[k] = -1;
            }
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 20; j++) {
            D_800BD054->arr[i][j] = 0;
        }
    }
}

void func_8011C260(void) {
    struct S_800BD054 *s = D_800BD054;

    func_8002C928(
        s->fCC,
        s->fD4,
        s->fD0,
        0x2000,
        func_8011C2A0);
}

void func_8011C2A0(s32 unused)
{
    D_800BD054->fA0 = 1;
}

int func_8011C2B4(void)
{
    func_8002C6A8(0, 0);
    return 1;
}

int func_8011C2D8(void) {
    return *(unsigned char *)((char *)D_800BD054 + 0x9E) == 0;
}

struct S_800BD054;
extern int func_8011C39C(struct S_800BD054 *);
extern void func_8002C4DC(void);
extern int func_800A2098(int); /* VSync: the name is not in the overlay 3 symbols */

/* Try the stream step once, or up to 121 frames; flag a timeout in fA0. */
int func_8011C2F0(int once)
{
    volatile int tries;

    if (once != 0) {
        if (func_8011C39C(D_800BD054) == 0)
            return 0;
    } else {
        tries = 0x78;
        while (1) {
            if (func_8011C39C(D_800BD054) != 0)
                break;
            func_8002C4DC();
            func_800A2098(0);
            tries--;
            if (tries < 0) {
                D_800BD054->fA0 = 1;
                break;
            }
        }
    }
    return 1;
}

extern RECT ovl3PageRects[10];
extern u_long *ovl3PageSources[10];

int func_8011C39C(struct S_800BD054 *s)
{
    u_int *data;
    Unk8002B9EC *chunk;
    u8 lo;
    u8 hi;
    s32 n;
    u8 page;
    u8 mode;
    s32 i, j, k;
    s32 x, y;

    if (func_8002B9EC(&data, &chunk) != 0) {
        return 0;
    }
    if (chunk->f6 == 0) {
        s->fA0 = 1;
    }
    lo = chunk->fC & 0xF;
    hi = chunk->fC >> 4;
    n = chunk->f13 & 0xF;
    page = chunk->fF;
    mode = chunk->fD;
    if (page == 0) {
        s16 *p;

        p = (s16 *)data;
        p += 10;
        for (i = 0; i < 0x100; i++, p++) {
            if (*p != 0) {
                *p |= 0x8000;
            }
        }
    } else {
        for (j = 0; j < 0x1426; j++) {
            s16 skip = j / 573;

            data[j] = data[j + skip];
        }
    }
    if (page == n + 7) {
        s->f9E = s->f9E == 0;
        if (mode == 1) {
            s->f9E = 0;
        }
        for (k = 0; k < 5; k++) {
            s->sub[s->f9E][k].a = 0;
            s->sub[s->f9E][k].b = -1;
            s->sub[s->f9E][k].c = -1;
            for (j = 0; j < 4; j++) {
                s->sub[s->f9E][k].d[j] = 0;
            }
        }
    }
    switch (page) {
    case 17:
        s->arr[s->f9E][0] = chunk->f13 >> 4;
        break;
    case 16:
        s->arr[s->f9E][1] = chunk->f13 >> 4;
        break;
    case 15:
        s->arr[s->f9E][2] = chunk->f13 >> 4;
        break;
    case 14:
        s->arr[s->f9E][3] = chunk->f13 >> 4;
        break;
    case 13:
        s->arr[s->f9E][4] = chunk->f13 >> 4;
        break;
    case 12:
        s->arr[s->f9E][5] = chunk->f13 >> 4;
        break;
    case 11:
        s->arr[s->f9E][6] = chunk->f13 >> 4;
        break;
    case 10:
        s->arr[s->f9E][7] = chunk->f13 >> 4;
        break;
    case 9:
        s->arr[s->f9E][8] = chunk->f13 >> 4;
        break;
    case 8:
        s->arr[s->f9E][9] = chunk->f13 >> 4;
        break;
    case 7:
        s->arr[s->f9E][10] = chunk->f13 >> 4;
        break;
    case 6:
        s->arr[s->f9E][11] = chunk->f13 >> 4;
        break;
    case 5:
        s->arr[s->f9E][12] = chunk->f13 >> 4;
        s->arr[s->f9E][16] = chunk->f13 >> 4;
        break;
    case 4:
        s->arr[s->f9E][13] = chunk->f13 >> 4;
        s->arr[s->f9E][17] = chunk->f13 >> 4;
        break;
    case 3:
        s->arr[s->f9E][14] = chunk->f13 >> 4;
        s->arr[s->f9E][18] = chunk->f13 >> 4;
        break;
    case 2:
        s->arr[s->f9E][15] = chunk->f13 >> 4;
        s->arr[s->f9E][19] = chunk->f13 >> 4;
        break;
    }
    if ((chunk->f10 & 0xF) == 1) {
        s32 slot = chunk->f10 >> 4;

        s->sub[s->f9E][slot].a = chunk->f11 & 0xF;
        s->sub[s->f9E][slot].b = chunk->f14;
        s->sub[s->f9E][slot].c = chunk->f16;
        for (k = 0; k < 4; k++) {
            s->sub[s->f9E][slot].d[k] = chunk->f18[k];
        }
    }
    if (lo == 0) {
        if (page != 0) {
            s32 col;

            if (s->f9E == 0) {
                x = 0x140;
                y = 0;
            } else {
                x = 0x200;
                y = 0;
            }
            col = page - 1;
            ovl3PageRects[page].x = x - (col % 4 - 3) * 40;
            ovl3PageRects[page].y = y - (col / 4 - 1) * 240;
            ovl3PageRects[page].w = 40;
            ovl3PageRects[page].h = 240;
        } else {
            ovl3PageRects[0].x = 0;
            ovl3PageRects[0].w = 0x100;
            ovl3PageRects[0].h = 1;
            if (s->f9E == 0) {
                ovl3PageRects[0].y = 0x1FE;
            } else {
                ovl3PageRects[0].y = 0x1FF;
            }
        }
        ovl3PageSources[page] = (u_long *)(data + 5);
        LoadImage(&ovl3PageRects[page], (u_long *)(data + 5));
    }
    if (hi == 1) {
        if (mode != 1) {
            s->f0 = 1;
        } else {
            s->f0 = 2;
        }
    }
    func_8002BBE0(chunk);
    return 1;
}

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011CB5C);

/* The caller also passes the sequence start frame. States outside 0..5
 * leave the incoming packet cursor unchanged. */
u_long *func_8011D474(struct S_800BD054 *s, u_long *cursor, u_long *ot, int start)
{
    if (s->f4 == s->sub[s->f9F][s->f10].c + s->sub[s->f9F][s->f10].d[3]) {
        s->fA = 0;
        s->fC = 0;
        s->f10 = s->f10 + 1;
    }
    if (s->f4 == s->sub[s->f9F][s->f10].b) {
        s->fA = s->sub[s->f9F][s->f10].a;
        s->fC = 0;
    }
    switch (s->fA) {
    case 0:
        cursor = func_8011D59C(s, cursor, ot);
        break;
    case 1:
        /* Keep this case separate for the original switch layout. */
        cursor = func_8011D59C(s, cursor, ot);
        s->fC = s->fC + 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        cursor = func_8011D59C(s, cursor, ot);
        s->fC = s->fC + 1;
        break;
    }
    return cursor;
}

/* Queue the four 0x18-byte texture-page + sprite packets of the picture,
 * faded by the sequence state, and return the advanced cursor. */
u_long *func_8011D59C(struct S_800BD054 *s, u_long *cursor, u_long *ot)
{
    short level;
    short x, y, w, h;
    u8 u, v;
    u16 tpage, clut;
    int color;
    int i;
    int span;

    if (s->fA == 4) {
        span = s->sub[s->f9F][s->f10].c - s->sub[s->f9F][s->f10].b;
        level = -(s->fC << 7) / span + 0x80;
        if (level > 0x80)
            level = 0x80;
        if (level < 0)
            level = 0;
    } else if (s->fA == 5) {
        span = s->sub[s->f9F][s->f10].c - s->sub[s->f9F][s->f10].b;
        level = (s->fC << 7) / span;
        if (level > 0x80)
            level = 0x80;
        if (level < 0)
            level = 0;
    } else {
        level = 0x80;
    }
    color = (level << 16) | (level << 8) | level;
    for (i = 0; i < 4; i++) {
        switch (i) {
        case 0:
            w = 0x100;
            h = 0x100;
            x = 0;
            y = 0;
            u = 0;
            v = 0;
            if (s->f9F == 0) {
                tpage = 0x85;
                clut = 0x7F80;
            } else {
                tpage = 0x88;
                clut = 0x7FC0;
            }
            break;
        case 1:
            w = 0x40;
            h = 0x100;
            x = 0x100;
            y = 0;
            u = 0;
            v = 0;
            if (s->f9F == 0) {
                tpage = 0x87;
                clut = 0x7F80;
            } else {
                tpage = 0x8A;
                clut = 0x7FC0;
            }
            break;
        case 2:
            w = 0x100;
            h = 0xE0;
            x = 0;
            y = 0x100;
            u = 0;
            v = 0;
            if (s->f9F == 0) {
                tpage = 0x95;
                clut = 0x7F80;
            } else {
                tpage = 0x98;
                clut = 0x7FC0;
            }
            break;
        case 3:
            w = 0x40;
            h = 0xE0;
            x = 0x100;
            y = 0x100;
            u = 0;
            v = 0;
            if (s->f9F == 0) {
                tpage = 0x97;
                clut = 0x7F80;
            } else {
                tpage = 0x9A;
                clut = 0x7FC0;
            }
            break;
        }
        cursor[1] = tpage;
        cursor[3] = (y << 16) | x;
        cursor[4] = (clut << 16) | (v << 8) | u;
        cursor[5] = (h << 16) | w;
        cursor[2] = color;
        ((u8 *)cursor)[11] = 0x64;
        ((u8 *)cursor)[7] = 0xE1;
        ((u8 *)cursor)[6] = 0;
        if (s->f8 == 0x17) {
            *cursor = ot[2] | 0x05000000;
            ot[2] = (u_long)cursor << 8 >> 8;
        } else {
            *cursor = ot[4] | 0x05000000;
            ot[4] = (u_long)cursor << 8 >> 8;
        }
        cursor += 6;
    }
    return cursor;
}

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011D8F4);

extern int ovl3ScrollStep;

u_long *drawScrollingPictures(Ovl3Records *p, u_long *ot, u_long *prim)
{
    int i;
    u_long *tail;
    u8 step;
    u_long *q;
    short x, y, w, h;
    u8 u, v;
    u16 tpage, clut;

    ovl3ScrollStep = 0x202;
    step = *(u8 *)&ovl3ScrollStep;
    q = prim;
    for (i = p->firstPicture; i < 0x152; i++) {
        int period = 2; /* FAKE(var): a literal folds the signed remainder into a bit test */

        if (p->elapsed % period == 0)
            p->y[i] -= step;
    }
    for (i = p->firstPicture; i < 0x152; i++) {
        if (p->y[i] >= 0x1F5)
            break;
        p->lastPicture = i;
    }
    for (i = 0; i < p->lastPicture; i++) {
        if (p->y[i] >= -0x31)
            break;
        p->firstPicture = i + 1;
    }
    /* Even an empty range emits the final texture page command. */
    i = p->firstPicture;
    if (i > p->lastPicture) {
        tail = q;
    } else {
        do {
            x = p->x[i];
            y = p->y[i];
            w = p->w[i];
            h = p->h[i];
            tpage = p->tpage[i];
            u = p->u[i];
            v = p->v[i];
            clut = p->clut;
            q[1] = 0x66808080;
            q[2] = ((u32)y << 16) | x;
            q[3] = ((u32)clut << 16) | (v << 8) | u;
            q[4] = ((u32)h << 16) | w;
            *q = *ot | 0x04000000;
            *ot = (u_long)q << 8 >> 8;
            q += 5;
            setlen(q, 1);
            q[1] = (tpage & 0x9FF) | 0xE1000200;
            addPrim(ot, q);
            q += 2;
        } while (++i <= p->lastPicture);
        tail = q;
    }
    setlen(tail, 1);
    tail[1] = 0xE1000220;
    addPrim(ot, tail);
    return tail + 2;
}

extern int func_8011E7FC(void);
extern u_long *func_800A8680(u_long *, int);
extern void func_800A8788(u_long *);

int func_8011E744(void)
{
    int frame = D_800BCE60->f4;

    D_800BD050->curOt = D_800BD050->ot[frame];
    D_800BD050->cursor = D_800BD050->packets[frame];
    func_800A8680(D_800BD050->curOt, 6);
    if (func_8011BD94() != 0) {
        func_8011E7FC();
        return D_800BCE60->f3A0 | 0x60000000;
    } else {
        func_800A8788(D_800BD050->curOt + 5);
        return 0;
    }
}

static RECT uploadLeft = {320, 0, 160, 512};
static RECT uploadRight = {480, 256, 96, 256};

int func_8011E7FC(void)
{
    func_8002C6A8(0, 0);
    LoadImage(&uploadLeft, D_800BD050->f60);
    LoadImage(&uploadRight, D_800BD050->f64);
    return 1;
}
