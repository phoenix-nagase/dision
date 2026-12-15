/* claude-sonnet-5-5, round 2 of 5: size differs: retail 536, built 544 (105 word(s) differ word by word) */
#include "common.h"

extern char D_8011B2C8[];
extern int *D_800BCE60;
extern int *D_800BCE48;
extern int *D_800BD050;
extern int *D_800BCD94;
extern int func_80027410(int);
extern void func_800A84A0(void *, int);
extern void func_800A8318(void *, int, int, int);
extern void func_800A8194(int);
extern void func_8011B690(void);
extern void func_8011B328(void *);
extern void func_8011B39C(void *);

typedef struct { char c[8]; } Pair8;
typedef struct { short x, y, w, h; } Rect;

int func_8011BB7C(void)
{
    Pair8 a;
    Rect r;
    int *p;
    int v;
    char *q;

    if (D_800BCE60[1] == 0)
        return 0;
    q = (char *)D_800BCE48;
    q[0x10] = 0;
    ((int *)q)[1] = 1;
    ((int *)q)[5] = 0;
    ((char *)D_800BCE48)[0x11] = 0;
    ((char *)D_800BCE48)[0x12] = 0;
    D_800BCE48[0] |= 9;
    D_800BCE60[0] |= 0x10000000;
    v = func_80027410(0x1894);
    D_800BD050 = (int *)v;
    D_800BD050[1] = func_80027410(0x2000);
    D_800BD050[2] = func_80027410(0x2000);
    p = D_800BD050;
    *(short *)((char *)p + 0x54) = 0x140;
    p[0] = 0;
    *(short *)((char *)p + 0x56) = 0xF0;
    p[0x58/4] = *(short *)((char *)D_800BCD94 + 0xF0);
    p[0x5C/4] = 0;
    a = *(Pair8 *)D_8011B2C8;
    v = func_80027410(0x28000);
    D_800BD050[0x60/4] = v;
    func_800A84A0(&a, v);
    ((short *)&a)[0] = 0x1E0;
    ((short *)&a)[1] = 0x100;
    ((short *)&a)[2] = 0x60;
    ((short *)&a)[3] = 0x100;
    v = func_80027410(0xC000);
    D_800BD050[0x64/4] = v;
    func_800A84A0(&a, v);
    r.x = 0; r.y = 0; r.w = 0x1E0; r.h = 0xF0;
    func_800A8318(&r, 0, 0, 0);
    r.x = 0; r.y = 0x100;
    func_800A8318(&r, 0, 0, 0);
    func_800A8194(0);
    func_8011B690();
    p = D_800BD050;
    p[0x68/4] = 1;
    p[0x1890/4] = D_800BCE60[9];
    func_8011B328(p + 0x6C/4);
    func_8011B39C((char *)D_800BD050 + 0x354);
    return 0x4000000;
}
