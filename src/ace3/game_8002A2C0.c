#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"
#include "psyq/libgte.h"
#include "psyq/inline_c.h"

/* Used by this file alone; defined in another (a common in commons.c). */
Unk800BCBBC *D_800BCBBC;
Unk800BCBAC *D_800BCBAC;
extern SpuCommonAttr D_800C5800[];
extern char D_800C6620[];
extern short D_800B0500[];
extern short D_8001B4B4[];
/* The target reaches these bytes with %gp_rel, so they must be small-data
   objects known to this compilation unit, not mere extern declarations
   (which gcc 2.7.2 addresses with lui/%lo). Tentative definitions put them
   in .sbss and give the $gp-relative form without emitting text bytes. */
u8 D_800BCEA1;
u8 D_800BCEA2;
u8 D_800BCEA3;
extern Unk800C65F0 D_800C65F0;
extern Unk800C5A10 D_800C5A10[];
extern s16 D_800104AC[];
extern s16 D_8001A4B0[];
Unk800BCE94 D_800BCE94;
extern Unk800B03AC D_800B03AC[];
Unk800BCE88 *D_800BCE88;
s32 D_800BCE90;
u8 D_800BCE8C;
u8 D_800BCE8E;
u8 D_800BCE8F;
extern int D_800C65F4[];
extern Ent92 D_800C6630[];
Unk800BCBA8 *D_800BCBA8;
int *D_800BCBB4;
extern Unk6570 D_800C6570[32];
unsigned char D_800BCE98;
unsigned char D_800BCE99;
unsigned char D_800BCEA0;
unsigned char D_800BCEA4;
unsigned char D_800BCEA5;
unsigned char D_800BCEA6;

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8002A2C0", D_8001038C);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8002A2C0", D_800103D8);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8002A2C0", D_800103F8);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8002A2C0", D_80010414);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8002A2C0", D_80010430);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8002A2C0", D_80010464);

#include "psyq/libcd.h"

extern void func_8002B428(void);
extern s32 func_8002B094(void *);
extern s32 func_8002B194(u_char *r);
extern s32 func_8002AE0C(void);

void func_8002A2C0(void)
{
    s32 r, s, q;

    switch (D_800BCBA8->f0) {
    case 0:
        if (*(u_char *)&D_800BCBA8->f28 & 0x10) {
            D_800BCBA8->fC = 4;
            func_8002B428();
        } else {
            r = 0;
            s = CdSync(1, (u_char *)&D_800BCBA8->f28);
            if (D_800BCBAC->f4) {
                r = D_800BCBAC->f4(s);
            }
            if (D_800BCBAC->f0 & 0x10) {
                if (r == 0) {
                    if (D_800BCBAC->f30-- <= 0) {
                        D_800BCBAC->f20 = 0xFF;
                        D_800BCBAC->f0 = (D_800BCBAC->f0 | 0x20) & ~0x10;
                        CdControlF(9, 0);
                    }
                }
            }
        }
        break;
    case 1:
        break;
    case 2:
        if (func_8002B094(&D_800BCBA8->f28) == 1) {
            D_800BCBA8->f0 = 3;
            D_800BCBA8->f4 = 0;
        }
        break;
    case 3:
        q = func_8002B194((u_char *)&D_800BCBA8->f28);
        if (q < 0) {
            D_800BCBA8->f0 = 2;
            D_800BCBA8->f4 = 0;
        } else if (q == 1) {
            D_800BCBA8->f0 = 4;
            D_800BCBA8->f4 = 0;
        }
        break;
    case 4:
        if (*(u_char *)&D_800BCBA8->f28 & 0x10) {
            func_8002B428();
        } else {
            q = func_8002AE0C();
            if (q == 1) {
                D_800BCBA8->f0 = 0;
                D_800BCBA8->f4 = 0;
            } else if (q < 0) {
                D_800BCBA8->f0 = 2;
                D_800BCBA8->f4 = 0;
            }
        }
        break;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002A498);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002A79C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002ABE0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002AC3C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002ACD4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002AD90);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002AE0C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002B034);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002B094);

u8 D_800BCE74[4];
u8 D_800BCE71;

/* The CD stream state with the retry step, the tick it started at and the tick counter it reads. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    char pad10[0x10];
    s32 *f20;
} Unk8002B194;

#define RETRY ((Unk8002B194 *)D_800BCBA8)

s32 func_8002B194(u_char *r)
{
    if ((r[0] & 1) && (r[1] & 0x40)) {
        RETRY->fC = 5;
        return -1;
    }
    if ((r[0] & 4) && (r[1] & 4)) {
        RETRY->fC = 5;
        return -1;
    }
    if (r[0] & 0x10) {
        RETRY->f4 = 0;
        RETRY->fC = 4;
    }
    if (CdSync(1, r) != 2) {
        return 0;
    }
    switch (RETRY->f4) {
    case 0:
        if (~r[0] & 0x10) {
            RETRY->f4 = 1;
            RETRY->fC = 0;
            RETRY->f8 = *RETRY->f20;
        }
        goto ready; /* FAKE(goto): shares the ready query that state 1 ends with, which retail keeps in state 1 */
    case 1:
        if (RETRY->f8 + 0xB4 < *RETRY->f20) {
            RETRY->fC = 4;
            return -2;
        }
        if (r[0] & 2) {
            RETRY->f4 = 2;
        }
    ready:
        CdControlB(1, 0, r);
        return 0;
    case 2:
        if (CdControlB(0x13, 0, r)) {
            RETRY->f4 = 3;
        }
        break;
    case 3:
        D_800BCE74[0] = 0;
        D_800BCE74[1] = 2;
        D_800BCE74[2] = 0;
        D_800BCE74[3] = 0;
        if (CdControl(2, D_800BCE74, r)) {
            RETRY->f4 = 4;
        }
        break;
    case 4:
        if (CdControl(0x15, 0, r)) {
            RETRY->f4 = 5;
        }
        break;
    case 5:
        if (CdControl(1, 0, r)) {
            RETRY->f4 = 6;
        }
        break;
    case 6:
        D_800BCE71 = 0x80;
        if (CdControl(0xE, &D_800BCE71, r)) {
            RETRY->f4 = 7;
            RETRY->f8 = *RETRY->f20;
        }
        break;
    case 7:
        if (RETRY->f8 + 3 < *RETRY->f20) {
            return 1;
        }
        break;
    }
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002B428);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002B46C);

int func_8002B504(void)
{
    int v = D_800BCBA8->fC;
    if (v == 5)
        v = -1;
    return v;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002B528);

int func_8002B588(void)
{
    return D_800BCBAC->f0;
}

int func_8002B59C(void)
{
    return D_800BCBAC->f40;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002B5B0);

u32 func_8002B5FC(void)
{
    return D_800BCBAC->f18;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002B610);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002B6D0);

int func_8002B718(unsigned char *p) {
    int n;
    int stride;
    int i;

    stride = *D_800BCBB4;
    n = p[2];
    for (i = 0; i < n; i++) {
        if (p[0] != 2) {
            return 1;
        }
        p[0] = 0;
        p += stride;
    }
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002B760);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002B9EC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002BBE0);

int func_8002BCA4(void)
{
    if (D_800BCBAC->f20 != 0x40) {
        return 0;
    }
    return D_800BCBB4[13];
}

void func_8002BCD8(void) {
    int *v;
    func_8002B034((char *)D_800BCE60 + 0x20);
    v = (int *)D_800BCBBC;
    v[0x59] = 0xFF;
    v[0] = 0;
    v[1] = 0;
    v[0x52] = 0;
    v[0x58] = 0;
    v[0x5A] = 1;
    v[0x5B] = 0;
    v[0x5E] = 0;
}

