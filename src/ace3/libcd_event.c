#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int CD_init(void);
extern int CD_initvol(void);

void func_800A2E4C(void);   /* def_cbready */
void func_800A2E24(void);   /* def_cbsync */

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_event", CdInit);

int tryCdInit(void)
{
    if (CD_init() != 0)
        return 0;
    return CD_initvol() == 0;
}

/* def_cbsync */
/* Three wrappers that forward one fixed pair of arguments. The last two are
   byte-identical to each other. */
void func_800A2E24(void) {
    DeliverEvent(0xF0000003, 0x20);
}

/* def_cbready */
void func_800A2E4C(void) {
    DeliverEvent(0xF0000003, 0x40);
}

/* def_cbready */
void func_800A2E74(void) {
    DeliverEvent(0xF0000003, 0x40);
}
