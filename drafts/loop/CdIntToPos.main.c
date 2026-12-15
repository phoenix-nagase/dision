/* claude-sonnet-5-5, round 1 of 4: size differs: retail 260, built 256 (61 word(s) differ word by word) */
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

#define ITOB(v) ((((v) / 10) << 4) + (v) % 10)

CdlLOC *CdIntToPos(int i, CdlLOC *p)
{
    i += 150;
    p->minute = ITOB(i / 75 / 60);
    p->second = ITOB(i / 75 % 60);
    p->sector = ITOB(i % 75);
    return p;
}