void func_8002BD28(s32 arg0)
{
    D_800BCBBC->f160 = arg0;
}

void func_8002BD34(int a0)
{
    if (a0 < 0) {
        a0 = 0;
    }
    if (a0 > 0xFF) {
        a0 = 0xFF;
    }
    D_800BCBBC->f164 = a0;
}

void func_8002BD5C(void) {
    func_800299D8(D_800BCBBC->f164, D_800BCBBC->f160);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002BD88);

int func_8002BD9C(void) {
    return *(int *)((char *)D_800BCBBC + 0x164);
}

void func_8002BDB0(int arg0)
{
    char *p = (char *)D_800BCBBC;
    *(int *)(p + 0x168) = 1;
    *(int *)(p + 0x16C) = arg0;
}

s32 func_8002BDC4(void)
{
    return 1;
}

int func_8002BDCC(int *arg) {
    int r;
    D_800BCBBC->f174 = -1;
    r = func_8002AC3C(arg[1]);
    if (r != 0) {
        D_800BCBBC->f178 = 0;
    }
    return r;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002BE14);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002BEE4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002C1D4);

s32 func_8002C2E4(u8 *p)
{
    Unk800BCBBC *g = D_800BCBBC;
    s32 v, t, r;

    if (g->f178 != 0) {
        return 0;
    }
    switch (p[1]) {
    case 0:
        g->f170 = D_800BCE60->f20;
        p[1] = 1;
    case 1:
        t = 0x1000 - (((D_800BCE60->f20 - D_800BCBBC->f170) << 12) >> 6);
        if (t > 0x1000) {
            t = 0x1000;
        }
        if (t < 0) {
            t = 0;
        }
        v = (D_800BCBBC->f164 * t) >> 12;
        if (v < 5) {
            p[1] = 2;
            v = 0;
            D_800BCBBC->f164 = 0;
        }
        func_800299D8(v, D_800BCBBC->f160);
        return 0;
    case 2:
        r = func_8002AC3C(0);
        if (r != 0) {
            D_800BCBBC->f178 = 0;
        }
        return r;
    default:
        return 0;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002C41C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002C45C);

void func_8002C4DC(void)
{
    func_8002A2C0();
    if (D_800BCBBC->f148) {
        if (func_8002C45C(&D_800BCBBC->f14C)) {
            D_800BCBBC->f148 = 0;
        }
    } else if (D_800BCBBC->f0 < D_800BCBBC->f4) {
        if (func_8002C45C((char *)D_800BCBBC + ((D_800BCBBC->f0 & 0xF) * 20 + 8))) {
            D_800BCBBC->f0 = D_800BCBBC->f0 + 1;
        }
    }
}

int func_8002C580(int arg)
{
    if (arg != 0) {
        return D_800BCBBC->f4 - D_800BCBBC->f0;
    }
    while (D_800BCBBC->f4 != D_800BCBBC->f0) {
        func_8002C4DC();
        VSync(0);
    }
    return 0;
}

int func_8002C5E0(int arg) {
    int r = func_8002995C(arg);

    if (arg & 0x800) {
        unsigned int w = *(unsigned int *)r;
        return (w & 0x7FFFF) << ((w >> 24) & 7);
    }
    return (*(int *)r & 0x7FFFF) << 2;
}

int func_8002C63C(int *a0, int a1) {
    int sum = 0;
    int i = 0;

    while (i < a1) {
        sum += func_8002C5E0(*a0++);
        i++;
    }
    return sum;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002C6A8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002C6F4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002C71C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002C7AC);

void func_8002C82C(int *p, int n, int carry, int arg)
{
    int i = 0;
    int cnt;

    n = n - 1;
    if (n > 0) {
        cnt = n;
        do {
            int old = *p;
            *p = carry;
            p++;
            carry = ((int (*)(int, int, int))func_8002C7AC)(old, carry, 0);
            i++;
        } while (i < cnt);
    }
    {
        int old = *p;
        *p = carry;
        ((int (*)(int, int, int))func_8002C7AC)(old, carry, arg);
    }
}

void func_8002C8B8(int a0, int a1, void (*fn)(void))
{
    func_8002C7AC(a0, (s32 **)a1, fn);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002C8D8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002C928);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002C980);

s32 func_8002CA2C(u32 *arg0)
{
    u32 base = D_800BCBBC->f17C;
    u32 end = D_800BCBBC->f180;
    u32 cur = func_8002B5FC();
    u32 pos;
    u32 len;
    s32 ret;

    if (arg0 != 0) {
        *arg0 = cur;
    }
    pos = cur - base;
    len = end - base;
    pos >>= 2;
    len >>= 2;
    if (len != 0) {
        ret = (pos << 12) / len;
    } else {
        ret = 0;
    }
    if (ret < 0) {
        ret = 0;
    }
    if (ret > 0x1000) {
        ret = 0x1000;
    }
    return ret;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002CAD0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002CAE4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002CB58);

int func_8002CBA4(void)
{
    return ((unsigned)*(int *)func_8002995C() >> 29) & 3;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002CBCC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002CC44);

