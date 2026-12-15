/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 152, built 160 (14 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

extern char D_80122A28[];
extern void *D_80192F20;
extern int func_80125D2C();

int ClearImage2(RECT *rect, u_char r, u_char g, u_char b)
{
    func_80125D2C(D_80122A28, rect);
    return ((int (*)(unsigned int, RECT *, int, unsigned int))((unsigned int *)D_80192F20)[2])(
        ((unsigned int *)D_80192F20)[3], rect, 8,
        (b << 16) | ((g << 8) | 0x80000000) | r);
}
