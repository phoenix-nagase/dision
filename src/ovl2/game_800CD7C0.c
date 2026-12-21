#include "common.h"
#include "psyq/libetc.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ovl2/variables.h"
#include "ovl2/menu_list.h"
#include "ovl2/functions.h"

/* Used by this file alone; defined in another. */
extern Ovl2Dd0 *D_80112DD0;
extern int D_80112DD4;
extern Ovl2Db8 *D_80112DB8;
extern void (*D_8010BA08[])(void);
extern void (*D_80109D78[])(void);
extern void (*D_8010984C[])(int);
extern int (*D_8010BA98[])(void);
extern Ovl2Tab9E28 D_80109E28[];
extern short D_801127AC[][6];
extern const char fontCostFormat[];

#define OVL2_GS ((Ovl2Gs *)D_80112DC4)
#define OVL2_CX ((Ovl2Ctx *)D_800BCE60)
#define OVL2_DC0 ((Ovl2Dc0 *)D_80112DC0)

int func_800CD7C0(void)
{
    OVL2_GS->f274 = OVL2_GS->f278[OVL2_CX->f4];
    return 1;
}

extern Ovl2Cam *D_800BCE54;
int func_800CD7F0(void)
{
    int i;
    int t;

    t = OVL2_GS->f278[OVL2_CX->f4];
    OVL2_GS->f4C = 0;
    OVL2_GS->f270 = 0;
    OVL2_GS->f274 = t;
    D_800BCE54->f250 = (int *)func_80027410(0x100);
    for (i = 0; i < 0x40; i++) {
        D_800BCE54->f250[i] = func_80027410(0x1C);
    }
    OVL2_CX->f964 |= 1;
    unlockDetailsForStage(OVL2_CX->f38C);
    OVL2_GS->f94 = 0;
    *(short *)(D_80112DA8 + 0x6E) = 0;
    func_800A7118(0xA0, 0xF0);
    func_800A7138(0xFA);
    OVL2_GS->f30 = 0;
    OVL2_GS->f32 = 0;
    OVL2_GS->f144 = 0;
    OVL2_GS->f148 = 1;
    OVL2_GS->f130 = func_8002DB4C(0x5D);
    OVL2_GS->f134 = func_8002DB4C(0x5E);
    OVL2_GS->f138 = func_8002DB4C(0x5F);
    OVL2_GS->f13C = func_8002DB4C(0x60);
    OVL2_GS->f140 = func_8002DB4C(0x61);
    func_8002DF40(OVL2_GS->f130, 0, 1);
    func_8002DF40(OVL2_GS->f134, 0, 1);
    func_8002DF40(OVL2_GS->f138, 0, 1);
    func_8002DF40(OVL2_GS->f13C, 0, 1);
    func_8002DF40(OVL2_GS->f140, 0, 1);
    OVL2_GS->f7D = 0;
    if (OVL2_CX->f95F == 1) {
        OVL2_GS->f7C = 4;
        OVL2_GS->f7D = 2;
    } else if (OVL2_CX->f96C & 8) {
        OVL2_GS->f7C = 1;
        OVL2_GS->f7D = 0;
    } else if (OVL2_CX->f954 == 0 || OVL2_CX->f954 == 3) {
        OVL2_GS->f7C = 0;
    } else {
        OVL2_GS->f7C = 1;
    }
    OVL2_GS->f7E = 4;
    OVL2_GS->f7F = 0;
    OVL2_GS->f11C = 0;
    OVL2_GS->f34 = 2;
    OVL2_GS->f1B0 = 0;
    OVL2_GS->f1B1 = 0;
    OVL2_GS->f1B2 = 0;
    OVL2_CX->f103C = 0xC;
    selectOverlayFont(1);
    setOverlayTextBlend(-1);
    func_800F34C8(1, 1, 1);
    func_800F34B0(1);
    OVL2_GS->f50 = 0;
    if (OVL2_CX->f96C & 8)
        return 2;
    if (OVL2_CX->f954 != 0 && OVL2_CX->f954 != 3)
        return 2;
    return 1;
}

int func_800CDAF4(void)
{
    int i;
    int *p;

    i = D_80112DC4[20];
    D_800BCE48->f10 = (i * 143) / 32;
    i = D_80112DC4[20];
    D_800BCE48->f11 = (i * 135) / 32;
    i = D_80112DC4[20];
    D_800BCE48->f12 = (i * 83) / 32;

    p = D_80112DC4;
    D_800BCE48->f0 |= 8;

    p[20] = p[20] + 1;
    if (p[20] >= 0x21) {
        p[20] = 0;
        return 1;
    }
    return 0;
}

int func_800CDBF0(void) {
    short v;

    v = *(short *)(D_800BCE60 + 0x954);
    if (v == 0 || v == 3) {
        func_800FF2BC();
    }
    if (*(short *)(D_800BCE60 + 0x954) == 2) {
        func_800FF2BC();
    } else if (*(int *)(D_800BCE60 + 0x96C) & 0x20) {
        func_800FF2BC();
    }
    return 1;
}

int func_800CDC68(void)
{
    char *a;
    int v;

    a = D_800BCE60;
    v = *(short *)(a + 0x954);
    if (v == 0 || v == 3 || v == 2 || (*(int *)(a + 0x96C) & 0x20)) {
        if (*(int *)(D_80112DA8 + 0x14) == 1)
            return 2;
    }
    return 0;
}

int (*D_8010982C[])(void) = {
    func_800CD7C0, func_800CD7F0, func_800CDAF4, func_800CDBF0, func_800CDC68,
};

short menuResourceIds[6] = {0x75, 0x74, 0x76, 0x77, 0x78, 0};

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800CD7C0", func_800CDCD4);

void func_800CDD84(void)
{
    OVL2_GS->f1B6 = OVL2_GS->f1B4;
    OVL2_GS->f1B4 = VSync(1);
    selectOverlayFont(1);
    setOverlayTextBlend(2);
    func_800F34C8(1, 1, 1);
    func_800F34B0(1);
    func_800F33A8(10, 10);
    func_800F33D0(0x80, 0x80, 0x80);
    func_800F4AE0((int)"CPU  %3d%% %3d\n", OVL2_CX->f48 * 100 / 240, OVL2_CX->f48);
    func_800F4AE0((int)"GPU  %3d%% %3d\n", OVL2_CX->f4C * 100 / 240, OVL2_CX->f4C);
    func_800F4AE0((int)"MEM  %8X\n     %8X\n     %8d\n", OVL2_CX->f18, OVL2_CX->f1C, OVL2_CX->f1C - OVL2_CX->f18);
    func_800F4AE0((int)"PTA  %3d%% %3d\n", OVL2_GS->f1B8 * 100 / 240, OVL2_GS->f1B8);
    func_800F4AE0((int)fontCostFormat, OVL2_GS->f1B6);
    OVL2_GS->f1B4 = VSync(1) - OVL2_GS->f1B4;
}