s32 func_8002CD24(void)
{
    u8 flags;
    u8 *q;
    s32 i;

    flags = 0;
    q = (u8 *)&D_800BCE94;
    for (i = 0; i < 3; i++) {
        if (q[i] == D_800BCE88->f7[i]) {
            if (D_800BCE88->fA[i] < D_800B03AC[D_800BCE88->f0].fE * 30) {
                if (~D_800BCE60->f0 & 0x20000000) {
                    D_800BCE88->fA[i]++;
                }
            } else {
                flags++;
            }
        } else {
            D_800BCE88->f7[i] = q[i];
            D_800BCE88->f4[i] = q[i];
            flags = (i == 0) << 7;
            D_800BCE88->fA[i] = 0;
        }
    }
    if (flags == 3) {
        for (i = 0; i < 3; i++) {
            D_800BCE88->f4[i] = 0;
        }
    } else if (flags & 0x80) {
        for (i = 1; i < 3; i++) {
            D_800BCE88->f4[i] = 0;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002CE70);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002D10C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002D330);

u_long *func_8002D3F4(u_long *arg0, u_long *arg1)
{
    s32 v;
    u32 m;

    if (func_8002C980(&v, 0)) {
        if (v != -1 && D_800BCE90 != v) {
            ((u8 *)&D_800BCE94)[0] = (u32)v >> 25;
            ((u8 *)&D_800BCE94)[1] = (v >> 18) & 0x7F;
            ((u8 *)&D_800BCE94)[2] = (v >> 11) & 0x7F;
            D_800BCE8E = (v >> 5) & 0x3F;
            D_800BCE8F = (v >> 2) & 7;
        }
        D_800BCE90 = v;
    }
    func_8002CD24();
    m = D_800BCE88->f0;
    if (m < 2 || m == 7 || m == 10 || m == 9) {
        if (D_800BCE60->f39C != 1) {
            return arg1;
        }
    }
    if (D_800BCE8C != 1) {
        return arg1;
    }
    if (D_800BCE88->f0 == 9) {
        return func_8002D330(arg0, arg1);
    } else if (D_800BCE88->f0 != 10) {
        return func_8002CE70(arg0, arg1);
    } else {
        return func_8002D10C(arg0, arg1);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002D544);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002D560);

s32 func_8002D6E0(void)
{
    return 0;
}

void func_8002D6E8(void)
{
    SsUtReverbOff();
    SpuSetTransferStartAddr(0x1010);
    SpuWrite0(0x7EFF0);
}

void func_8002D71C(void)
{
    SpuStart();
}

void func_8002D73C(void)
{
    SpuQuit();
}

void func_8002D75C(void) {
    func_8002E604();
    func_8002D79C(0);
    func_8002F140();
    func_8002DA20();
    func_8002F254();
}

void func_8002D79C(int arg)
{
    int volume;

    D_800C5800->mask = 0x3C3;
    D_800C5800->mvol.left = 0x3FFF;
    D_800C5800->mvol.right = 0x3FFF;
    if (arg != 0)
        D_800C5800->cd.mix = 1;
    else
        D_800C5800->cd.mix = 0;
    D_800C5800->cd.reverb = 0;
    volume = D_800BCE60->f399 >> 1;
    D_800C5800->cd.volume.right = volume;
    D_800C5800->cd.volume.left = volume;
    SpuSetCommonAttr(D_800C5800);
}

void func_8002D80C(short arg)
{
    D_800C5800->mask = 3;
    D_800C5800->mvol.left = arg;
    D_800C5800->mvol.right = arg;
    SpuSetCommonAttr(D_800C5800);
}

void func_8002D844(int a) {
    SpuCommonAttr *p = D_800C5800;

    p->mask = 0xC0;
    a = a << 6;
    p->cd.volume.right = a;
    p->cd.volume.left = a;
    SpuSetCommonAttr(p);
}

void func_8002D880(int a0)
{
    D_800C5800->mask = 0x200;
    if (a0 != 0) {
        D_800C5800->cd.mix = 1;
    } else {
        D_800C5800->cd.mix = 0;
    }
    SpuSetCommonAttr(D_800C5800);
}

void func_8002D8C8(int a0)
{
    SpuCommonAttr *p;

    D_800C5800->mask = 0x100;
    p = D_800C5800;
    if (a0)
        p->cd.reverb = 1;
    else
        p->cd.reverb = 0;
    SpuSetCommonAttr(D_800C5800);
}

void func_8002D910(int addr, unsigned long *buf, unsigned long size)
{
    SpuSetTransferMode(1);
    SpuSetTransferStartAddr(addr);
    SpuRead(buf, size);
    SpuIsTransferCompleted(1);
}

int func_8002D96C(int a)
{
    u8 *p = (u8 *)a;
    Unk800C5A10 *src;
    int i;

    src = (Unk800C5A10 *)(p + 0xC);
    for (i = 0; i < p[1]; i++) {
        D_800C5A10[p[0] + i] = src[i];
    }
    func_8002D910(*(int *)(p + 4),
                  (unsigned long *)(a + (*(short *)(p + 2) << 2)),
                  *(int *)(p + 8));
}

void func_8002DA20(void)
{
    D_800C65F0.f0 = 1;
    D_800C65F0.f4 = 3;
    D_800C65F0.f8 = 0x1999;
    D_800C65F0.fA = 0x1999;
    SpuSetReverbModeParam(&D_800C65F0);
}

void func_8002DA60(void)
{
    int attr[5];

    attr[0] = 1;
    attr[1] = 0;
    SpuSetReverbModeParam(attr);
    SpuSetReverb(0);
}

void func_8002DA94(void)
{
    SpuClearReverbWorkArea(D_800C65F0.f4);
    D_800C65F0.f0 = 6;
    SpuSetReverbDepth(&D_800C65F0);
    SpuSetReverb(1);
    SpuSetReverbVoice(1, 0xFFFFFF);
}

void func_8002DAF4(void)
{
    struct {
        unsigned long mask;
        long mode;
        short left;
        short right;
        long delay;
        long feedback;
    } rev;

    rev.mask = 6;
    rev.left = 0;
    rev.right = 0;
    SpuSetReverbDepth(&rev);
    SpuSetReverb(0);
    SpuSetReverbVoice(0, 0xFFFFFF);
    SpuClearReverbWorkArea(D_800C65F4[0]);
}

int func_8002DB4C(int a0)
{
    int c;

    if ((unsigned)(a0 - 0x2E) < 4)
        func_8002DBE0(a0);
    c = *(u8 *)&D_800C5A10[a0];
    if (c != 0xFF || (c = func_8002DD38()) != 0xFF) {
        func_8002E514(a0, c);
        return c;
    }
    return 0xFF;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002DBE0);

int func_8002DC7C(int a0, int a1)
{
    if (a1 == 0xFF)
        return a1;
    func_8002E514(a0, a1);
    return a1;
}

int func_8002DCB0(int arg0)
{
    int v;

    v = func_8002DD38();
    if (v == 0xFF)
        return 0xFF;
    func_8002E514(arg0, v);
    return v;
}

int func_8002DCF8(int c) {
    int i;
    for (i = 12; i < 0x18; i++) {
        if (((unsigned char *)D_800C5830)[i * 0x14] == c) {
            return i;
        }
    }
    return 0xFF;
}

int func_8002DD38(void)
{
    int i;

    for (i = 12; i < 0x18; i++) {
        if (D_800C5830[i].b == 0) {
            D_800C5830[i].b = 2;
            return i;
        }
    }
    return 0xFF;
}

int func_8002DD7C(int a0)
{
    if (a0 == 0xFF)
        return 0xFF;
    return D_800C5830[a0].b;
}

int func_8002DDA8(s32 idx)
{
    u8 *p;

    if ((unsigned)idx >= 24)
        return 0xFF;
    p = (u8 *)D_800C5830 + idx * 20;
    p[1] = 2;
    return idx;
}

void func_8002DDE0(void)
{
    int i;

    for (i = 0; i < 0x18; i++)
        func_8002E5B4(i);

    SpuSetKey(0, 0xFFFFFF);
}

int func_8002DE24(int idx, short val)
{
    char *base;
    char *p;
    unsigned char b;

    if ((unsigned)idx >= 0x18)
        return 0xFF;
    base = (char *)D_800C5830;
    p = base + idx * 20;
    b = p[1];
    *(short *)(p + 0xC) = val;
    p[1] = b | 0x10;
    return idx;
}

short func_8002DE68(int idx)
{
    return D_800C5A10[idx].f8;
}

int func_8002DE8C(int idx, unsigned short *a1, unsigned short *a2)
{
    Unk800C5A10 *base = D_800C5A10;
    Unk800C5A10 *p = base + idx;
    *a1 = ((unsigned short *)p)[2];
    *a2 = ((unsigned short *)p)[3];
    return p->f8;
}

int func_8002DEC8(int idx, short x, short y)
{
    Unk8002DEC8 *p;

    if ((unsigned)idx >= 0x18)
        return 0xFF;
    if (x >= 0x4000)
        x = 0x3FFF;
    if (y >= 0x4000)
        y = 0x3FFF;
    p = (Unk8002DEC8 *)&D_800C5830[idx];
    p->x = x;
    p->y = y;
    p->b |= 0x10;
    return idx;
}

int func_8002DF40(unsigned i, int x, int y)
{
    char *p;
    int v;

    if (i < 0x18) {
        p = (char *)&D_800C5830[i];
        *(short *)(p + 0x12) = y;
        v = (x << 7) / 100;
        p[0x10] = v;
        return v;
    }
    return 0xFF;
}

void func_8002DF98(s32 idx)
{
    Unk8002DF98 attr;
    Unk8002DEC8 *p;
    s32 scale;
    s32 l;

    scale = D_800BCE60->f398;
    p = (Unk8002DEC8 *)&D_800C5830[idx];
    attr.voice = 1 << idx;
    attr.mask = 0x23;
    if (D_800BCE60->f39A & 1) {
        l = (abs(p->x) + abs(p->y)) * scale >> 9;
        l = (l * p->f11) >> 7;
        attr.volL = l;
        attr.volR = l;
    } else {
        l = (p->x * scale) >> 8;
        if (p->f11 == 0x80) {
            attr.volL = l;
        } else {
            attr.volL = (l * p->f11) >> 7;
        }
        l = (p->y * scale) >> 8;
        if (p->f11 == 0x80) {
            attr.volR = l;
        } else {
            attr.volR = (l * p->f11) >> 7;
        }
    }
    attr.note = p->fC;
    SpuSetVoiceAttr((SpuVoiceAttr *)&attr);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002E0D0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002E1F4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002E514);

int func_8002E5B4(int idx)
{
    struct S { unsigned char f0; char f1[3]; char pad[12]; unsigned char f10; unsigned char f11; short f12; };
    struct S *p;

    if (idx == 0xFF)
        return 0xFF;

    p = &((struct S *)D_800C5830)[idx];
    p->f0 = 0xFF;
    p->f1[0] = 0;
    p->f1[1] = 0;
    p->f10 = 0x80;
    p->f11 = 0x80;
    p->f12 = 0;
    p->f1[2] = 0;
    return idx;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002E604);

int func_8002E64C(int a0, int a1)
{
    int v;

    v = ((a0 & 0xFF00) >> 1) | (a0 & 0x7F);
    a1 += v;
    return (short)(((a1 & 0x7F80) << 1) | (a1 & 0x7F));
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002E67C);

s32 func_8002E6DC(void *a0, s32 *a1, VECTOR *a2)
{
    MATRIX m;
    VECTOR v;
    VECTOR out;
    s32 d;
    s32 t;

    d = func_80083DFC(a1, a2);
    if (((Unk8002E8DC *)a0)->f0 == 0 || ((Unk8002E8DC *)a0)->f0 == 0x100000) {
        ((Unk8002E8DC *)a0)->f4 = 0;
    } else {
        ((Unk8002E8DC *)a0)->f4 = ((Unk8002E8DC *)a0)->f0 - d;
    }
    t = ((Unk8002E8DC *)a0)->f4;
    if (t < 0) {
        t = -t;
    }
    if (t >= 0x12D) {
        ((Unk8002E8DC *)a0)->f4 = 0;
    }
    ((Unk8002E8DC *)a0)->f0 = d;
    func_800308F0((SVECTOR *)(a1 + 4), &m);
    v.vx = (a2->vx - a1[0]) >> 12;
    v.vy = (a2->vy - a1[1]) >> 12;
    v.vz = (a2->vz - a1[2]) >> 12;
    ApplyMatrixLV(&m, &v, &out);
    ((Unk8002E8DC *)a0)->f8 = func_80030D54(out.vz, out.vx) & 0x3FFF;
    if (out.vz >= 0) {
        ((Unk8002E8DC *)a0)->fA += 0x100;
    } else {
        ((Unk8002E8DC *)a0)->fA -= 0x100;
    }
    if (((Unk8002E8DC *)a0)->fA > 0x400) {
        ((Unk8002E8DC *)a0)->fA = 0x400;
    } else if (((Unk8002E8DC *)a0)->fA < -0x400) {
        ((Unk8002E8DC *)a0)->fA = -0x400;
    }
}

void func_8002E834(void *a0)
{
    *(int *)(a0 + 4) = 0;
    *(int *)(a0 + 0) = 0x100000;
    *(short *)(a0 + 8) = 0;
    *(short *)(a0 + 0xA) = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002E84C);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8002A2C0", D_800104AC);

s32 func_8002E8DC(s32 idx, void *arg)
{
    Unk8002DEC8 *p;
    s32 x, a, lim, px, py;

    if (idx == 0xFF) {
        return 0xFF;
    }
    p = (Unk8002DEC8 *)&D_800C5830[idx];
    p->b |= 0x10;
    x = p->x;
    a = (((Unk8002E8DC *)arg)->f8 >> 1) & 0x3FFF;
    px = x * D_800104AC[a];
    py = x * D_800104AC[a + 0x1000];
    p->x = px >> 14;
    p->y = py >> 14;
    if (p->x < 0) {
        p->x = -p->x;
    }
    if (p->y < 0) {
        p->y = -p->y;
    }
    lim = 0x4000 - (((Unk8002E8DC *)arg)->f0 << 6);
    if (lim < 0) {
        lim = 0;
    }
    x = (x * lim) >> 14;
    if (p->x < x) {
        p->x = x;
    }
    if (p->y < x) {
        p->y = x;
    }
    if (p->x >= 0x4000) {
        p->x = 0x3FFF;
    }
    if (p->y >= 0x4000) {
        p->y = 0x3FFF;
    }
    return idx;
}

int func_8002EA24(int idx, int a1)
{
    char *p;
    unsigned short h;

    if (idx == 0xFF) return 0xFF;
    p = (char *)&D_800C5830[idx];
    p[1] |= 0x10;
    if (a1 < 0) {
        h = *(unsigned short *)(p + 4);
        h = -h;
        *(unsigned short *)(p + 4) = h;
    }
    return idx;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002EA74);

int func_8002EC48(int idx, int *arg) {
    char *s0;
    int v1;

    if (idx == 0xFF) return idx;
    s0 = (char *)D_800C5830 + idx * 20;
    *(unsigned char *)(s0 + 1) |= 0x10;
    v1 = ((arg[1] + 0x470) * 0x200) / 0x8E0;
    if (v1 < 0) v1 = 0;
    if (v1 >= 0x200) v1 = 0x1FF;
    *(short *)(s0 + 0xC) = func_8002E64C(*(short *)(s0 + 0xE), D_800B0500[v1]);
    return idx;
}

void func_8002ED08(u8 *p, u8 a, u8 b, s16 c, u8 d)
{
    int t;

    t = 0xFF;
    p[0] = 0;
    p[1] = a;
    p[2] = b;
    *(s16 *)(p + 4) = c;
    p[3] = t;
    p[6] = d;
}

u8 func_8002ED2C(void *a_, void *b_)
{
    Unk8002E8DC *a = a_;
    Unk800BCFA0 *b = b_;
    u8 t;

    if (b->f0 == 0 && (u32)a->f0 < b->f4) {
        t = b->f6;
        if (t < a->f4) {
            b->f0 = 1;
            if (a->fA >= 0) {
                b->f3 = func_8002DCB0(b->f1);
            } else {
                b->f3 = func_8002DCB0(b->f2);
            }
        } else if ((t >> 1) < a->f4) {
            b->f0 = 1;
            b->f3 = func_8002DB4C(rand() % 3 + 10);
        }
        func_8002F0D4(b->f3, -(rand() & 0x3FF));
    }
    if (b->f0 == 1) {
        if (b->f3 != 0xFF) {
            if (D_800C5830[b->f3].b == 0) {
                b->f3 = 0xFF;
                b->f0 = 0;
            }
        }
    }
    return b->f3;
}

void func_8002EE7C(u8 *arg0, u8 arg1)
{
    arg0[0] = 0;
    arg0[1] = arg1;
}

void func_8002EE88(unsigned char *a0, unsigned char a1, unsigned char a2)
{
    unsigned char v = a0[0];
    a0[2] = a1;
    *(short *)(a0 + 4) = a2;
    *(short *)(a0 + 8) = 0;
    a0[0] = v | 1;
}

void func_8002EEA8(u8 *a0, u8 a1, unsigned short a2)
{
    unsigned char v = a0[0];
    a0[3] = a1;
    *(short *)(a0 + 6) = a2 & 0xFF;
    *(short *)(a0 + 0xA) = 0;
    a0[0] = v | 2;
}

int func_8002EEC8(EffA *p)
{
    EffB *q;

    if (p->idx == 0xFF)
        return 0xFF;
    q = (EffB *)((char *)D_800C5830 + p->idx * 20);
    if (p->flags & 1) {
        int t = ((p->c << 14) / p->n1);
        int d = (D_800104AC[t & 0x3FFF] * p->a) >> 14;
        q->f4 += d;
        q->f6 += d;
        if (q->f4 >= 0x4000)
            q->f4 = 0x3FFF;
        if (q->f6 >= 0x4000)
            q->f6 = 0x3FFF;
        if (q->f4 < 0)
            q->f4 = 0;
        if (q->f6 < 0)
            q->f6 = 0;
        p->c++;
        if (!(p->c < p->n1))
            p->c = 0;
    }
    if (p->flags & 2) {
        int t = ((p->d << 14) / p->n2);
        int m = D_800104AC[t & 0x3FFF] * p->b;
        q->fc = func_8002E64C(q->fc, (m << 2) >> 16);
        p->d++;
        if (!(p->d < p->n2))
            p->d = 0;
    }
    return p->idx;
}

int func_8002F0D4(int id, int arg)
{
    short a1 = arg;
    struct { char pad[1]; unsigned char b; char pad2[10]; short s; } *p;
    int v;

    if (id == 0xFF)
        return id;
    p = (void *)&D_800C5830[id];
    p->b |= 0x10;
    v = func_8002E64C(p->s, a1);
    p->s = v;
    return id;
}

void func_8002F140(void)
{
    int i;

    for (i = 0; i < 8; i++)
        func_8002F178(i);
}

void func_8002F178(int i)
{
    D_800C6550[i].f0 = 0xFF;
    D_800C6550[i].f2 = -1;
}

int func_8002F19C(unsigned char a0, short a1)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (D_800C6550[i].f2 == -1) {
            D_800C6550[i].f0 = a0;
            D_800C6550[i].f2 = a1;
            return i;
        }
    }
    return -1;
}

