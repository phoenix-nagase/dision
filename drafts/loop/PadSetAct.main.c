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
extern int _padSetAct();

int PadSetAct(int a0, int a1, int a2)
{
    return _padSetAct(D_80194EBC(a0), a1, a2);
}
