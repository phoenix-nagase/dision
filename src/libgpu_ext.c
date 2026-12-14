#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

/* Psy-Q LoadTPage: loads a 4, 8 or 16-bit texture image at (x, y) and returns its texture page word. */
u_short LoadTPage(u_long *pix, int tp, int abr, int x, int y, int w, int h) {
    RECT rect;
    rect.x = x;
    rect.y = y;
    rect.h = h;
    switch (tp) {
    case 0:
        rect.w = w / 4;
        break;
    case 1:
        rect.w = w / 2;
        break;
    case 2:
        rect.w = w;
        break;
    }
    LoadImage(&rect, pix);
    return GetTPage(tp, abr, x, y);
}

/* LoadClut: uploads a 256-entry palette and returns its id. */
u_short LoadClut(u_long *data, int x, int y)
{
    RECT rect;

    rect.x = x;
    rect.y = y;
    rect.w = 0x100;
    rect.h = 1;
    LoadImage(&rect, data);
    return GetClut(x, y);
}

/* LoadClut2: as LoadClut for a 16-entry palette. */
u_short LoadClut2(u_long *data, int x, int y)
{
    RECT rect;
    rect.w = 0x10;
    rect.x = x;
    rect.y = y;
    rect.h = 1;
    LoadImage(&rect, data);
    return GetClut(x, y) & 0xFFFF;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libgpu_ext", SetDefDrawEnv);

/* SetDefDispEnv: display area from the arguments, screen area and flags clear. */
DISPENV *SetDefDispEnv(DISPENV *env, int x, int y, int w, int h) {
    env->disp.x = x;
    env->disp.y = y;
    env->disp.w = w;
    env->disp.h = h;
    env->screen.x = 0;
    env->screen.y = 0;
    env->screen.w = 0;
    env->screen.h = 0;
    env->isrgb24 = 0;
    env->isinter = 0;
    env->pad1 = 0;
    env->pad0 = 0;
    return env;
}