void func_8002F1E0(void)
{
    int i;

    for (i = 0; i < 8; i++) {
        int t = D_800C6550[i].f2;
        unsigned short u = D_800C6550[i].f2;
        if (t >= 0 && (D_800C6550[i].f2 = u - 1) == 0) {
            func_8002DB4C(D_800C6550[i].f0);
            func_8002F178(i);
        }
    }
}

void func_8002F254(void)
{
    int i;

    D_800BCE98 = 0;
    D_800BCE99 = 0;
    for (i = 0; i < 32; i++) {
        D_800C6570[i].a = 0xFF;
        D_800C6570[i].b = 0xFF;
        D_800C6570[i].c = -1;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002F294);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002F2CC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002F3C0);

void func_8002F460(s32 a0, void *a1, s32 a2)
{
    VECTOR v;
    int h;
    unsigned char t = a2;
    void *p = a1;

    h = func_8002DBE0(a0);
    if (h != 0xFF) {
        func_8002E6DC(&v, (s32 *)((char *)D_800BCE54->f28 + 4), p);
        func_8002E84C(h, &v, t);
        func_8002E8DC(h, &v);
        func_8002EA24(h, ((short *)&v)[5]);
        func_8002F0D4(h, (rand() & 0x3FF) - 0x200);
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002F500);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002F620);