/* Three nonzero alignment bytes follow the format terminator. */
const char fontCostFormat[20] = "FONT COST : %3d\n\0;.4";

extern void func_800FF100(int);
extern int func_80101FEC(int);
extern int func_800E2494(int);
extern void func_8002DAF4(void);
extern void func_8002DDE0(void);
extern int (**D_80109814[])(void);

/* The head of the screen state: an ordering table and a primitive buffer for each frame. */
typedef struct {
    int ot[2];
    int cur_ot;
    int sub[2];
    int cur_sub;
    char pad18[0x20];
    int f38[2];
    int f40;
} Ovl2GsHead;
#define GSH ((Ovl2GsHead *)D_80112DC4)

#define DC0_BYTE(off) (*(u8 *)((int)OVL2_DC0->f5C + (off)))

int func_800CDF40(void)
{
    GSH->f40 = GSH->f38[OVL2_CX->f4];
    OVL2_GS->f274 = OVL2_GS->f278[OVL2_CX->f4];
    GSH->cur_ot = GSH->ot[OVL2_CX->f4];
    ClearOTagR((unsigned long *)OVL2_GS->f8, 0x10);
    setaddr(OVL2_GS->f8, getaddr(OVL2_CX->f8)), setaddr(OVL2_CX->f8, OVL2_GS->f8 + 0x3C);
    func_800F3DB4((u_long *)OVL2_GS->f8);
    func_800FF100(OVL2_GS->f8 + 0x3C);
    GSH->cur_sub = GSH->sub[OVL2_CX->f4];
    ClearOTagR((unsigned long *)GSH->cur_sub, 0x100);
    setaddr(GSH->cur_sub, getaddr(OVL2_GS->f8 + 4)), setaddr(OVL2_GS->f8 + 4, GSH->cur_sub + 0x3FC);
    D_800BCE54->f10 = D_800BCE54->f18[OVL2_CX->f4];
    D_800BCE54->f14 = D_800BCE54->f20[OVL2_CX->f4];
    gte_ctc2(0xC00, 13);
    gte_ctc2(0xC00, 14);
    gte_ctc2(0xC00, 15);
    gte_ldfc123(0x600);
    gte_ctc2(-0x7800, 27);
    gte_ctc2(0x3000000, 28);
    gte_ctc2(0x8000000, 8);
    gte_ctc2(0x4000000, 9);
    gte_ctc2(0x400, 10);
    gte_ctc2(0x400FC00, 11);
    gte_ctc2(0, 12);
    gte_ctc2(0x2000400, 16);
    gte_ctc2(0x4000200, 17);
    gte_ctc2(0x2000200, 18);
    gte_ctc2(0x2000400, 19);
    gte_ctc2(0x200, 20);
    if (OVL2_CX->f124 & 0x10)
        func_800DEF94(0x14, 1);
    else
        func_800DEF94(0x14, 0);
    DC0_BYTE(0x20) = *(u8 *)(D_800BCE60 + 0x394);
    D_80109814[OVL2_GS->f7C][OVL2_GS->f7D]();
    if (OVL2_CX->f96C & 0x10) {
        if (OVL2_GS->f84 != 6) {
            if (OVL2_GS->f7C == 0)
                func_800DEF94(0x2C, OVL2_GS->f7E + 9);
            else
                func_800DEF94(0x2C, 5);
        }
    } else if (OVL2_GS->f7C != 1 && OVL2_GS->f84 != 6) {
        if (OVL2_GS->f7C != 0)
            func_800DEF94(0x2C, OVL2_GS->f7E + 5);
        else
            func_800DEF94(0x2C, OVL2_GS->f7E + 1);
    }
    OVL2_GS->f274 = func_80101FEC(OVL2_GS->f274);
    OVL2_GS->f274 = func_800E2494(OVL2_GS->f274);
    OVL2_GS->f4C++;
    if (OVL2_CX->f124 & 0x10)
        DC0_BYTE(0x28) = 1;
    else
        DC0_BYTE(0x28) = 0;
    if (OVL2_GS->f94 != 0) {
        func_8002DDA8(OVL2_GS->f130);
        func_8002DDA8(OVL2_GS->f134);
        func_8002DDA8(OVL2_GS->f138);
        func_8002DDA8(OVL2_GS->f13C);
        func_8002DDA8(OVL2_GS->f140);
        func_8002DAF4();
        func_8002DDE0();
        func_8002C6A8(0, 0);
        D_800BCE48->f0 |= 4;
        if (*(u8 *)&OVL2_GS->f94 == 4) {
            *(short *)(D_800BCE60 + 0x390) = OVL2_CX->f38C;
            *(short *)(D_800BCE60 + 0x392) = OVL2_CX->f38E;
        }
        return OVL2_GS->f94;
    }
    if (OVL2_GS->f7F == 1) {
        func_8002DDE0();
        func_8002C6A8(0, 0);
        D_800BCE48->f0 |= 4;
        *(short *)(D_800BCE60 + 0x390) = OVL2_CX->f38C;
        *(short *)(D_800BCE60 + 0x392) = OVL2_CX->f38E;
        return 0x60000004;
    }
    if (OVL2_GS->f11C == 1) {
        func_8002DDE0();
        func_8002C6A8(0, 0);
        OVL2_CX->f3A0 = 3;
        D_800BCE48->f0 |= 4;
        return 0x60000005;
    }
    return 0;
}

void func_800CE4D0(void)
{
    int r;

    func_80027538(*OVL2_GS->f24);
    ((Unk800BCE50 *)D_800BCE50)->f60 = 0x73;
    r = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
    OVL2_CX->f44 = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
}

void func_800CE554(int mode)
{
    int idx;
    int r;

    if (OVL2_CX->f96C & 0x10) {
        idx = OVL2_GS->fC4;
    } else {
        idx = func_800FE6E0(OVL2_CX->f38C, 0);
    }
    if (mode == 0) {
        ((Unk800BCE50 *)D_800BCE50)->f60 = menuResourceIds[idx];
        r = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
        OVL2_GS->f108 = r;
        }
    if (mode == 1) {
        ((Unk800BCE50 *)D_800BCE50)->f60 = menuResourceIds[idx];
        r = OVL2_GS->f108;
    }
    OVL2_GS->fE4 = func_800FE764(OVL2_CX->f38C, idx);
    OVL2_CX->f44 = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
    OVL2_GS->f1C6++;
}

