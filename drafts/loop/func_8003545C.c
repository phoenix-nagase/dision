/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: 10 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern u16 D_800104AC[];
extern char D_800B0AD0[];
extern char D_80023610[];

int func_800346C0(int, int, int);
int func_80034360(int, int, int, int, int, int);
int func_8003563C(int, int, int, int, int, char *);

int func_8003545C(int a0, int a1)
{
    int s0;
    int s2;
    int v0;
    int v1;

    s2 = a0;
    v0 = *(s32 *)((char *)D_800BCE60 + 0x28);
    v0 = D_800104AC[((v0 << 9) & 0x3E00)];
    v0 = ((s16)v0 >> 3) + 0x800;
    s0 = (v0 * 9) >> 8;

    v0 = func_800346C0(a0, a1, 0x35);
    v0 = func_80034360(0x10, 0x1C, s2, v0, (int)D_800B0AD0, s0);
    v0 = func_80034360(0x2D, 0x1C, s2, v0, (int)(D_800B0AD0 + 8), s0);
    a1 = func_800346C0(s2, v0, 0x35);
    v1 = *(s32 *)((char *)D_800BCE54 + 0xC);

    if (v1 >= 0x5B) {
        v1 = (v1 - 0x5A) << 2;
        if (v1 >= 0x41) {
            v1 = 0x40;
        }
        a1 = func_8003563C(s2, a1, 0x30, 0xD4, v1 << 8, D_80023610);
    }

    return a1;
}