void func_8002F6E4(int idx, int val)
{
    D_800C6630[idx].f = val;
}

extern unsigned char D_800B0964[];

void func_8002F70C(int a0, int a1)
{
    unsigned short v;

    v = D_800BCE5C[a1]->f48;
    if (v < 0x30) {
        D_800C6630[a0].f4 = D_800B0964[v & 0x3F];
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002F770);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_8002F9AC);

void func_800300E0(unsigned char a0, short *p1, short *p2, int a3)
{
    int dx, dy;
    int m = -a3;

    dx = p1[0] - p2[0];
    if (dx < m)
        dx = m;
    if (a3 < dx)
        dx = a3;
    dx += p2[0];
    dy = p1[1] - p2[1];
    if (dy < m)
        dy = m;
    if (a3 < dy)
        dy = a3;
    dy += p2[1];
    func_8002DEC8(a0, (short)dx, (short)dy);
}

void func_80030178(void)
{
    D_800BCEA3 = 0xFF;
    D_800BCEA2 = 0xFF;
    D_800BCEA1 = 0xFF;
    D_800BCEA5 = 0x54;
    D_800BCEA0 = 0;
    D_800BCEA4 = 0;
    D_800BCEA6 = 0x55;
}

void func_800301A8(void)
{
    func_8002DDA8(D_800BCEA1);
    func_8002DDA8(D_800BCEA2);
    func_8002DDA8(D_800BCEA3);
    D_800BCEA3 = 0xFF;
    D_800BCEA2 = 0xFF;
    D_800BCEA1 = 0xFF;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_800301F0);

int func_80030464(void)
{
    func_80030178();
    func_8002F500(2);
    return 0;
}

int func_8003048C(void)
{
    func_800301A8();
    func_8002F620();
    func_8002DDE0();
    func_8002F140();
    func_8002F254();
    return 0;
}

int func_800304CC(void)
{
    func_8002F620();
    return 0;
}

s32 func_800304EC(void)
{
    return 0;
}

int func_800304F4(void)
{
    int *p = (int *)D_800C6620;

    func_8002F500(2);
    p[2] = 0;
    p[1] = 0;
    p[0] = 0;
    return 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_80030528);

int func_80030750(void)
{
    func_8002DDE0();
    func_8002F620();
    return 0;
}

void func_80030778(SVECTOR *arg0, MATRIX *arg1)
{
    int x;
    int y;
    int z;
    int cx;
    int cz;
    int sy;
    int sz;
    int sx;
    int cy;
    int m02;
    int m10;
    int m11;
    int cysz;
    int cycz;
    int m22;
    int sycz;
    int sysz;
    int p;
    int q;
    int r;
    int u;
    int v;
    int w;
    int k;

    x = (u16)arg0->vx;
    z = (u16)arg0->vz;
    y = (u16)arg0->vy;
    cx = D_800104AC[(x & 0x3FFF) + 0x1000];
    cz = D_800104AC[(z & 0x3FFF) + 0x1000];
    sy = D_800104AC[y & 0x3FFF];
    sz = D_800104AC[z & 0x3FFF];
    gte_mtc2(cx, 8);
    gte_mtc2(sy, 9);
    gte_mtc2(sz, 10);
    gte_mtc2(cz, 11);
    sx = D_800104AC[x & 0x3FFF];
    gte_gpf0_b();
    cy = D_800104AC[(y & 0x3FFF) + 0x1000];
    gte_mfc2(m02, 25);
    gte_mfc2(m10, 26);
    gte_mfc2(m11, 27);
    gte_mtc2(cy, 8);
    gte_mtc2(sz, 9);
    gte_mtc2(cz, 10);
    gte_mtc2(cx, 11);
    arg1->m[0][2] = m02 >> 16;
    gte_gpf0_b();
    m10 >>= 16;
    m11 >>= 16;
    arg1->m[1][0] = m10;
    arg1->m[1][1] = m11;
    gte_mfc2(cysz, 25);
    gte_mfc2(cycz, 26);
    gte_mfc2(m22, 27);
    gte_mtc2(sy, 8);
    gte_mtc2(cz, 9);
    gte_mtc2(sz, 10);
    arg1->m[2][2] = m22 >> 16;
    gte_gpf0_b();
    q = cycz >> 14;
    arg1->m[1][2] = -sx >> 2;
    p = cysz >> 14;
    gte_mfc2(sycz, 25);
    gte_mfc2(sysz, 26);
    gte_mtc2(sx, 8);
    r = sycz >> 14;
    gte_mtc2(r, 9);
    gte_mtc2(p, 10);
    gte_mtc2(q, 11);
    gte_gpf0();
    gte_mfc2(u, 25);
    gte_mfc2(v, 26);
    gte_mfc2(w, 27);
    gte_mtc2(sx, 8);
    r = sysz >> 14;
    gte_mtc2(r, 9);
    arg1->m[0][1] = (u - cysz) >> 16;
    gte_gpf0_b();
    arg1->m[2][0] = (v - sycz) >> 16;
    arg1->m[2][1] = (sysz + w) >> 16;
    gte_mfc2_n(k, 25);
    arg1->m[0][0] = (cycz + k) >> 16;
}

