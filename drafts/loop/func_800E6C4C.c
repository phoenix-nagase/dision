/* claude-sonnet-5-5, round 2 of 5: size differs: retail 432, built 440 (97 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char D_800CCE48[];
extern char D_800CCE50[];
extern char D_800CCE58[];
extern char D_800CCE60[];
extern char D_800CCE68[];
extern int func_800E44E0();
extern int func_800E435C();
extern int func_800E43B4();
extern int func_800E4518();
extern int func_800E45AC();

void func_800E6C4C(int a, int b, int c)
{
    int mask;
    unsigned char u;
    int arg;

    mask = func_800E458C();
    func_800F35B8(4);
    func_800F33F8(2);
    func_800F34C8(1, 10, 20);
    func_800F34B0(func_800DEEA8(15));
    func_800F33D0(0x80, 0x80, 0x80);
    func_800F35B8(3);
    if (c == 1) goto none;
    u = a;
    if (!(mask & (1 << u))) goto none;
    func_800F33A8(0x5E, 0x126);
    func_800F4AE0(func_800E44E0(u));
    func_800F33A8(0x5E, 0x13D);
    func_800F4AE0((int)D_800CCE50);
    func_800F33A8(0x8C, 0x13D);
    func_800F4AE0(func_800E435C(u));
    func_800F33A8(0x5E, 0x14E);
    func_800F4AE0((int)D_800CCE58);
    func_800F33A8(0x8C, 0x14E);
    func_800F4AE0(func_800E43B4(u));
    func_800F33A8(0x5E, 0x160);
    func_800F4AE0((int)D_800CCE60);
    func_800F33A8(0x8C, 0x161);
    func_800F4AE0(func_800E4518(u));
    func_800F33A8(0x5E, 0x171);
    func_800F4AE0((int)D_800CCE68);
    func_800F33A8(0x8C, 0x171);
    arg = func_800E45AC(b & 0xFF);
    goto end;
none:
    func_800F33A8(0x8C, 0x14B);
    arg = (int)D_800CCE48;
end:
    func_800F4AE0(arg);
}