void func_800CE6B0(void)
{
    if (*(int *)(D_800BCE60 + 0x44) == 0) {
        *(unsigned short *)((char *)D_80112DC4 + 0x1C6) += 1;
    }
}

void func_800CE6EC(void)
{
    int t;

    t = relocateOffsetList(((Unk800BCE50 *)D_800BCE50)->f60);
    OVL2_GS->f24 = (int *)t;
    OVL2_GS->fB8 = *(int *)t;
    OVL2_GS->fF4 = relocateOffsetList(OVL2_GS->f24[1]);
    OVL2_GS->f1C6 = 3;
}

void func_800CE754(void) {
}

void func_800CE75C(void)
{
    int r;

    ((Unk800BCE50 *)D_800BCE50)->f60 = 0x79;
    r = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
    OVL2_GS->f108 = r;
    OVL2_CX->f44 = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
    OVL2_GS->f1C6++;
}

void func_800CE7EC(void)
{
    int *p;
    int t;

    if (*(int *)(D_800BCE60 + 0x44) != 1) {
        t = *(int *)(D_800BCE50 + 0x60);
        D_80112DC4[0xA] = t;
        p = (int *)relocateOffsetList(t);
        func_800ECDA8(p[2]);
        func_80027538(p[2]);
        D_80112DC4[0x75] = relocateOffsetList(p[0]);
        D_80112DC4[0x77] = relocateOffsetList(p[1]);
        *(short *)((char *)D_80112DC4 + 0x1C6) = 3;
    }
}

void func_800CE894(void)
{
    int r;

    ((Unk800BCE50 *)D_800BCE50)->f60 = 0x7A;
    r = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
    OVL2_GS->f108 = r;
    OVL2_CX->f44 = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
    OVL2_GS->f1C6++;
}

void func_800CE924(void)
{
    int *p;
    int t;

    if (OVL2_CX->f44 != 1) {
        t = ((Unk800BCE50 *)D_800BCE50)->f60;
        OVL2_GS->f28 = t;
        p = (int *)relocateOffsetList(t);
        func_800ECDA8(p[3]);
        func_80027538(p[3]);
        OVL2_GS->f1D4 = (int *)relocateOffsetList(p[0]);
        OVL2_GS->f1D8 = (int *)relocateOffsetList(p[1]);
        OVL2_GS->f1DC = (int *)relocateOffsetList(p[2]);
        OVL2_GS->f1C6 = 3;
    }
}

void func_800CE9E4(void)
{
    int r;

    ((Unk800BCE50 *)D_800BCE50)->f60 = 0x7B;
    r = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
    OVL2_CX->f44 = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
    OVL2_GS->f1C6++;
}

void func_800CEA6C(void)
{
    int *p;
    int t;

    if (OVL2_CX->f44 != 1) {
        t = ((Unk800BCE50 *)D_800BCE50)->f60;
        OVL2_GS->f28 = t;
        p = (int *)relocateOffsetList(t);
        OVL2_GS->f1D4 = (int *)relocateOffsetList(p[0]);
        OVL2_GS->f1DC = (int *)relocateOffsetList(p[1]);
        OVL2_GS->f1C6 = 3;
    }
}

void func_800CEAFC(void)
{
    int r;

    D_80112DDC = (unsigned char *)func_80027410(0x144);
    ((Unk800BCE50 *)D_800BCE50)->f60 = 0x73;
    r = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
    OVL2_CX->f44 = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
    OVL2_GS->f1C6++;
}

void func_800CEB94(void)
{
    int *p;

    if (OVL2_CX->f44 != 1) {
        if (OVL2_CX->f95F == 0) {
            OVL2_GS->f1C6 = 3;
        } else {
            p = (int *)relocateOffsetList(((Unk800BCE50 *)D_800BCE50)->f60);
            OVL2_GS->f1C = p;
            setDrawScriptBank(relocateOffsetList(p[1]), 0x16, 2);
            OVL2_GS->f98 = OVL2_GS->f1C[2];
            OVL2_GS->fA0 = OVL2_GS->f1C[4];
            OVL2_GS->fA4 = OVL2_GS->f1C[5];
            OVL2_GS->fA8 = OVL2_GS->f1C[6];
            OVL2_GS->f1C6++;
        }
    }
}

void func_800CEC70(void)
{
    int r;

    D_80112DDC = (unsigned char *)func_80027410(0x144);
    ((Unk800BCE50 *)D_800BCE50)->f60 = 0x7D;
    r = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
    OVL2_CX->f44 = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
    OVL2_GS->f1C6++;
}

void func_800CED08(void)
{
    if (OVL2_CX->f44 != 1) {
        OVL2_GS->f1C6 = 3;
    }
}

void func_800CED38(void)
{
    if (func_800DED38(0, 1) == 0)
    {
        D_80112DC4[0x69]++;
    }
    if (func_800DEE84(1) == 2)
    {
        OVL2_GS->f1C4++;
    }
}

extern void func_800E18B8(void);
extern void func_800E1334(void);
extern void func_800E14D0(void);
extern int func_800E1258(void);