void func_800308F0(SVECTOR *arg0, MATRIX *arg1)
{
    int x;
    int y;
    int z;
    int cx;
    int cz;
    int sy;
    int sz;
    int sx;
    int cy;
    int m02;
    int m10;
    int m11;
    int cysz;
    int cycz;
    int m22;
    int sycz;
    int sysz;
    int p;
    int q;
    int r;
    int u;
    int v;
    int w;
    int k;

    x = (u16)arg0->vx;
    z = (u16)arg0->vz;
    y = (u16)arg0->vy;
    cx = D_800104AC[(x & 0x3FFF) + 0x1000];
    cz = D_800104AC[(z & 0x3FFF) + 0x1000];
    sy = D_800104AC[y & 0x3FFF];
    sz = D_800104AC[z & 0x3FFF];
    gte_mtc2(cx, 8);
    gte_mtc2(sy, 9);
    gte_mtc2(sz, 10);
    gte_mtc2(cz, 11);
    sx = D_800104AC[x & 0x3FFF];
    gte_gpf0_b();
    cy = D_800104AC[(y & 0x3FFF) + 0x1000];
    gte_mfc2(m02, 25);
    gte_mfc2(m10, 26);
    gte_mfc2(m11, 27);
    gte_mtc2(cy, 8);
    gte_mtc2(sz, 9);
    gte_mtc2(cz, 10);
    gte_mtc2(cx, 11);
    arg1->m[2][0] = m02 >> 16;
    gte_gpf0_b();
    m10 >>= 16;
    m11 >>= 16;
    arg1->m[0][1] = m10;
    arg1->m[1][1] = m11;
    gte_mfc2(cysz, 25);
    gte_mfc2(cycz, 26);
    gte_mfc2(m22, 27);
    gte_mtc2(sy, 8);
    gte_mtc2(cz, 9);
    gte_mtc2(sz, 10);
    arg1->m[2][2] = m22 >> 16;
    gte_gpf0_b();
    q = cycz >> 14;
    arg1->m[2][1] = -sx >> 2;
    p = cysz >> 14;
    gte_mfc2(sycz, 25);
    gte_mfc2(sysz, 26);
    gte_mtc2(sx, 8);
    r = sycz >> 14;
    gte_mtc2(r, 9);
    gte_mtc2(p, 10);
    gte_mtc2(q, 11);
    gte_gpf0();
    gte_mfc2(u, 25);
    gte_mfc2(v, 26);
    gte_mfc2(w, 27);
    gte_mtc2(sx, 8);
    r = sysz >> 14;
    gte_mtc2(r, 9);
    arg1->m[1][0] = (u - cysz) >> 16;
    gte_gpf0_b();
    arg1->m[0][2] = (v - sycz) >> 16;
    arg1->m[1][2] = (sysz + w) >> 16;
    gte_mfc2_n(k, 25);
    arg1->m[0][0] = (cycz + k) >> 16;
}

void func_80030A68(SVECTOR *arg0, MATRIX *arg1)
{
    int x;
    int y;
    int z;
    int cx;
    int cz;
    int sy;
    int sz;
    int sx;
    int cy;
    int m02;
    int m10;
    int m11;
    int cysz;
    int cycz;
    int m22;
    int sycz;
    int sysz;
    int p;
    int q;
    int r;
    int u;
    int v;
    int w;
    int k;

    x = (u16)arg0->vx;
    z = (u16)arg0->vz;
    y = (u16)arg0->vy;
    cx = D_800104AC[(x & 0x3FFF) + 0x1000];
    cz = D_800104AC[(z & 0x3FFF) + 0x1000];
    sy = D_800104AC[y & 0x3FFF];
    sz = D_800104AC[z & 0x3FFF];
    gte_mtc2(cx, 8);
    gte_mtc2(sy, 9);
    gte_mtc2(sz, 10);
    gte_mtc2(cz, 11);
    sx = D_800104AC[x & 0x3FFF];
    gte_gpf0_b();
    cy = D_800104AC[(y & 0x3FFF) + 0x1000];
    gte_mfc2(m02, 25);
    gte_mfc2(m10, 26);
    gte_mfc2(m11, 27);
    gte_mtc2(cy, 8);
    gte_mtc2(sz, 9);
    gte_mtc2(cz, 10);
    gte_mtc2(cx, 11);
    arg1->m[0][2] = m02 >> 14;
    gte_gpf0_b();
    m10 >>= 14;
    m11 >>= 14;
    arg1->m[1][0] = m10;
    arg1->m[1][1] = m11;
    gte_mfc2(cysz, 25);
    gte_mfc2(cycz, 26);
    gte_mfc2(m22, 27);
    gte_mtc2(sy, 8);
    gte_mtc2(cz, 9);
    gte_mtc2(sz, 10);
    arg1->m[2][2] = m22 >> 14;
    gte_gpf0_b();
    q = cycz >> 14;
    arg1->m[1][2] = -sx;
    p = cysz >> 14;
    gte_mfc2(sycz, 25);
    gte_mfc2(sysz, 26);
    gte_mtc2(sx, 8);
    r = sycz >> 14;
    gte_mtc2(r, 9);
    gte_mtc2(p, 10);
    gte_mtc2(q, 11);
    gte_gpf0();
    gte_mfc2(u, 25);
    gte_mfc2(v, 26);
    gte_mfc2(w, 27);
    gte_mtc2(sx, 8);
    r = sysz >> 14;
    gte_mtc2(r, 9);
    arg1->m[0][1] = (u - cysz) >> 14;
    gte_gpf0_b();
    arg1->m[2][0] = (v - sycz) >> 14;
    arg1->m[2][1] = (sysz + w) >> 14;
    gte_mfc2_n(k, 25);
    arg1->m[0][0] = (cycz + k) >> 14;
}

void func_80030BDC(SVECTOR *arg0, MATRIX *arg1)
{
    int x;
    int y;
    int z;
    int cx;
    int cy;
    int sy;
    int sz;
    int sx;
    int cz;
    int cxsz;
    int cxsy;
    int cxcy;
    int czcx;
    int czcy;
    int czsy;
    int szcy;
    int szsy;
    int p;
    int q;
    int r;
    int u;
    int v;
    int w;
    int k;

    x = (u16)arg0->vx;
    y = (u16)arg0->vy;
    z = (u16)arg0->vz;
    cx = D_800104AC[(x & 0x3FFF) + 0x1000];
    cy = D_800104AC[(y & 0x3FFF) + 0x1000];
    sy = D_800104AC[y & 0x3FFF];
    sz = D_800104AC[z & 0x3FFF];
    gte_mtc2(cx, 8);
    gte_mtc2(sz, 9);
    gte_mtc2(sy, 10);
    gte_mtc2(cy, 11);
    sx = D_800104AC[x & 0x3FFF];
    gte_gpf0_b();
    cz = D_800104AC[(z & 0x3FFF) + 0x1000];
    gte_mfc2(cxsz, 25);
    gte_mfc2(cxsy, 26);
    gte_mfc2(cxcy, 27);
    gte_mtc2(cz, 8);
    gte_mtc2(cx, 9);
    gte_mtc2(cy, 10);
    gte_mtc2(sy, 11);
    arg1->m[0][1] = -cxsz >> 14;
    gte_gpf0_b();
    arg1->m[2][0] = -cxsy >> 14;
    arg1->m[2][1] = sx;
    gte_mfc2(czcx, 25);
    gte_mfc2(czcy, 26);
    gte_mfc2(czsy, 27);
    gte_mtc2(sz, 8);
    gte_mtc2(cy, 9);
    gte_mtc2(sy, 10);
    arg1->m[2][2] = cxcy >> 14;
    gte_gpf0_b();
    r = czsy >> 14;
    czcx >>= 14;
    p = czcy >> 14;
    arg1->m[1][1] = czcx;
    gte_mfc2(szsy, 26);
    gte_mfc2(szcy, 25);
    q = szsy >> 14;
    gte_mtc2(sx, 8);
    gte_mtc2(r, 9);
    gte_mtc2(p, 10);
    gte_mtc2(q, 11);
    gte_gpf0();
    r = szcy >> 14;
    gte_mfc2(u, 25);
    gte_mfc2(v, 26);
    gte_mfc2(w, 27);
    gte_mtc2(sx, 8);
    gte_mtc2(r, 9);
    arg1->m[0][0] = (czcy - w) >> 14;
    gte_gpf0_b();
    arg1->m[1][0] = (szcy + u) >> 14;
    arg1->m[1][2] = (szsy - v) >> 14;
    gte_mfc2_n(k, 25);
    arg1->m[0][2] = (czsy + k) >> 14;
}

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8002A2C0", D_8001A4B0);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8002A2C0", D_8001B4B4);

