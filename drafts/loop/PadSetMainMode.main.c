/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 72, built 80 (2 word(s) differ word by word) */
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

extern int (*D_80194EBC)();
extern int _padSetMainMode();

int PadSetMainMode(int a0, int a1, int a2)
{
    int r;

    r = D_80194EBC(a0);
    return _padSetMainMode(r, a1 & 0xFF, a2 & 0xFF);
}