void stepMenuChoice(void)
{
    func_800E18B8();
    if ((OVL2_CX->f12C & 0x10) && !(OVL2_CX->f128 & 0x2F) && OVL2_GS->f1C6 == 3) {
        OVL2_GS->f1C4++;
        if (OVL2_GS->f7E == 0) {
            if (!(OVL2_CX->f96C & 0x10))
                func_800DECD4(0, 1);
            if (OVL2_GS->f7E == 0 && (OVL2_CX->f38C == 59 || OVL2_CX->f954 == 3))
                OVL2_GS->f1C6 = 8;
        }
        if (OVL2_GS->f7E == 1) {
            if (OVL2_CX->f96C & 0x10) {
                OVL2_GS->f1C6 = 3;
            } else {
                func_80027538(OVL2_GS->f108);
                OVL2_GS->f1C6 = 4;
            }
        }
        if (OVL2_GS->f7E == 2) {
            func_80027538(OVL2_GS->f108);
            D_80112DB8 = (Ovl2Db8 *)func_80027410(0xBC);
            OVL2_GS->f1C6 = 6;
        }
        func_800DEE08(1, 3, -1, -1);
        func_800DEE08(2, 3, -1, -1);
        if (OVL2_GS->f7E == 0)
            func_80100994();
        if (OVL2_GS->f7E == 3) {
            func_80027538(OVL2_GS->f108);
            OVL2_GS->f1C6 = 10;
        }
        func_8002DB4C(0x3C);
    }
    if (OVL2_CX->f96C & 0x10) {
        if ((OVL2_CX->f130 & 8) && OVL2_GS->f1C6 == 3) {
            if (func_800DED38(0, 1) != 2 && OVL2_GS->f1C6 == 3) {
                if (OVL2_GS->f7E < 1)
                    OVL2_GS->f7E++;
                else
                    OVL2_GS->f7E = 0;
                func_8002DB4C(0x3D);
            }
        } else if ((OVL2_CX->f130 & 4) && OVL2_GS->f1C6 == 3) {
            if (func_800DED38(0, 1) != 2 && OVL2_GS->f1C6 == 3) {
                if (OVL2_GS->f7E != 0)
                    OVL2_GS->f7E--;
                else
                    OVL2_GS->f7E = 1;
                func_8002DB4C(0x3D);
            }
        }
    } else {
        if ((OVL2_CX->f130 & 8) && OVL2_GS->f1C6 == 3) {
            if (func_800DED38(0, 1) != 2 && OVL2_GS->f1C6 == 3) {
                if (OVL2_GS->f7E < 3)
                    OVL2_GS->f7E++;
                else
                    OVL2_GS->f7E = 0;
                func_8002DB4C(0x3D);
            }
        } else if ((OVL2_CX->f130 & 4) && OVL2_GS->f1C6 == 3) {
            if (func_800DED38(0, 1) != 2 && OVL2_GS->f1C6 == 3) {
                if (OVL2_GS->f7E != 0)
                    OVL2_GS->f7E--;
                else
                    OVL2_GS->f7E = 3;
                func_8002DB4C(0x3D);
            }
        }
    }
    func_800E1334();
    func_800E14D0();
    func_800E1258();
}

void func_800CF1DC(void)
{
    if (func_800DEE84(1) == 0 && OVL2_GS->f1C6 == 3) {
        switch (OVL2_GS->f7E) {
        case 0:
            OVL2_GS->f7C = 1;
            if (D_801127AC[OVL2_CX->f38C][0] == -1) {
                break;
            }
            func_800DEBB8(0, 5);
            func_800DEBB8(0, 6);
            func_800DEB5C(0, 7, 0, 0, 0x1FA, 0);
            func_800DEDF0(0, 0xE1);
            func_800DEE08(1, 1, 0, 0x28);
            func_8002DB4C(0x5A);
            break;
        case 1:
            if (OVL2_CX->f96C & 0x10) {
                OVL2_GS->f7F = 1;
                OVL2_CX->f96C |= 2;
            } else {
                OVL2_GS->f7C = 2;
            }
            break;
        case 2:
            OVL2_GS->f7C = 3;
            break;
        case 3:
            OVL2_GS->f7C = 4;
            func_8002DB4C(0x5A);
            break;
        }
        OVL2_GS->f7D = 0;
    }
}

void func_800CF364(void)
{
    OVL2_GS->f1C4 = 0;
    OVL2_GS->f50 = 0;
    OVL2_GS->f7D = 1;
    func_800DEE08(1, 1, 0, 0x28);
    func_800DEE08(2, 1, 0, 0x28);
    func_800DE79C();
    func_800E11F4(1, 0);
    func_800DECA8(0, 2);
    if (OVL2_GS->f7E == 4) {
        func_800DEBB8(0, 1);
        func_800DECA8(0, 0);
        func_800DEE08(0xF, 1, 0, 0x19);
        OVL2_GS->f7E = 0;
    }
    func_800DEDF0(0, 7);
    func_800DEDF0(2, 0);
    func_800DEF94(1, OVL2_GS->f7E + 1);
    OVL2_GS->fC4 = func_800FE6E0(OVL2_CX->f38C, OVL2_CX->f38E);
    func_8002DB4C(0x5A);
    func_800F3218(0);
}

void func_800CF494(void) {
    int *p;

    p = D_80112DC4;
    menuChoiceSteps[*((short *)p + 0xE2)]();

    p = D_80112DC4;
    D_8010984C[*((short *)p + 0xE3)](0);
}

void func_800CF504(int a, int b)
{
    func_800ED000(OVL2_GS->f1D4[D_80112DD0->f204[b + (a << 2)]], 0x3C0, 0x154, 0x180, 6);
}

void func_800CF564(int pg)
{
    int i, n, q;

    q = D_80112DD0->f254 / 4;
    n = 4;
    if (pg >= q) {
        n = D_80112DD0->f254 - q * 4;
    }

    for (i = 0; i < n; i++) {
        if (i + pg * 4 < D_80112DD0->f254) {
            func_800ED000(OVL2_GS->f1D4[D_80112DD0->f204[i + pg * 4]], 0x3C0, i * 0x12 + 0x154, 0x180, 6);
        }
    }
}

void func_800CF640(int a)
{
    int i;
    u8 c;

    i = a + (D_80112DD0->f2 << 2);
    if (i < D_80112DD0->f254) {
        c = D_80112DD0->f204[i];
        func_800ED000(OVL2_GS->f1DC[c], 0x3C0, 0x100, 0x300, 1);
    }
}

void func_800CF6B0(void)
{
    D_80112DD0->f4 = 0;
}

void func_800CF6C0(void)
{
    int i;
    SPRT *p;
    DR_MODE *d;

    for (i = 0; i < 11; i++) {
        p = (SPRT *)(D_80112DD0->f200 + i * 0x14);
        setSprt(p);
        p->x0 = 0x65;
        p->w = 0x90;
        p->r0 = 0x80;
        p->g0 = 0x80;
        p->b0 = 0x80;
        p->u0 = 0;
        p->v0 = i * 0x12;
        p->y0 = i * 0x18 + 0x78;
        p->h = 0x12;
        p->clut = ((D_80112DD0->f4 + 0xD2) << 6) | 0x3F;
        addPrim(OVL2_GS->f8, p);
    }
    d = (DR_MODE *)(D_80112DD0->f200 + 0xF0);
    SetDrawMode(d, 0, 0, ((((D_80112DD0->f4 >> 1) << 6) + 0x280) & 0x3FF) >> 6 | 0x10, 0);
    addPrim(OVL2_GS->f8, d);
}

