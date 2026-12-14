#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_800B61C8;   /* CD_debug */
int CdReadMode(int value);   /* CdSetDebug */
extern int D_800B61C4;   /* cd_read_callback */

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_cdread", func_800A5598);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_cdread", func_800A55CC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_cdread", func_800A5840);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_cdread", func_800A5910);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_cdread", CdReadBreak);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_cdread", CdRead);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_cdread", CdReadSync);

CdlCB CdReadCallback(CdlCB value) {
    int previous = D_800B61C4;

    D_800B61C4 = (int)value;
    return (CdlCB)previous;
}

/* CdSetDebug */
int CdReadMode(int value) {
    int previous = D_800B61C8;

    D_800B61C8 = value;
    return previous;
}
