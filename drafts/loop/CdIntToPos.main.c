/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 260, built 272 (61 word(s) differ word by word) */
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

CdlLOC *CdIntToPos(int i, CdlLOC *p)
{
    int sec, min;

    i += 150;
    sec = i / 75;
    min = sec / 60;
    sec -= min * 60;

    p->sector = (i % 75) / 10 * 16 + (i % 75) % 10;
    p->second = (sec / 10) * 16 + sec % 10;
    p->minute = (min / 10) * 16 + min % 10;

    return p;
}
