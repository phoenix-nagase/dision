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

extern int D_801931B4;   /* CD_cbready */
extern int D_801931B0;   /* CD_cbsync */
extern unsigned char D_801931CD;   /* CD_com */
int CD_datasync(int mode);
extern int D_801931B8;   /* CD_debug */
void CD_flush(void);
int CD_getsector(int a0, int a1);
int CD_getsector2(int a0, int a1);   /* CD_getsector */
extern unsigned char D_801931CC;   /* CD_mode */
extern unsigned char D_801931C8;   /* CD_pos */
int CD_ready(int mode, unsigned char *result);
extern WordByte D_801931BC;   /* CD_status */
int CD_sync(int mode, unsigned char *result);
int CD_vol(unsigned char *a);

int CdStatus(void) {
    return D_801931BC.byte;
}

int CdMode(void) {
    return D_801931CC;
}

int CdLastCom(void) {
    return D_801931CD;
}

CdlLOC *CdLastPos(void) {
    return (CdlLOC *)&D_801931C8;
}

void CD_initintr(void);
int CD_init(void);
int CD_initvol(void);

int CdReset(int mode)
{
    if (mode == 2) {
        CD_initintr();
        return 1;
    }
    if (CD_init() != 0)
        return 0;
    if (mode == 1) {
        if (CD_initvol() != 0)
            return 0;
    }
    return 1;
}

void CdFlush(void) {
    CD_flush();
}

int CdSetDebug(int value) {
    int previous = D_801931B8;

    D_801931B8 = value;
    return previous;
}

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", D_80122D68);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName1B);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName16);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName15);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName14);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName13);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName11);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName10);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdUnusedName);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName0E);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName0D);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName0C);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName0B);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName0A);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName09);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName08);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName07);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName06);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName05);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName04);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName03);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName02);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName01);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdCommandName00);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdInterruptName5);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdInterruptName4);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdInterruptName3);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdInterruptName2);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdInterruptName1);
INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_sys", cdInterruptName0);

extern char D_80122D68[];
extern char *cdCommandNames[32];
extern char *cdInterruptNames[8];

char *CdComstr(u_char id) {
    unsigned int index;

    index = id & 0xFF;
    if (index >= 0x1C) {
        return D_80122D68;
    }
    return cdCommandNames[index];
}

char *CdIntstr(u_char id) {
    unsigned int index;

    index = id & 0xFF;
    if (index >= 7) {
        return D_80122D68;
    }
    return cdInterruptNames[index];
}

/* Forwards both its arguments and the result: its callers pass two values
   and test what comes back. */
int CdSync(int a, u_char *b) {
    return CD_sync(a, (unsigned char *)b);
}

int CdReady(int mode, u_char *result) {
    return CD_ready(mode, result);
}

CdlCB CdSyncCallback(CdlCB value) {
    int previous = D_801931B0;

    D_801931B0 = (int)value;
    return (CdlCB)previous;
}

CdlCB CdReadyCallback(CdlCB value) {
    int previous = D_801931B4;

    D_801931B4 = (int)value;
    return (CdlCB)previous;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_sys", CdControl);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_sys", CdControlF);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_sys", CdControlB);

int CdMix(CdlATV *vol) {
    CD_vol((unsigned char *)vol);
    return 1;
}

int CdGetSector(void *madr, int size) {
    return CD_getsector((int)madr, size) == 0;
}

int CdGetSector2(void *madr, int size) {
    return CD_getsector2((int)madr, size) == 0;
}

DmaHandler CdDataCallback(DmaHandler func)
{
    return DMACallback(3, func);
}

int CdDataSync(int mode) {
    return CD_datasync(mode);
}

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
