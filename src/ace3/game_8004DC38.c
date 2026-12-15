#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

/* Used by this file alone; defined in another (a common in commons.c). */
s32 D_800BD004;
s32 D_800BD028;
Unk800BCD8C *D_800BCD8C;
unsigned char D_800BCFF0;
unsigned char D_800BCFF1;
int D_800BCFF4;
/* The targets are small-data objects: at -G8 they must be reachable with a
   single $gp-relative instruction, so they need sized declarations (a plain
   `extern` declaration is not placed in small data by this compiler). */
short D_800BD000;
short D_800BCFFE;
short D_800BCFFC;
short D_800BD008;
extern char D_800B23D8[];
extern char D_800B2328[];
extern short *D_800B2334[];
extern char D_800BCD98[];
int *D_800BD044;

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004DC38);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004E060);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004E0FC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004E124);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004E3A8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004E620);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004E80C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004E900);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004E94C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004EBA4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004ECC4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004ED9C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004EE68);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004EF80);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004F034);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004F0C8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004F4D8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004F570);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004FB28);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004FBA4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004FC04);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004FCF0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004FD38);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004FD9C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8004FF88);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800500EC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80050134);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80050184);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800502D4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80050534);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800505DC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80050690);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800506F8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80050720);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800508D0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80050AC0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80050BB4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80050DE8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80050FA8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80051010);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80051304);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800513D8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80051414);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80051498);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8005157C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800517F4);

void func_80051824(void)
{
    D_800BCFF0 = 255;
    D_800BCFF1 = 255;
    D_800BCFF4 = 0x100000;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80051840);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80051A54);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80051BA0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80051E34);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80051F88);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80052000);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80052060);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800520C8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800522B0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80052D70);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80052FA8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80053214);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800535D4);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800539D0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80053B24);

void func_80053B5C(void)
{
    D_800BD000 = 0x4000;
    D_800BCFFE = 0x4000;
    D_800BCFFC = 0x4000;
    D_800BD008 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80053B78);

void func_80053BA0(void)
{
    D_800BD004 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80053BAC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80053DA0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80053E08);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800540E0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80054DBC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80054EBC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80055C4C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80055CBC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80055D2C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80055D94);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80055DFC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80055E64);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80055ED8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80055F3C);

int func_80055FA4(unsigned char *p) {
    int s1;

    s1 = (int)(p + *p);
    p = p + 1;
    if (rand() & 1) {
        func_80054EBC((int)(p + 1));
    } else {
        func_80054EBC((int)(p + *p));
    }
    return s1;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056004);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056080);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800560E4);

short func_80056148(char *p)
{
    return (short)((unsigned char)p[0] | ((unsigned char)p[1] << 8));
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056164);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056198);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056234);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8005628C);

s32 func_8005650C(void)
{
    return D_800BD028;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056518);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800565E8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056634);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800566F0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_8005671C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056778);

unsigned char func_80056964(char *p)
{
    return *(unsigned char *)&D_800B23D8[p - (char *)0];
}

int func_8005697C(int arg)
{
    short **base;
    short **entry;
    unsigned short cur;
    unsigned short val;

    if (arg == 0xFF) {
        func_8002C71C(0);
        return 0xFF;
    }

    base = D_800B2334;
    entry = base + arg;
    cur = **entry & 0x7FF;
    val = func_8002CAD0() & 0x7FF;
    if (cur == val) {
        return arg;
    }

    func_8002C71C(0);
    func_8002C8D8(*entry, 0, 0);
    return arg;
}

void func_80056A10(void)
{
    func_8002C71C(0);
    func_8002C8D8(D_800B2328, 0, 0);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056A44);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056A54);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056AC8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056B1C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056B30);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056B88);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056C9C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056CAC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056D7C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056DDC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056E8C);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056EB8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80056FD8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80057084);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80057170);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800572C8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_800573E8);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80057640);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80057720);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80057BBC);

void func_80057CC4(void)
{
    D_800BCD8C->f8 = 0;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80057CD0);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80057E34);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_8004DC38", func_80057EBC);

int func_80058134(void)
{
    RECT r;

    func_8002C6A8(0, 0);
    DecDCToutCallback(0);
    r = *(RECT *)D_800BCD98;
    VSync(0);
    LoadImage(&r, (u_long *)D_800BD044[0xF]);
    DrawSync(0);
    *(int *)D_800BCE60 = *(int *)D_800BCE60 & ~4;
    return 1;
}
