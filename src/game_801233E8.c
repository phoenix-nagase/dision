#include "common.h"

typedef struct { int f0, f1, f2, f3, f4; } S_801C4EE0;
extern S_801C4EE0 D_801C4EE0[];
extern unsigned int SpuSetTransferStartAddr(unsigned int);
extern void SpuWrite0(int);
extern void func_801240E8(void);
extern void DrawSync(int);
extern int VSyncCallback(void(*a)(void));
extern void SsVabClose(short);
extern void SpuQuit(void);
extern void CdFlush(void);
extern void ResetGraph(int);
extern void PadStopCom(void);
extern int StopCallback(void);
extern char D_80120000[];
typedef struct {
    void (*func)();
    int pad;
    int a0;
    int a1;
    int a2;
} S_801C4EE0_t;
typedef struct {
    short x, y;
    unsigned short w, h;
    unsigned char r, g, b, pad;
    unsigned short u, v, uw, vh;
    unsigned short clut, tpage;
} Spr;

u16 D_80194F48;

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", D_80120000);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", main);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80123BEC);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80123E14);

u16 func_80124030(void)
{
    u16 v = D_80194F48;
    u16 bit = v & 1;

    D_80194F48 = ((s16)v >> 1) | (bit << 14);
    D_80194F48 ^= bit << 3;
    return D_80194F48;
}

void func_80124060(void *arg0)
{
    void *p;

    p = arg0 + 0x2F670;
    SpuSetTransferStartAddr(0x1010);
    SpuWrite0(0x7D000);
    func_801240E8();
    DrawSync(0);
    VSyncCallback(0);
    SsVabClose(*(short *)(p + 2));
    SpuQuit();
    CdFlush();
    ResetGraph(3);
    PadStopCom();
    StopCallback();
}

void func_801240E8(void)
{
    int i;

    for (i = 0; i < 1000; i++) {
        D_801C4EE0[i].f0 = 0;
        D_801C4EE0[i].f1 = 0;
        D_801C4EE0[i].f2 = 0;
        D_801C4EE0[i].f3 = 0;
        D_801C4EE0[i].f4 = 0;
    }
}

void func_80124120(int a0, int a1, int a2, int a3, int a4)
{
    S_801C4EE0 *p;
    int i;

    p = D_801C4EE0;
    for (i = 0; i < 1000; p++, i++) {
        if (p->f0 != 0)
            continue;
        if (p->f1 != 0)
            continue;
        p->f0 = a0;
        p->f1 = a1;
        p->f2 = a2;
        p->f3 = a3;
        p->f4 = a4;
        return;
    }
}

void func_80124188(int a, int b, int c, int d, int e)
{
    S_801C4EE0 *p;
    int i;

    p = D_801C4EE0;
    i = 0;
    do {
        if (p->f0 == a && p->f1 == b && p->f2 == c && p->f3 == d && p->f4 == e) {
            p->f0 = 0;
            p->f1 = 0;
            p->f2 = 0;
            p->f3 = 0;
            p->f4 = 0;
            return;
        }
        p++;
        i++;
    } while (i < 1000);
}

void func_80124220(void) {
    S_801C4EE0_t *p = (S_801C4EE0_t *)D_801C4EE0;
    int i;

    for (i = 0; i < 1000; i++) {
        void (*f)();
        f = p->func;
        if (f) {
            if (p->a0) goto L294; /* FAKE(goto): the dispatch on argument count is a chain of labels */
            if (p->a1) goto L2D0;
            if (p->a2) goto L294;
            f();
            goto end_if;
        L294:
            if (p->a1) goto L2D0;
            if (p->a2) goto L300;
            {
                int a0;
                void (*g)();
                a0 = p->a0;
                g = p->func;
                g(a0);
            }
            goto end_if;
        L2D0:
            if (p->a2) goto L300;
            {
                int a0, a1;
                void (*g)();
                a0 = p->a0;
                a1 = p->a1;
                g = p->func;
                g(a0, a1);
            }
            goto end_if;
        L300:
            {
                int a0, a1;
                void (*g)();
                a0 = p->a0;
                a1 = p->a1;
                g = p->func;
                g(a0, a1, p->a2);
            }
        end_if:
            ;
        }
        p++;
    }
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80124348);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80124464);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", D_80120018);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_801249A4);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80124CEC);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", D_80122258);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80124E98);

void func_80124F40(char *p)
{
    if (*(signed char *)(p + 8) >= 0)
    {
        *(unsigned char *)(p + 8) = *(unsigned char *)(p + 8) + 2;
        *(unsigned char *)(p + 9) = *(unsigned char *)(p + 9) + 2;
        *(unsigned char *)(p + 10) = *(unsigned char *)(p + 10) + 2;
    }
}

