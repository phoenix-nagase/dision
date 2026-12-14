/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 216, built 196 (43 word(s) differ word by word) */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"

extern char D_800DD9D0[];
int func_800D3D90(int);
void func_800DA9A8(int, int);
void func_800DA828(int);
void func_8002DB4C(int);

void func_800D1C18(void) {
    int x;
    int y;

    x = func_800D3D90(0);
    y = func_800D3D90(1);
    if (x == 2 || x == 6) {
        if (y == 2 || y == 6) {
            if (*(int *)((char *)D_800BCE60 + 0x12C) & 0x20) {
                char *p = D_800DD9D0;
                *(short *)(p + 0xC) = 2;
                *(short *)(p + 0xE) = 0;
                func_800DA828(0x9E);
                func_8002DB4C(0x59);
                *(char *)(p + 0xD0) = 0;
            }
            return;
        }
    }
    *(short *)(D_800DD9D0 + 0x4C) = 0;
    *(short *)(D_800DD9D0 + 0x4E) = 0;
    *(char *)(D_800DD9D0 + 0xD0) = 0;
    func_800DA9A8(1, 7);
    func_800DA9A8(4, 5);
}
