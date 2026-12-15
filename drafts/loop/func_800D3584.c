/* claude-sonnet-5-5, round 7 of 7: 2 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern short D_800DD5F0;
extern char D_800CC078[];
extern char D_800CC080[];
extern char D_800CC088[];

void func_800D3584(void)
{
    int s3;
    int i;
    int j;
    int k;
    int x;

    s3 = func_800D3D90(D_800DD9D0->f5A);
    func_800D7D08(4);
    func_800D7C60(0x80, 0x80, 0x80);
    func_800D7C88(2);
    func_800D7C40(0x6A, 0xA6);
    func_800D8AA0(D_800CC078);
    func_800D7C40(0x6A, 0xDA);
    func_800D8AA0(D_800CC080);
    func_800D7C40(0x6A, 0x10E);
    func_800D8AA0(D_800CC088);
    if (*(s32 *)((char *)D_800BCE60 + 0x130) & 2) {
        if (D_800DD5F0 < 2)
            D_800DD5F0++;
        else
            D_800DD5F0 = 0;
        func_8002DB4C(0x3D);
    }
    if (*(s32 *)((char *)D_800BCE60 + 0x130) & 1) {
        if (D_800DD5F0 > 0)
            D_800DD5F0--;
        else
            D_800DD5F0 = 2;
        func_8002DB4C(0x3D);
    }
    if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x10) {
        *(s32 *)((char *)D_800BCE60 + 0x394) = D_800DD5F0;
        j = 0;
        do {
            *((char *)D_800BCE60 + j + 0xD0C) = 0;
            *(u16 *)((char *)D_800BCE60 + (j << 1) + 0xBA4) = 0xD2F0;
            *(s32 *)((char *)D_800BCE60 + (j << 2) + 0xE4C) = 0;
            *(s32 *)((char *)D_800BCE60 + (j << 2) + 0xF3C) = 0;
            j++;
        } while (j < 0x3C);
        D_800DD9D0->f4C = 0xB;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x59);
        *(s16 *)((char *)D_800BCE60 + 0x954) = 2;
        *(s16 *)((char *)D_800BCE60 + 0x38C) = 1;
    } else if (*(s32 *)((char *)D_800BCE60 + 0x12C) & 0x20) {
        D_800DD9D0->f4C = 9;
        D_800DD9D0->f4E = 0;
        func_8002DB4C(0x3B);
    }
    i = 0;
    k = 6;
    do {
        if (i == D_800DD5F0)
            func_800DA9A8(k, 0);
        else
            func_800DA9A8(k, 1);
        k++;
        i++;
    } while (i < 3);
    if (s3 == 2 || s3 == 6) {
        D_800DD9D0->f4C = 2;
        D_800DD9D0->f4E = 0;
        func_800DBF6C(0x6F, 0x94, 0, 0);
    }
}
