/* claude-sonnet-5-5, round 6 of 7: size differs: retail 392, built 400 (58 word(s) differ word by word) */
#include "common.h"
#include "ovl4/functions.h"

extern int *D_800BCE48;
extern char *D_800BCE60;
extern char *D_800D1544;
extern int *D_800D1548;
extern int D_800D1520;
extern int D_800D1524;
extern int D_800D1528;
extern int D_800D1530[];
extern char D_800CD6FC[];
extern char D_800CF4D0[];
extern int func_80027410(int);
extern void func_800271A0(char *);
extern int func_800AC6C8(int, int, int, int);
extern void func_800CDEFC(void);
extern void func_800CE9B4(void);

typedef struct { int a; char b; } N5;

int func_800CED74(void)
{
    int i;
    int a;
    int *q;
    int *p;
    char *r;

    p = D_800BCE48;
    r = D_800BCE60;
    p[1] = 1;
    p[5] = 0;
    p[0] |= 1;
    *(int *)r |= 0x10000000;
    D_800D1544 = (char *)func_80027410(0x464);
    D_800D1548 = (int *)func_80027410(0xC);
    *(int *)(D_800D1544 + 0x454) = func_80027410(0x65F0);
    *(int *)(D_800D1544 + 0x458) = func_80027410(0x65F0);
    D_800D1548[0] = func_80027410(0x11C);
    D_800D1548[1] = func_80027410(0x11C);
    func_800CDEFC();
    D_800D1544[0x452] = 0;
    *(int *)D_800D1544 = 0;
    D_800D1544[0x453] = 0;
    *(short *)(D_800D1544 + 0x460) = 0;
    *(short *)(D_800D1544 + 0x462) = 0;
    func_800271A0(D_800CF4D0);
    i = 0;
    if (*(unsigned char *)(D_800BCE60 + 0x948) == 0)
        *(N5 *)(D_800BCE60 + 0x948) = *(N5 *)D_800CD6FC;
    q = D_800D1530;
    a = 0x2C0;
    D_800D1520 = 0;
    D_800D1524 = 0;
    D_800D1528 = 0;
    do {
        *q = func_800AC6C8(2, 1, a, 0) << 16;
        q++;
        i++;
        a += 0x40;
    } while (i < 5);
    func_800CE9B4();
    return 0x4000000;
}
