/* claude-sonnet-5-5, round 1 of 4: 17 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct { char b[8]; } S8;
extern S8 D_800BCBD0;
extern S8 D_800BCBD8;
extern char D_800B0AB8[];
extern char D_800B0AC0[];
extern char D_800B0AC8[];
extern int D_800B0AF4[];
extern int D_800B0AF8[];
extern int func_80034360();
extern int func_800346C0();
extern int func_800343C8();

void func_80035184(int a0, int a1)
{
    S8 l18 = D_800BCBD0;
    S8 l20 = D_800BCBD8;
    short *p = (short *)((char *)D_800BCE54 + 0x29C);
    int r;

    if (p[1] == 0) {
        r = func_80034360(((short *)&l20)[0] + 0x3A, ((short *)&l20)[1] + (D_800B0AF4[0] + 5), a0, a1, D_800B0AB8, 0x60);
        r = func_800346C0(a0, r, 0x35);
    } else {
        r = func_80034360(((short *)&l20)[0] + 0x3A, ((short *)&l20)[1] + (D_800B0AF4[0] + 5), a0, a1, D_800B0AB8, 0x40);
        r = func_800346C0(a0, r, 0x55);
    }
    if (p[1] == 1) {
        r = func_80034360(((short *)&l20)[0] + 0x40, ((short *)&l20)[1] + (D_800B0AF8[0] + 5), a0, r, D_800B0AC0, 0x60);
        r = func_800346C0(a0, r, 0x35);
    } else {
        r = func_80034360(((short *)&l20)[0] + 0x40, ((short *)&l20)[1] + (D_800B0AF8[0] + 5), a0, r, D_800B0AC0, 0x40);
        r = func_800346C0(a0, r, 0x55);
    }
    ((unsigned short *)&l20)[1] += *(unsigned short *)((char *)D_800B0AF4 + p[1] * 4);
    r = func_800343C8(a0, r, &l20, 1);
    r = func_800346C0(a0, r, 0x55);
    r = func_800343C8(a0, r, &l18, 2);
    r = func_80034360(0x7D, 0x5A, a0, r, D_800B0AC8, 0xC0);
    func_800346C0(a0, r, 0x15);
}
