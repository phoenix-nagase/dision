#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

#define itob(v) ((v) / 10 * 16 + (v) % 10)

CdlLOC *CdIntToPos(int i, CdlLOC *p) {
    i += 150;
    p->sector = itob(i % 75);
    i /= 75;
    p->second = itob(i % 60);
    i /= 60;
    p->minute = itob(i);
    return p;
}

/* CdPosToInt: converts a BCD minute/second/frame position to a sector number. */
int CdPosToInt(CdlLOC *p) {
    return ((((p->minute >> 4) * 10 + (p->minute & 0xF)) * 60 + ((p->second >> 4) * 10 + (p->second & 0xF))) * 75
            + ((p->sector >> 4) * 10 + (p->sector & 0xF))) - 150;
}
