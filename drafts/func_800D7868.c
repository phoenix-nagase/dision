#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"
extern int func_800D783C(unsigned char *a);

void func_800D7868(u8 *str)
{
    u8 buf[0x80];
    struct { u16 x, y, w, h; } rect = { 0x340, 0x100, 4, 0x10 };
    u16 *g;
    u8 *out;
    s32 row;
    s32 b;
    s32 t;

    while (*str != 0) {
        g = (u16 *)func_800D783C(str);
        if ((s32)g != -1) {
            out = buf;
            for (row = 0; row < 15; row++, g++) {
                for (b = 7; b >= 0; b--) {
                    if (b % 2 == 1) {
                        *out = (*g >> b) & 1;
                    } else {
                        u8 *p = out++;
                        t = *p;
                        if ((*g >> b) & 1) {
                            t |= 0x10;
                        }
                        *p = t;
                    }
                }
                for (b = 15; b >= 8; b--) {
                    if (b % 2 == 1) {
                        *out = (*g >> b) & 1;
                    } else {
                        u8 *p = out++;
                        t = *p;
                        if ((*g >> b) & 1) {
                            t |= 0x10;
                        }
                        *p = t;
                    }
                }
            }
            for (row = 0x78; row < 0x80; row++) {
                buf[row] = 0;
            }
        } else {
            out = buf;
            for (row = 0x7F; row >= 0; row--) {
                *out++ = 0;
            }
        }
        func_800AA8E0((RECT *)&rect, (u_long *)buf);
        rect.x += 4;
        if ((rect.x & 0x3F) == 0) {
            rect.x -= 0x40;
            rect.y += 0x10;
        }
        str += 2;
    }
}
