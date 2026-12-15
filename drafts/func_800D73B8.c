#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"
extern s32 func_800AF3E8(s32, s32, s32);

s32 func_800D73B8(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 fd;
    s32 r;
    s32 sum;
    s32 *p;
    s32 i;

    if (func_800D3D60() == 0) {
        return 0;
    }
    if (D_800DDA48->f35A == 0) {
        D_800DDA48->f35A = 1;
        D_800DDA48->f358 = 0;
    }
    if (D_800DDA48->f336 == 0) {
        sum = 0x41434533;
        p = (s32 *)D_800DDA48->f314 + 1;
        for (i = 0x5E; i >= 0; i--) {
            sum ^= *p++;
        }
        *(s32 *)D_800DDA48->f314 = sum;
        fd = func_800AF3D8(D_800DDA48->f2B4[arg0], 0x8002);
        D_800DDA48->f3C = fd;
        if (fd == -1) {
            if (D_800DDA48->f358 < 3) {
                D_800DDA48->f358++;
                return 0;
            }
            func_800D3CE8();
            D_800DDA48->f35A = 0;
            return -1;
        }
        func_800AF3E8(fd, arg2 * 0x180 + (arg1 * 0x900 + 0x1080), 0);
        func_800AF408(D_800DDA48->f3C, D_800DDA48->f314, 0x180);
        D_800DDA48->f336 = 1;
    }
    r = func_800D3EA8(arg0, 0);
    if (r == -1) {
        return 0;
    }
    func_800AF418(D_800DDA48->f3C);
    D_800DDA48->f336 = 0;
    if (r != 0) {
        if (D_800DDA48->f358 < 3) {
            D_800DDA48->f358++;
            return 0;
        }
        func_800D3CE8();
        D_800DDA48->f35A = 0;
        return -1;
    }
    if (arg3 == 1) {
        func_800D3CE8();
    }
    return 1;
}