int func_80030D54(int a0, int a1)
{
    int i = 0;
    int oct = 0;
    int flip = 0;
    int tbl[8] = { 0, 0x1000, 0x2000, 0x1000, 0x4000, 0x3000, 0x2000, 0x3000 };
    int v;

    if (a1 == 0 && a0 == 0) {
        return 0;
    }
    if (a0 < 0) {
        oct += 4;
        a0 = -a0;
        flip ^= 1;
    }
    if (a1 < 0) {
        oct += 2;
        a1 = -a1;
        flip ^= 1;
    }
    if (a0 < a1) {
        if (a1 != 0) {
            i = (a0 << 11) / a1;
        }
    } else {
        if (a1 != a0) {
            oct += 1;
            flip ^= 1;
        }
        if (a0 != 0) {
            i = (a1 << 11) / a0;
        }
    }
    v = D_8001A4B0[i];
    if (flip) {
        v = -v;
    }
    v += tbl[oct];
    if (v >= 0x2000) {
        v -= 0x4000;
    }
    return v;
}

int func_80030EB8(int a0)
{
    int a1;
    int t;

    a1 = a0;
    t = a0;
    if (t < 0)
        t = -t;
    if (t >= 0x4001)
        t = 0x4000;
    t = D_8001B4B4[t];
    if (a1 < 0)
        t = -t;
    return t;
}

void func_80030EF8(VECTOR *m, SVECTOR *r, VECTOR *v)
{
    MATRIX buf;

    func_80030A68(r, &buf);
    ApplyMatrixLV(&buf, m, v);
    v->vx = v->vx >> 2;
    v->vy = v->vy >> 2;
    v->vz = v->vz >> 2;
}

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8002A2C0", D_800234D8);

INCLUDE_RODATA("asm/jpn1/ace3/nonmatchings/game_8002A2C0", D_800234E8);


/* func_80030F64's two local initializers (the unit vectors it carries through
   the rotations), still assembly data: declared as arrays so their addresses
   are formed as for a local initializer. */
extern VECTOR D_800234D8[];
extern VECTOR D_800234E8[];
void func_80030BDC(SVECTOR *, MATRIX *);

#define ABS(v) ((v) >= 0 ? (v) : -(v))

/* Turns the orientation rot by the small rotation delta and writes the
   resulting angles back. Two reference vectors go through delta's matrix and
   then rot's; the new pitch and yaw come from the first, the roll from the
   second after undoing pitch and yaw, and all three are folded back into
   range. Near the poles (|pitch| close to 0x1000) small yaw and roll steps
   are doubled, up to three times. */
void func_80030F64(SVECTOR *rot, SVECTOR *delta)
{
    MATRIX m;
    SVECTOR sv;
    VECTOR a = D_800234D8[0];
    VECTOR b = D_800234E8[0];
    VECTOR va;
    VECTOR vb;
    s32 x;
    s32 y;
    s32 z;
    s32 r;

    sv.vx = delta->vx;
    sv.vy = delta->vy;
    sv.vz = delta->vz;
    if (ABS(rot->vx) > 0xF90 && ABS(sv.vx) < 8) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xF88 && ABS(sv.vy) < 8) {
        sv.vy <<= 1;
    }
    if (ABS(rot->vx) > 0xFC8 && ABS(sv.vx) < 12) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xFC0 && ABS(sv.vy) < 12) {
        sv.vy <<= 1;
    }
    if (ABS(rot->vx) > 0xFE0 && ABS(sv.vx) < 16) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xFDA && ABS(sv.vy) < 16) {
        sv.vy <<= 1;
    }
    func_80030A68(&sv, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&a, &va);
    ApplyRotMatrixLV(&b, &vb);
    func_80030A68(rot, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&va, &va);
    ApplyRotMatrixLV(&vb, &vb);
    vb.vx >>= 4;
    vb.vy >>= 4;
    vb.vz >>= 4;
    x = func_80030EB8(-va.vy >> 4);
    r = func_80030D54(-va.vx, va.vz);
    y = -r;
    sv.vx = -x;
    sv.vy = r;
    sv.vz = 0;
    func_80030BDC(&sv, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&vb, &vb);
    vb.vx >>= 2;
    vb.vy >>= 2;
    vb.vz >>= 2;
    z = func_80030D54(vb.vx, -vb.vy);
    if (x > 0x1000) {
        x = 0x2000 - x;
        y += 0x2000;
        z += 0x2000;
    }
    if (x < -0x1000) {
        x = -0x2000 - x;
        y += 0x2000;
        z += 0x2000;
    }
    if (y >= 0x2000) {
        y -= 0x4000;
    }
    if (y < -0x2000) {
        y += 0x4000;
    }
    if (z >= 0x2000) {
        z -= 0x4000;
    }
    if (z < -0x2000) {
        z += 0x4000;
    }
    rot->vx = x;
    rot->vy = y;
    rot->vz = z;
}

/* func_80030F64 with the result written to out instead of back to rot. */
void func_800313A8(SVECTOR *rot, SVECTOR *delta, SVECTOR *out)
{
    MATRIX m;
    SVECTOR sv;
    VECTOR a = D_800234D8[0];
    VECTOR b = D_800234E8[0];
    VECTOR va;
    VECTOR vb;
    s32 x;
    s32 y;
    s32 z;
    s32 r;

    sv.vx = delta->vx;
    sv.vy = delta->vy;
    sv.vz = delta->vz;
    if (ABS(rot->vx) > 0xF90 && ABS(sv.vx) < 8) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xF88 && ABS(sv.vy) < 8) {
        sv.vy <<= 1;
    }
    if (ABS(rot->vx) > 0xFC8 && ABS(sv.vx) < 12) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xFC0 && ABS(sv.vy) < 12) {
        sv.vy <<= 1;
    }
    if (ABS(rot->vx) > 0xFE0 && ABS(sv.vx) < 16) {
        sv.vx <<= 1;
    }
    if (ABS(rot->vx) > 0xFDA && ABS(sv.vy) < 16) {
        sv.vy <<= 1;
    }
    func_80030A68(&sv, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&a, &va);
    ApplyRotMatrixLV(&b, &vb);
    func_80030A68(rot, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&va, &va);
    ApplyRotMatrixLV(&vb, &vb);
    vb.vx >>= 4;
    vb.vy >>= 4;
    vb.vz >>= 4;
    x = func_80030EB8(-va.vy >> 4);
    r = func_80030D54(-va.vx, va.vz);
    y = -r;
    sv.vx = -x;
    sv.vy = r;
    sv.vz = 0;
    func_80030BDC(&sv, &m);
    gte_SetRotMatrix(&m);
    ApplyRotMatrixLV(&vb, &vb);
    vb.vx >>= 2;
    vb.vy >>= 2;
    vb.vz >>= 2;
    z = func_80030D54(vb.vx, -vb.vy);
    if (x > 0x1000) {
        x = 0x2000 - x;
        y += 0x2000;
        z += 0x2000;
    }
    if (x < -0x1000) {
        x = -0x2000 - x;
        y += 0x2000;
        z += 0x2000;
    }
    if (y >= 0x2000) {
        y -= 0x4000;
    }
    if (y < -0x2000) {
        y += 0x4000;
    }
    if (z >= 0x2000) {
        z -= 0x4000;
    }
    if (z < -0x2000) {
        z += 0x4000;
    }
    out->vx = x;
    out->vy = y;
    out->vz = z;
}

