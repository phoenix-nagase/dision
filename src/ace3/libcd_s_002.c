#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_s_002", CdIntToPos);

/* CdPosToInt: converts a BCD minute/second/frame position to a sector number. */
int CdPosToInt(CdlLOC *p) {
    return ((((p->minute >> 4) * 10 + (p->minute & 0xF)) * 60 + ((p->second >> 4) * 10 + (p->second & 0xF))) * 75
            + ((p->sector >> 4) * 10 + (p->sector & 0xF))) - 150;
}
