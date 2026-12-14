#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_8019311C;   /* CD_debug */
int CdReadMode(int value);   /* CdSetDebug */
extern int D_80193118;   /* cd_read_callback */
int func_8012C2B4(int);   /* cd_read_retry */
extern CdReadState D_801934E8;   /* cd_read_state */

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_cdread", func_8012BF68);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_cdread", func_8012C1E0);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_cdread", func_8012C2B4);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_cdread", CdReadBreak);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_cdread", CdRead);

/* Polls until the CD state settles or times out (always once when a is nonzero); returns the result or -1. */
int CdReadSync(int a, u_char *b) {
    int r;
    do {
        r = -1;
        if (VSync(-1) <= D_801934E8.start + 0x4B0) {
            if (D_801934E8.remain < 0 || VSync(-1) > D_801934E8.ltime + 0x3C) {
                func_8012C2B4(1);
                r = D_801934E8.nsector;
            } else {
                r = D_801934E8.remain;
            }
        }
    } while (a == 0 && r > 0);
    CdReady(1, (unsigned char *)b);
    return r;
}

CdlCB CdReadCallback(CdlCB value) {
    int previous = D_80193118;

    D_80193118 = (int)value;
    return (CdlCB)previous;
}

/* CdSetDebug */
int CdReadMode(int value) {
    int previous = D_8019311C;

    D_8019311C = value;
    return previous;
}