void func_80124F74(Spr *s, int off)
{
    char *c = (char *)(off + 0x28000);
    unsigned *p = *(unsigned **)(c + 0x6F2C);
    unsigned *ot = *(unsigned **)(c + 0x6F28);

    p[1] = ((s->b << 16) | (s->g << 8) | s->r) | 0x2C000000;
    p[2] = (s->y << 16) | s->x;
    p[3] = (s->tpage << 16) | (s->v << 8) | s->u;
    p[4] = (s->y << 16) | (s->x + s->w);
    p[5] = (s->clut << 16) | (s->v << 8) | (s->u + s->uw - 1);
    p[6] = ((s->y + s->h) << 16) | s->x;
    p[7] = ((s->v + s->vh - 1) << 8) | s->u;
    p[8] = ((s->y + s->h) << 16) | (s->x + s->w);
    p[9] = ((s->v + s->vh - 1) << 8) | (s->u + s->uw - 1);
    p[0] = ot[1] | 0x09000000;
    ot[1] = ((unsigned)p << 8) >> 8;
    *(unsigned **)(c + 0x6F2C) = p + 10;
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", D_80122468);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/game_801233E8", D_80122488);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_801250EC);

void func_80125258(char *arg)
{
    unsigned short *p = (unsigned short *)(arg + 0x2F650);
    char *q = arg + 0x28000;

    if (*(int *)(q + 0x6F30) != *(int *)D_80120000 - 1)
        return;

    p[0] = p[0] - 0x32;
    p[1] = p[1] + 0x1E;
    p[2] = p[2] + 0x64;
}

void func_801252B4(void *arg0)
{
    char *p = (char *)arg0 + 0x2F650;
    char *q = (char *)arg0 + 0x28000;
    u32 *pr = *(u32 **)(q + 0x6F2C);
    u32 *ot = *(u32 **)(q + 0x6F28);

    *(u32 *)(pr + 1) = ((*(u8 *)(p + 10) << 16) | (*(u8 *)(p + 9) << 8) | *(u8 *)(p + 8)) | 0x28000000;
    *(u32 *)(pr + 2) = (*(short *)(p + 2) << 16) | *(short *)(p + 0);
    *(u32 *)(pr + 3) = (*(short *)(p + 2) << 16) | (*(short *)(p + 0) + *(unsigned short *)(p + 4));
    *(u32 *)(pr + 4) = ((*(short *)(p + 2) + *(unsigned short *)(p + 6)) << 16) | *(short *)(p + 0);
    *(u32 *)(pr + 5) = ((*(short *)(p + 2) + *(unsigned short *)(p + 6)) << 16) | (*(short *)(p + 0) + *(unsigned short *)(p + 4));
    *(u32 *)(pr + 0) = 0x05000000 | *(u32 *)(ot + 1);
    *(u32 *)(ot + 1) = ((u32)pr << 8) >> 8;
    *(u32 **)(q + 0x6F2C) = pr + 6;
}

void func_8012539C(short *a0)
{
    a0[0] = 0x46;
    a0[1] = 0x96;
    a0[2] = 0x1F4;
    a0[3] = 2;
    *(unsigned char *)&a0[4] = 0xFF;
    *(unsigned char *)&a0[4] + 1;
    ((unsigned char *)a0)[9] = 0xF0;
    ((unsigned char *)a0)[10] = 0xF0;
    *(int *)&a0[6] = 0;
}

void func_801253D8(void *arg)
{
    unsigned char *p = (unsigned char *)arg + 0x2F660;
    unsigned char c = p[8];
    char *q;

    if (c < 0xFE) {
        p[8] = c + 2;
        p[9] += 2;
        p[10] += 2;
    } else if (c == 0xFE) {
        p[8] = c + 1;
        p[9] += 1;
        p[10] += 1;
    }

    q = (char *)arg + 0x28000;
    if (*(int *)(q + 0x6F38) == 0 && p[8] == 0xFF) {
        *(int *)(q + 0x6F38) = 1;
    }
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/game_801233E8", func_80125478);

void func_80125578(short *a0)
{
    a0[0] = 0;
    a0[1] = 0;
    a0[2] = 0x280;
    a0[3] = 0x1E0;
    *(unsigned char *)&a0[4] = 0;
    *((unsigned char *)&a0[4] + 1) = 0;
    *((unsigned char *)&a0[4] + 2) = 0;
    *(int *)&a0[6] = 0;
}