void func_800CF854(void)
{
    u8 *c;
    int i;

    c = ((Unk800BCE60 *)D_800BCE60)->f95C.detailStatus;
    D_80112DD0->f0 = 1;
    func_800CF564(D_80112DD0->f2);
    OVL2_DC0->f5C->f2 = 0;
    OVL2_DC0->f5C->f32 = 0;
    OVL2_DC0->f5C->f33 = 0;
    OVL2_DC0->f5C->f34 = 0;
    func_800DEF94(0x31, 0);
    D_80112DD4 = 0;
    for (i = 0; i < 4; i++) {
        if (i < D_80112DD0->f254) {
            *(i + OVL2_DC0->f5C->f35) = c[D_80112DD0->f204[i]];
            *(i + OVL2_DC0->f5C->f39) = 1;
        } else {
            *(i + OVL2_DC0->f5C->f35) = 0;
            *(i + OVL2_DC0->f5C->f39) = 0;
        }
    }
}

void func_800CF9A8(void)
{
    int i;
    int flags;
    int r;
    u8 *seen;

    if (D_80112DD4 == 0) {
        flags = 0;
        if (D_80112DD0->f2 < (D_80112DD0->f254 - 1) / 4)
            flags = 2;
        if (D_80112DD0->f2 != 0)
            flags |= 1;
        func_800DEF94(0x31, flags);
        OVL2_DC0->f5C->f33 = 0;
    } else {
        D_80112DD4--;
    }
    if (OVL2_CX->f130 & 2) {
        if (D_80112DD0->f3 + (D_80112DD0->f2 << 2) < D_80112DD0->f254 - 1) {
            if (D_80112DD0->f3 < 3) {
                D_80112DD0->f3++;
                func_8002DB4C(0x3D);
            } else {
                D_80112DD0->f3 = 0;
                D_80112DD0->f2++;
                func_800CF564(D_80112DD0->f2);
                OVL2_DC0->f5C->f33 = 2;
                D_80112DD4 = 0xC;
                func_8002DB4C(0x3D);
            }
            func_800CF640(D_80112DD0->f3);
        }
    }
    if (OVL2_CX->f130 & 1) {
        if (D_80112DD0->f3 != 0) {
            D_80112DD0->f3--;
            func_8002DB4C(0x3D);
            func_800CF640(D_80112DD0->f3);
        } else if (D_80112DD0->f2 != 0) {
            D_80112DD0->f3 = 3;
            D_80112DD0->f2--;
            func_800CF564(D_80112DD0->f2);
            OVL2_DC0->f5C->f33 = 1;
            D_80112DD4 = 0xC;
            func_8002DB4C(0x3D);
            func_800CF640(D_80112DD0->f3);
        }
    }
    if (OVL2_CX->f130 & 0x200) {
        if (D_80112DD0->f2 < (D_80112DD0->f254 - 1) / 4) {
            D_80112DD0->f2++;
            if (D_80112DD0->f3 + (D_80112DD0->f2 << 2) >= D_80112DD0->f254)
                D_80112DD0->f3 = (D_80112DD0->f254 - 1) % 4;
            func_8002DB4C(0x3D);
            func_800CF564(D_80112DD0->f2);
            func_800CF640(D_80112DD0->f3);
            OVL2_DC0->f5C->f33 = 2;
            D_80112DD4 = 0xC;
        }
    }
    if (OVL2_CX->f130 & 0x100) {
        if (D_80112DD0->f2 != 0) {
            D_80112DD0->f2--;
            func_8002DB4C(0x3D);
            func_800CF564(D_80112DD0->f2);
            func_800CF640(D_80112DD0->f3);
            OVL2_DC0->f5C->f33 = 1;
            D_80112DD4 = 0xC;
        }
    }
    if ((OVL2_CX->f12C & 0x10) && !(OVL2_CX->f128 & 0x2F)) {
        func_8002DB4C(0x3C);
        func_800CF6B0();
        D_80112DD0->f0 = 2;
        D_80112DD0->f1 = 0;
        ((Unk800BCE50 *)D_800BCE50)->f60 = detailResourceIds[D_80112DD0->f204[D_80112DD0->f3 + (D_80112DD0->f2 << 2)]];
        r = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
        OVL2_CX->f44 = 1;
        func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
    }
    if ((OVL2_CX->f12C & 0x20) && !(OVL2_CX->f128 & 0x5F)) {
        func_8002DB4C(0x3B);
        D_80112DD0->f0 = 2;
        D_80112DD0->f1 = 1;
    }
    seen = ((Unk800BCE60 *)D_800BCE60)->f95C.detailStatus;
    OVL2_DC0->f5C->f34 = D_80112DD0->f3;
    for (i = 0; i < 4; i++) {
        if (i + (D_80112DD0->f2 << 2) < D_80112DD0->f254) {
            *(i + OVL2_DC0->f5C->f35) = seen[D_80112DD0->f204[i + (D_80112DD0->f2 << 2)]];
            *(i + OVL2_DC0->f5C->f39) = 1;
        } else {
            *(i + OVL2_DC0->f5C->f35) = 0;
            *(i + OVL2_DC0->f5C->f39) = 0;
        }
    }
}

void func_800CFF5C(void)
{
    if (D_80112DD0->f1 == 0) {
        D_80112DD0->f0 = 3;
        func_800DECA8(0, 4);
        func_800DEE08(0xB, 1, 0, 0x19);
        func_800DEDF0(0, 0x4011);
        func_800CF504(D_80112DD0->f2, D_80112DD0->f3);
        OVL2_DC0->f5C->f3 = 0;
    } else if (D_80112DD0->f1 == 1) {
        func_800DEDF0(0, 3);
        OVL2_GS->f7C = 0;
        OVL2_GS->f7D = 0;
        OVL2_GS->f1C6 = 0;
        func_80027538(OVL2_GS->f108);
    }
}

void func_800D0034(void)
{
    int *q;
    Ovl2Dd0 *p = D_80112DD0;
    u8 *seen = ((Unk800BCE60 *)D_800BCE60)->f95C.detailStatus;

    seen[p->f204[p->f2 * 4 + p->f3]] = 2;
    func_800DEF94(0x31, 0);
    D_80112DD0->f25C = 0;
    if (OVL2_CX->f44 == 0) {
        q = (int *)relocateOffsetList(((Unk800BCE50 *)D_800BCE50)->f60);
        func_800ECDA8(q[0]);
        func_80027538(q[0]);
        D_80112DD0->f258 = 0;
        OVL2_DC0->f5C->f1 = 0;
        OVL2_DC0->f5C->f2 = 0;
        func_800DEE08(3, 0, 0, 0);
        func_800DEE08(4, 0, 0, 0);
        D_80112DD0->f0 = 4;
    }
}

