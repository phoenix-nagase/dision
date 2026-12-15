/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 212, built 224 (3 word(s) differ word by word) */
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

extern void *(*D_80194EBC)();

int PadInfoAct(int port, int act, int id)
{
    u8 *p;

    p = D_80194EBC(port);
    if (act < 0)
        return p[0xE9];
    if (act >= p[0xE9])
        return 0;
    p = *(u8 **)(p + 4) + act * 5;
    switch (id) {
    case 1:
        return p[0];
    case 2:
        return p[1];
    case 3:
        return p[2];
    case 4:
        return p[3];
    case 5:
        return p[4];
    }
    return 0;
}
