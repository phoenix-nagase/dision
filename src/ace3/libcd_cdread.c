#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

#include "psyq/stdio.h"

int func_800A5910(int mode);
void cdReadDmaComplete(void);

extern CdlCB cdReadCompletion;
extern int cdReadModeFlags;
extern CdReadState45 cdReadState;

void cdPauseComplete(u_char intr, u_char *result)
{
    CdSyncCallback(cdReadState.oldsync);
    cdReadState.pausing = 0;
}

/* In DMA mode the data callback advances the sector after transfer.
   Reading a header must not count as a second data transfer. */
void cdReadReady(unsigned char intr, unsigned char *result)
{
    int p[3];

    cdReadState.result = result;
    if (intr == 1) {
        if (cdReadState.remain > 0) {
            if (cdReadState.sectsize == 0x200) {
                if (cdReadModeFlags & 1) {
                    CdDataCallback(0);
                    CdGetSector2(p, 3);
                    CdDataSync(0);
                    CdDataCallback(cdReadDmaComplete);
                } else {
                    CdGetSector(p, 3);
                }
                if (CdPosToInt((CdlLOC *)p) != cdReadState.pos) {
                    puts("CdRead: sector error\n");
                    cdReadState.remain = -1;
                }
            }
            if (cdReadModeFlags & 1) {
                CdGetSector2(cdReadState.buf, cdReadState.sectsize);
            } else {
                CdGetSector(cdReadState.buf, cdReadState.sectsize);
                cdReadState.buf += cdReadState.sectsize;
                cdReadState.remain--;
                cdReadState.pos++;
            }
        }
    } else {
        cdReadState.remain = -1;
    }
    cdReadState.ltime = VSync(-1);
    if (cdReadState.remain < 0)
        func_800A5910(1);
    if (VSync(-1) > cdReadState.start + 1200)
        cdReadState.remain = -1;
    if (cdReadState.remain == 0 || VSync(-1) > cdReadState.start + 1200) {
        CdReadyCallback(cdReadState.oldready);
        if (cdReadModeFlags & 1)
            CdDataCallback(cdReadState.olddata);
        CdSyncCallback(cdPauseComplete);
        CdControlF(9, 0);
        cdReadState.pausing = 1;
        if (cdReadCompletion)
            cdReadCompletion(cdReadState.remain == 0 ? 2 : 5, result);
    }
}

void cdReadDmaComplete(void)
{
    cdReadState.buf += cdReadState.sectsize;
    cdReadState.remain--;
    cdReadState.pos++;
    if (cdReadState.remain == 0) {
        CdReadyCallback(cdReadState.oldready);
        if (cdReadModeFlags & 1)
            CdDataCallback(cdReadState.olddata);
        CdSyncCallback(cdPauseComplete);
        CdControlF(9, 0);
        cdReadState.pausing = 1;
        if (cdReadCompletion)
            cdReadCompletion(2, cdReadState.result);
    }
}

const char cdReadShellOpen[] = "CdRead: Shell open...\n";
const char cdReadRetry[] = "CdRead: retry...\n";

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_cdread", func_800A5910);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_cdread", CdReadBreak);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libcd_cdread", CdRead);

/* The read stays busy until the pause callback runs after the last sector. */
int CdReadSync(int mode, u_char *result)
{
    int remaining;
    volatile int *pausing;

    do {
        int expired = VSync(-1) > cdReadState.start + 0x4B0;
        pausing = &cdReadState.pausing;
        if (!expired) {
            if (cdReadState.remain < 0 || VSync(-1) > cdReadState.ltime + 0x3C) {
                func_800A5910(1);
                remaining = cdReadState.nsector;
            } else {
                remaining = cdReadState.remain;
            }
        } else {
            remaining = -1;
        }
    } while (mode == 0 && ((*pausing && remaining == 0) || remaining > 0));
    CdReady(1, result);
    if (*pausing && remaining == 0)
        remaining = 1;
    return remaining;
}

CdlCB CdReadCallback(CdlCB value) {
    CdlCB previous = cdReadCompletion;

    cdReadCompletion = value;
    return previous;
}

int CdReadMode(int value) {
    int previous = cdReadModeFlags;

    cdReadModeFlags = value;
    return previous;
}