#define SELECTED_DETAIL (D_80112DD0->f204[D_80112DD0->f2 * 4 + D_80112DD0->f3])

void stepMenuDetail(void)
{
    int index;
    int last = menuDetails[SELECTED_DETAIL].count - 1;
    int flags;

    index = SELECTED_DETAIL;
    OVL2_DC0->f5C->f33 = 0;
    flags = (D_80112DD0->f4 < last) << 1;
    if (D_80112DD0->f4 != 0)
        flags |= 1;
    func_800DEF94(0x31, flags);
    if (menuDetails[index].count != 0) {
        func_800CF6C0();
        if ((OVL2_CX->f12C & 2) && D_80112DD0->f4 < last) {
            D_80112DD0->f258 = 1;
            OVL2_DC0->f5C->f33 = 2;
            func_8002DB4C(0x3D);
            D_80112DD0->f4++;
            OVL2_DC0->f5C->f33 = 2;
        }
        if ((OVL2_CX->f12C & 1) && D_80112DD0->f4 != 0) {
            D_80112DD0->f258 = 2;
            OVL2_DC0->f5C->f33 = 1;
            func_8002DB4C(0x3D);
            D_80112DD0->f4--;
            OVL2_DC0->f5C->f33 = 1;
        }
        if (func_800DEE84(5) == 0)
            func_800DEE08(5, 1, 0, 10);
        OVL2_DC0->f5C->f1 = menuDetails[index].flags[D_80112DD0->f4 * 2];
        if (menuDetails[index].flags[D_80112DD0->f4 * 2] && func_800DEE84(3) == 0) {
            func_800DEE08(3, 1, 0, 10);
            D_80112DD0->f25C = 1;
        }
        OVL2_DC0->f5C->f2 = menuDetails[index].flags[D_80112DD0->f4 * 2 + 1];
        if (menuDetails[index].flags[D_80112DD0->f4 * 2 + 1] && func_800DEE84(4) == 0) {
            func_800DEE08(4, 1, 0, 10);
            D_80112DD0->f25C = 2;
        }
        OVL2_DC0->f5C->f3 = D_80112DD0->f25C;
    } else {
        OVL2_DC0->f5C->f3 = 3;
    }
    if ((OVL2_CX->f12C & 0x20) && !(OVL2_CX->f128 & 0x5F)) {
        func_8002DB4C(0x3B);
        D_80112DD0->f0 = 5;
    }
}

#undef SELECTED_DETAIL

void func_800D04F4(void)
{
    D_80112DD0->f0 = 0;
    func_800DECA8(0, 3);
    func_800DEDF0(0, 0xB);
    func_800DEE08(5, 0, 0, 0);
    func_800DEE08(3, 0, 0, 0);
    func_800DEE08(4, 0, 0, 0);
    func_800DEF94(1, OVL2_GS->f7E + 1);
}

void func_800D0588(void)
{
    u8 *c;
    Ovl2Dd0 *d; /* FAKE(var): the call result goes through d, which keeps the sw of f270 in the jal slot */
    int i;

    c = ((Unk800BCE60 *)D_800BCE60)->f95C.detailStatus;
    OVL2_GS->f270++;
    if (OVL2_GS->f270 >= 2) {
        OVL2_GS->f270 = 0;
        d = (Ovl2Dd0 *)func_80027410(0x260);
        D_80112DD0 = d;
        D_80112DD0->f0 = 0;
        D_80112DD0->f1 = 0;
        D_80112DD0->f3 = 0;
        D_80112DD0->f2 = 0;
        OVL2_GS->f7D = 1;
        OVL2_DC0->f5C->f5 = 0;
        func_800DECA8(0, 3);
        func_800DEDF0(0, 0xB);
        D_80112DD0->f254 = 0;
        /* Retail scans 79 slots even though only 62 have detail records. */
        for (i = 0; i < 0x4F; i++) {
            D_80112DD0->f204[i] = 0;
            if (c[i] != 0) {
                D_80112DD0->f204[D_80112DD0->f254] = i;
                D_80112DD0->f254++;
            }
        }
        func_800CF564(D_80112DD0->f2);
        func_800CF640(D_80112DD0->f3);
        OVL2_DC0->f5C->f32 = 0;
        OVL2_DC0->f5C->f33 = 0;
        OVL2_DC0->f5C->f34 = 0;
        for (i = 0; i < 4; i++) {
            if (i < D_80112DD0->f254) {
                *(i + OVL2_DC0->f5C->f35) = c[D_80112DD0->f204[i]];
                *(i + OVL2_DC0->f5C->f39) = 1;
            } else {
                *(i + OVL2_DC0->f5C->f35) = 0;
                *(i + OVL2_DC0->f5C->f39) = 0;
            }
        }
    }
}

void func_800D07C0(void)
{
    D_80112DD0->f200 = (char *)D_80112DD0 + (OVL2_CX->f4 * 252 + 8);
    D_80109D78[D_80112DD0->f0]();
}

void func_800D0828(void) {
}

void func_800D0830(int pg)
{
    int i, n, q;

    q = D_80112DB8->fB8 / 4;
    n = 4;
    if (pg >= q) {
        n = D_80112DB8->fB8 - q * 4;
    }

    for (i = 0; i < n; i++) {
        func_800ED000(OVL2_GS->f1D4[D_80112DB8->f4[i + pg * 4] - 26], 0x3C0, i * 0x12 + 0x154, 0x180, 6);
        func_800ED000(OVL2_GS->f1D8[D_80109E28[D_80112DB8->f4[i + pg * 4]].f5], 0x3E0, i * 0x12 + 0x154, 0x180, 6);
    }
}

void func_800D0970(int pg)
{
    func_800ED000(OVL2_GS->f1DC[D_80109E28[D_80112DB8->f4[pg + D_80112DB8->f2 * 4]].f5], 0x3C0, 0x100, 0x300, 1);
}

