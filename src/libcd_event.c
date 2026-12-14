#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

void func_8012954C(void);   /* def_cbready */
void func_80129524(void);   /* def_cbsync */

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_event", CdInit);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_event", func_801294E8);

/* def_cbsync */
/* Three wrappers that forward one fixed pair of arguments. The last two are
   byte-identical to each other. */
void func_80129524(void) {
    DeliverEvent(0xF0000003, 0x20);
}

/* def_cbready */
void func_8012954C(void) {
    DeliverEvent(0xF0000003, 0x40);
}

/* def_cbready */
void func_80129574(void) {
    DeliverEvent(0xF0000003, 0x40);
}
