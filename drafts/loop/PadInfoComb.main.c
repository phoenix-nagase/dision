/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 168, built 176 (2 word(s) differ word by word) */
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

extern unsigned char *(*D_80194EBC)();

int PadInfoComb(int a0, int a1, int a2)
{
    unsigned char *p;
    unsigned char *e;

    p = D_80194EBC(a0);
    if (a1 < 0)
        return p[0xEA];
    if (a1 >= p[0xEA])
        return 0;

    e = *(unsigned char **)(p + 8) + (a1 << 3);
    if (a2 < 0)
        return e[0];
    if (a2 >= e[0])
        return 0;

    return (*(unsigned char **)(e + 4))[a2];
}