int func_800D09E8(void)
{
    char *c;
    int i;

    c = (char *)OVL2_CX + 0xD98;
    OVL2_GS->f270++;
    if (OVL2_GS->f270 < 2) {
        return 0;
    }
    OVL2_GS->f270 = 0;
    OVL2_GS->f1C6 = 0;
    D_80112DB8->f0 = 0;
    D_80112DB8->f1 = 0;
    D_80112DB8->f3 = 0;
    D_80112DB8->f2 = 0;
    OVL2_GS->f7D = 1;
    OVL2_DC0->f5C->f5 = 1;
    func_800DECA8(0, 3);
    func_800DEDF0(0, 0xB);
    D_80112DB8->fB8 = 0;
    for (i = 0x1A; i < 0xAF; i++) {
        if ((D_800BCE60 + i)[0xD98] != 0) {
            D_80112DB8->f4[D_80112DB8->fB8] = i;
            D_80112DB8->fB8++;
        }
    }
    func_800D0830(D_80112DB8->f2);
    func_800D0970(D_80112DB8->f3);
    OVL2_DC0->f5C->f32 = 1;
    OVL2_DC0->f5C->f33 = 0;
    OVL2_DC0->f5C->f34 = 0;
    for (i = 0; i < 4; i++) {
        if (i < D_80112DB8->fB8) {
            *(i + OVL2_DC0->f5C->f35) = c[D_80112DB8->f4[i]];
            *(i + OVL2_DC0->f5C->f39) = 2;
        } else {
            *(i + OVL2_DC0->f5C->f35) = 0;
            *(i + OVL2_DC0->f5C->f39) = 0;
        }
    }
    func_800DEF94(0x31, 0);
    D_80112DD4 = 0;
}

void func_800D0C34(void)
{
    int i;
    int flags;
    int busy;
    char *seen;

    busy = func_8002B528();
    func_800DEDF0(0, 0xB);
    if (D_80112DD4 == 0) {
        flags = 0;
        if (D_80112DB8->f2 < (D_80112DB8->fB8 - 1) / 4)
            flags = 2;
        if (D_80112DB8->f2 != 0)
            flags |= 1;
        func_800DEF94(0x31, flags);
        OVL2_DC0->f5C->f33 = 0;
    } else {
        D_80112DD4--;
    }
    if (OVL2_CX->f130 & 2) {
        if (D_80112DB8->f3 + (D_80112DB8->f2 << 2) < D_80112DB8->fB8 - 1) {
            if (D_80112DB8->f3 < 3) {
                D_80112DB8->f3++;
                func_8002DB4C(0x3D);
            } else {
                D_80112DB8->f3 = 0;
                D_80112DB8->f2++;
                func_800D0830(D_80112DB8->f2);
                OVL2_DC0->f5C->f33 = 2;
                D_80112DD4 = 0xC;
                func_8002DB4C(0x3D);
            }
            func_800D0970(D_80112DB8->f3);
        }
    }
    if (OVL2_CX->f130 & 1) {
        if (D_80112DB8->f3 != 0) {
            D_80112DB8->f3--;
            func_8002DB4C(0x3D);
            func_800D0970(D_80112DB8->f3);
        } else if (D_80112DB8->f2 != 0) {
            D_80112DB8->f3 = 3;
            D_80112DB8->f2--;
            func_800D0830(D_80112DB8->f2);
            OVL2_DC0->f5C->f33 = 1;
            D_80112DD4 = 0xC;
            func_8002DB4C(0x3D);
            func_800D0970(D_80112DB8->f3);
        }
    }
    if (OVL2_CX->f130 & 0x200) {
        if (D_80112DB8->f2 < (D_80112DB8->fB8 - 1) / 4) {
            D_80112DB8->f2++;
            if ((D_80112DB8->f2 << 2) + D_80112DB8->f3 >= D_80112DB8->fB8)
                D_80112DB8->f3 = (D_80112DB8->fB8 - 1) % 4;
            func_800D0830(D_80112DB8->f2);
            func_800D0970(D_80112DB8->f3);
            func_8002DB4C(0x3D);
            OVL2_DC0->f5C->f33 = 2;
            D_80112DD4 = 0xC;
        }
    }
    if (OVL2_CX->f130 & 0x100) {
        if (D_80112DB8->f2 != 0) {
            D_80112DB8->f2--;
            func_800D0830(D_80112DB8->f2);
            func_800D0970(D_80112DB8->f3);
            func_8002DB4C(0x3D);
            OVL2_DC0->f5C->f33 = 1;
            D_80112DD4 = 0xC;
        }
    }
    if ((OVL2_CX->f12C & 0x10) && !(OVL2_CX->f128 & 0x2F)) {
        if (busy != 1) {
            func_800DEE08(1, 0, 0, 0);
            func_800DEE08(2, 0, 0, 0);
            func_800DEE08(3, 0, 0, 0);
            func_800DEE08(4, 0, 0, 0);
            func_800DEE08(5, 0, 0, 0);
            func_800DEF94(0x30, 1);
            OVL2_GS->f86 = 0;
            OVL2_GS->f124 = D_80112DB8->f4[D_80112DB8->f3 + (D_80112DB8->f2 << 2)];
            OVL2_GS->f7D = 4;
        }
    }
    if ((OVL2_CX->f12C & 0x20) && !(OVL2_CX->f128 & 0x5F)) {
        if (busy != 1) {
            OVL2_GS->f7D = 5;
            OVL2_GS->f86 = 0;
        }
    }
    seen = (char *)OVL2_CX + 0xD98;
    OVL2_DC0->f5C->f34 = D_80112DB8->f3;
    for (i = 0; i < 4; i++) {
        if (i + (D_80112DB8->f2 << 2) < D_80112DB8->fB8) {
            *(i + OVL2_DC0->f5C->f35) = seen[D_80112DB8->f4[i + (D_80112DB8->f2 << 2)]];
            *(i + OVL2_DC0->f5C->f39) = 2;
        } else {
            *(i + OVL2_DC0->f5C->f35) = 0;
            *(i + OVL2_DC0->f5C->f39) = 0;
        }
    }
}

int func_800D1214(void) {
    int (*fp)(void);
    fp = D_8010BA98[*(short *)((char *)D_80112DC4 + 0x86)];
    return fp();
}

void func_800D1258(void)
{
    short i;

    i = *(short *)((char *)D_80112DC4 + 0x86);
    D_8010B9F0[i]();
}

void func_800D129C(void) {
    int *p;
    p = *(int **)&D_80112DC4;
    D_8010BA08[*(short *)((char *)p + 0x86)]();
}

void func_800D12E0(void)
{
    if (OVL2_GS->f1C6 == 3) {
        OVL2_DC0->f5C->f32 = 1;
        OVL2_DC0->f5C->f33 = 0;
        OVL2_DC0->f5C->f34 = D_80112DB8->f3;
        func_800D0830(D_80112DB8->f2);
        func_800D0970(D_80112DB8->f3);
        OVL2_GS->f7D = 1;
        func_800DEDF0(0, 0xB);
        func_800DEE08(1, 1, 0, 0x78);
        func_800DEF94(0x32, 1);
        OVL2_CX->f95E = 0;
        func_800DEF94(1, OVL2_GS->f7E + 1);
    }
    D_8010984C[OVL2_GS->f1C6](0);
}

