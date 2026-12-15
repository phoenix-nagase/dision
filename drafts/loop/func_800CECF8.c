/* claude-sonnet-5-5, round 2 of 5: size differs: retail 468, built 460 (43 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern char D_800CBFF4[];
extern char D_800CBFFC[];
extern char D_800CC004[];

void func_800CECF8(void)
{
    int s2, s0, s1, j;
    char *base = (char *)D_800BCE60;

    s2 = *(int *)(base + 0x394);
    s0 = *(int *)(base + 0x130);
    s1 = *(int *)(base + 0x12C);
    if (s2 < 0) {
        s2 = 0;
    } else if (s2 >= 3) {
        s2 = 2;
    }
    func_800D7D08(4);
    func_800D7C60(0x80, 0x80, 0x80);
    func_800D7C88(2);
    func_800D7C40(0x6A, 0xA6);
    func_800D8AA0(D_800CBFF4);
    func_800D7C40(0x6A, 0xDA);
    func_800D8AA0(D_800CBFFC);
    func_800D7C40(0x6A, 0x10E);
    func_800D8AA0(D_800CC004);
    if (s1 & 0x20) {
        D_800DD9D0->f4C = 0;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x3B);
    } else if (s1 & 0x10) {
        D_800DD9D0->f4C = 3;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x59);
    } else if (s0 & 3) {
        if (s0 & 2) {
            s2 = (s2 + 1) % 3;
        }
        if (s0 & 1) {
            s2 = (s2 + 2) % 3;
        }
        *(int *)((char *)D_800BCE60 + 0x394) = s2;
        func_8002DB4C(0x3D);
    }
    s1 = 0;
    j = 6;
    do {
        int a;
        if (s1 == s2) {
            a = 0;
        } else {
            a = 1;
        }
        func_800DA9A8(j, a);
        j++;
        s1++;
    } while (s1 < 3);
    D_800DD9D0->f48 = D_800DD9D0->f48 + 1;
}