s32 func_800317F0(s32 *a0, VECTOR *a1, s16 *out)
{
    MATRIX m;
    VECTOR v;
    s32 x;
    s32 y;
    s32 z;
    s32 len;
    s32 a;
    s32 b;
    s32 sh;

    func_800308F0((SVECTOR *)(a0 + 4), &m);
    gte_SetRotMatrix(&m);
    x = (a0[0] - a1->vx) >> 12;
    y = (a0[1] - a1->vy) >> 12;
    z = (a0[2] - a1->vz) >> 12;
    a = x >= 0 ? x : -x;
    a += y >= 0 ? y : -y;
    a += z >= 0 ? z : -z;
    if (a > 0xAFFF) {
        len = 0x100000;
    } else {
        len = func_80083F40(x, y, z);
    }
    v.vx = x;
    v.vy = y;
    v.vz = z;
    ApplyRotMatrixLV(&v, &v);
    x = v.vx;
    y = v.vy;
    z = v.vz;
    a = (x >= 0 ? x : -x) + (z >= 0 ? z : -z);
    if (a > 0x57FFF) {
        b = 0x100000;
    } else {
        sh = 3;
        if (a <= 0xAFFF) {
            sh = 0;
        }
        b = func_80083F40(x >> sh, 0, z >> sh) << sh;
    }
    out[0] = func_80030D54(y, b);
    out[1] = -func_80030D54(x, -z);
    out[2] = -func_80030D54(x, y);
    if ((out[1] >= 0 ? out[1] : -out[1]) > 0x1000) {
        len = -len;
    }
    return len;
}

/* The angles from a0 (a position, then a rotation at +0x10) toward the point
   a1, taking only the first two of a0's own angles: the offset in 1/4096
   units goes through the inverse rotation, and pitch, yaw and a third angle
   come from func_80030D54. Returns the distance (0x100000 when out of range
   for the square root), negated when the yaw is past a quarter turn.
   func_800317F0 is the same with all three of a0's angles. */
s32 func_800319C8(s32 *a0, s32 *a1, s16 *out)
{
    MATRIX m;
    VECTOR v;
    SVECTOR sv;
    s32 x;
    s32 y;
    s32 z;
    s32 len;
    s32 a;
    s32 b;
    s32 sh;

    sv.vx = ((SVECTOR *)(a0 + 4))->vx;
    sv.vy = ((SVECTOR *)(a0 + 4))->vy;
    sv.vz = 0;
    func_800308F0(&sv, &m);
    gte_SetRotMatrix(&m);
    x = (a0[0] - a1[0]) >> 12;
    y = (a0[1] - a1[1]) >> 12;
    z = (a0[2] - a1[2]) >> 12;
    a = x >= 0 ? x : -x;
    a += y >= 0 ? y : -y;
    a += z >= 0 ? z : -z;
    if (a > 0xAFFF) {
        len = 0x100000;
    } else {
        len = func_80083F40(x, y, z);
    }
    v.vx = x;
    v.vy = y;
    v.vz = z;
    ApplyRotMatrixLV(&v, &v);
    x = v.vx;
    y = v.vy;
    z = v.vz;
    a = (x >= 0 ? x : -x) + (z >= 0 ? z : -z);
    if (a > 0x57FFF) {
        b = 0x100000;
    } else {
        sh = 3;
        if (a <= 0xAFFF) {
            sh = 0;
        }
        b = func_80083F40(x >> sh, 0, z >> sh) << sh;
    }
    out[0] = func_80030D54(y, b);
    out[1] = -func_80030D54(x, -z);
    out[2] = -func_80030D54(x, y);
    if ((out[1] >= 0 ? out[1] : -out[1]) > 0x1000) {
        len = -len;
    }
    return len;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_80031BB4);

void func_80031CD8(int *v, short *out)
{
    int a, b, c, x, y, z, s, shift, d, pitch, yaw, ax, az;

    a = v[0];
    b = v[1];
    c = v[2];
    x = a >> 12;
    y = b >> 12;
    z = c >> 12;
    s = abs(x) + abs(z);
    if (s <= 0xAFFFF) {
        ax = x;
        az = z;
        shift = 0;
        if (s > 0xB000) {
            ax = a >> 16;
            az = c >> 16;
            shift = 4;
        }
        d = func_80083F40(ax, 0, az) << shift;
    } else {
        d = 0x100000;
    }
    pitch = func_80030D54(-y, d);
    yaw = func_80030D54(x, z);
    if (pitch > 0x1000) {
        pitch = 0x2000 - pitch;
        yaw += 0x2000;
    }
    if (pitch < -0x1000) {
        pitch = -0x2000 - pitch;
        yaw += 0x2000;
    }
    if (yaw >= 0x2000) {
        yaw -= 0x4000;
    }
    if (yaw < -0x2000) {
        yaw += 0x4000;
    }
    out[0] = pitch;
    out[1] = yaw;
    out[2] = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_80031E08);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_80031E64);

void func_80031E9C(void) {
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_80031EA4);

void func_80031EDC(void)
{
    func_800798A8();
}

void func_80031EFC(void) {
    func_8002C71C(0);
}

void func_80031F1C(void) {
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_80031F24);

void func_80031F5C(void) {
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_80031F64);

void func_80031FA0(void) {
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_80031FA8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_80031FD8);

void func_80032008(void) {
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_80032010);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_80032040);

void func_80032070(void) {
}

void func_80032078(void) {
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8002A2C0", func_80032080);

void func_800323F8(s32 arg0)
{
    int i;
    int off;
    Unk800BCE4C **p;
    Unk800BCE4C *q;
    s32 v;

    func_80027538(arg0);
    i = 0;
    do {
        *(void **)((char *)D_800BCE54 + (off = i * 4) + 0x18) = func_80027410(0x4000);
        *(void **)((char *)D_800BCE54 + off + 0x20) = func_80027410(0x1B800);
        i++;
    } while (i < 2);

    i = 0;
    p = D_800BCE5C;
    do {
        q = *p;
        v = q->f0;
        if (!(~v & 0x4000))
            q->f0 = v | 0x2000;
        i++;
        p++;
    } while (i < 0x40);

    func_8007DB30();
}

void func_800324AC(u32 arg0)
{
    int i;

    func_80027538(arg0);
    i = 0;
    do {
        int o = i << 2;
        *(void **)((char *)D_800BCE54 + o + 0x18) = func_80027410(0x4000);
        *(void **)((char *)D_800BCE54 + o + 0x20) = func_80027410(0x1B800);
        i++;
    } while (i < 2);
}