void func_800D1410(void) {
}

void func_800D1418(void)
{
    int r;

    ((Unk800BCE50 *)D_800BCE50)->f60 = 0x7C;
    r = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
    OVL2_CX->f44 = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
    OVL2_GS->f1C6++;
}

void func_800D14A0(void)
{
    if (*(int *)((char *)D_800BCE60 + 0x44) != 1)
    {
        *(short *)((char *)D_80112DC4 + 0x1C6) = 0;
    }
}

void func_800D14D0(void)
{
    int r;

    ((Unk800BCE50 *)D_800BCE50)->f60 = 0x7D;
    r = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
    OVL2_CX->f44 = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
    OVL2_GS->f1C6++;
}

void func_800D1558(void)
{
    if (*(int *)(D_800BCE60 + 0x44) != 1)
    {
        *(short *)((char *)D_80112DC4 + 0x1C6) = 0;
    }
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800CD7C0", func_800D1588);

void func_800D180C(void)
{
    unsigned char *q;

    q = D_80112DDC + 0x24;
    q[0x0] = 0x4;
    q[0x1] = 0x7;
    q[0x2] = 0x8;
    q[0x3] = 0xB;
    q[0x4] = 0xA;
    q[0x5] = 0x9;
    q[0x6] = 0x14;
    q[0x7] = 0x5;
    q[0x8] = 0x6;
    q[0x9] = 0xE;
    q[0xB] = 0xC;
    q[0xA] = 0x10;
    q[0xC] = 0xD;
    q[0xD] = 0x12;
    q[0xE] = 0x13;
    q = D_80112DDC + 0x84;
    q[0x0] = 0x0;
    q[0x1] = 0x2;
    q[0x2] = 0x8;
    q[0x3] = 0xA;
    q = D_80112DDC + 0x9C;
    q[0x0] = 0x1;
    q[0x1] = 0x0;
    q[0x2] = 0x0;
    q[0x3] = 0x0;
    D_80112DDC[0xB5] = 1;
    D_80112DDC[0xB4] = 1;
}

void func_800D18E4(void)
{
    unsigned char *q;

    q = D_80112DDC + 0x34;
    q[0x0] = 0x14;
    q[0x1] = 0xE;
    q[0x2] = 0x1;
    q[0x3] = 0x5;
    q[0x4] = 0x4;
    q[0x5] = 0x0;
    q[0x6] = 0x14;
    q[0x7] = 0x14;
    q[0x8] = 0xD;
    q[0x9] = 0x10;
    q[0xA] = 0x7;
    q[0xB] = 0xC;
    q[0xC] = 0x6;
    q[0xD] = 0x14;
    q[0xE] = 0x14;
    q = D_80112DDC + 0x88;
    q[0x0] = 0xC;
    q[0x1] = 0xC;
    q[0x2] = 0xC;
    q[0x3] = 0x2;
    q = D_80112DDC + 0xA0;
    q[0x0] = 0x0;
    q[0x1] = 0x0;
    q[0x2] = 0x0;
    q[0x3] = 0x0;
    D_80112DDC[0xB5] = 1;
    D_80112DDC[0xB4] = 1;
}

void func_800D19A8(void)
{
    unsigned char *q;

    q = D_80112DDC + 0x44;
    q[0] = 4;
    q[1] = 7;
    q[2] = 1;
    q[3] = 3;
    q[4] = 2;
    q[5] = 0;
    q[6] = 20;
    q[7] = 5;
    q[8] = 6;
    q[9] = 14;
    q[11] = 12;
    q[10] = 16;
    q[12] = 13;
    q[13] = 20;
    q[14] = 19;
    D_80112DDC[0xB5] = 1;
    D_80112DDC[0xB4] = 1;
}

void func_800D1A3C(void)
{
    unsigned char *q;

    q = D_80112DDC + 0x54;
    q[0x0] = 0x14;
    q[0x1] = 0x14;
    q[0x2] = 0x8;
    q[0x3] = 0xB;
    q[0x4] = 0xA;
    q[0x5] = 0x9;
    q[0x6] = 0x14;
    q[0x7] = 0x14;
    q[0x8] = 0x14;
    q[0x9] = 0x10;
    q[0xB] = 0xE;
    q[0xA] = 0xD;
    q[0xC] = 0xC;
    q[0xD] = 0x14;
    q[0xE] = 0x13;
    q = D_80112DDC + 0x90;
    q[0x0] = 0x6;
    q[0x1] = 0x4;
    q[0x2] = 0x0;
    q[0x3] = 0x2;
    q = D_80112DDC + 0xA8;
    q[0x0] = 0x0;
    q[0x1] = 0x0;
    q[0x2] = 0x1;
    q[0x3] = 0x0;
    D_80112DDC[0xB5] = 1;
    D_80112DDC[0xB4] = 1;
}

int func_800D1B04(int a0)
{
    if (a0 & 1) return 0;
    if (a0 & 2) return 1;
    if (a0 & 4) return 2;
    if (a0 & 8) return 3;
    if (a0 & 0x10) return 4;
    if (a0 & 0x20) return 5;
    return -1;
}

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800CD7C0", func_800D1B6C);

INCLUDE_ASM("asm/jpn1/ovl2/nonmatchings/game_800CD7C0", func_800D1F54);

void func_800D240C(void)
{
    unsigned char *p;

    func_800ECDA8(*(int *)((char *)D_80112DC4 + 0x98));
    func_800DEDF0(0, 3);
    p = D_80112DDC;
    if (p[5] == 0) {
        func_800DEDF0(2, 1);
        D_80112DDC[1] = 1;
    } else {
        func_800DEDF0(2, 2);
        D_80112DDC[1] = 4;
    }
    func_800DEE08(1, 1, 0, 0x28);
    func_800DEE08(2, 1, 0, 0x28);
    func_800DEF94(1, 4);
    func_800DEF94(5, D_80112DDC[4]);
    func_800DEF94(0x3E, 1);
}

void func_800D24E8(void)
{
    int r;

    if (func_800DED38(0, 1) == 0) {
        D_80112DC4[0x69]++;
    }

    r = func_800DEE84(1);
    if (r == 2) {
        D_80112DDC[1] = r;
    }
    func_800DEF94(5, D_80112DDC[4]);
}
