#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

#include "psyq/stdio.h"

int cdStartRead(int mode);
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
        cdStartRead(1);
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

int cdStartRead(int mode)
{
    unsigned char param[4];
    unsigned char m;
    /* FAKE(asm): the sector mode address goes in s1. */
    register volatile int *md __asm__("$17");
    volatile CdReadState45 *state;

    CdSyncCallback(0);
    CdReadyCallback(0);
    if (cdReadModeFlags & 1)
        CdDataCallback(0);
    if (CdStatus() & 0x10) {
        if ((VSync(-1) & 0x3F) == 0)
            puts(cdReadShellOpen);
        CdControlF(1, 0);
        state = &cdReadState;
        state->start = VSync(-1);
        cdReadState.remain = -1;
        return cdReadState.remain;
    }
    if (mode) {
        puts(cdReadRetry);
        {
            /* FAKE(asm): supply independent null arguments to Pause from MIPS zero. */
            register int zero __asm__("$0");
            __asm__ ("" : "=r"(zero));
            CdControl(9, (u8 *)zero, (u8 *)zero);
        }
        if (CdControl(2, (u_char *)CdLastPos(), 0) == 0) {
            goto failure; /* FAKE(goto): share the seek and mode error exit. */
        }
    }
    CdFlush();
    md = &cdReadState.mode;
    m = *md;
    param[0] = m;
    /* FAKE(asm): keep the mode pointer through the parameter store. */
    __asm__ volatile("" : : "r"(md));
    if (m != CdMode() || mode) {
        if (CdControl(14, param, 0) == 0) {
failure:
            cdReadState.remain = -1;
            return cdReadState.remain;
        }
    }
    cdReadState.pos = CdPosToInt(CdLastPos());
    CdReadyCallback(cdReadReady);
    if (cdReadModeFlags & 1)
        CdDataCallback(cdReadDmaComplete);
    cdReadState.buf = cdReadState.addr;
    CdControlF(6, 0);
    cdReadState.remain = cdReadState.nsector;
    cdReadState.ltime = VSync(-1);
    return cdReadState.remain;
}

static inline int waitForPause(int useResult)
{
    unsigned int start;

    if (!cdReadState.pausing)
        return 1;
    start = VSync(-1);
    while (cdReadState.pausing) {
        if (VSync(-1) - start > 120) {
            CdSyncCallback(cdReadState.oldsync);
            cdReadState.pausing = 0;
            if (!useResult)
                /* FAKE(asm): finish the timeout store before jumping when the result is discarded. */
                __asm__ volatile(".set push\n\t.set noreorder\n\t.set pop" : : : "memory");
            return -1;
        }
    }
    return 0;
}

void CdReadBreak(void)
{
    if (cdReadModeFlags & 1)
        CdDataSync(0);
    cdReadState.remain = 0;
    if (waitForPause(1)) {
        CdReadyCallback(cdReadState.oldready);
        if (cdReadModeFlags & 1)
            CdDataCallback(cdReadState.olddata);
        CdSyncCallback(cdPauseComplete);
        CdControlF(9, 0);
        cdReadState.pausing = 1;
        waitForPause(0);
    }
}

int CdRead(int sectors, u_long *buf, int mode)
{
    int m;

    waitForPause(0);
    cdReadState.mode = mode;
    m = cdReadState.mode & 0x30;
    switch (m) {
    case 0:
        cdReadState.sectsize = 0x200;
        break;
    case 0x20:
        cdReadState.sectsize = 0x249;
        break;
    default:
        cdReadState.sectsize = 0x246;
        break;
    }
    cdReadState.mode |= 0x20;
    cdReadState.addr = buf;
    cdReadState.nsector = sectors;
    cdReadState.oldsync = CdSyncCallback(0);
    cdReadState.oldready = CdReadyCallback(0);
    if (cdReadModeFlags & 1)
        cdReadState.olddata = CdDataCallback(0);
    cdReadState.start = VSync(-1);
    /* FAKE(asm): keep the start store before the CdStatus call, outside its delay slot. */
    __asm__ volatile(".set push\n\t.set noreorder\n\t.set pop" : : : "memory");
    if (CdStatus() & 0xE0) {
        /* FAKE(asm): use independent MIPS zero operands for both Pause pointers. */
        register int zero __asm__("$0");
        register int pause __asm__("$4") = 9;
        __asm__ ("" : "=r"(zero) : "r"(pause));
        CdControlB(pause, (u8 *)zero, (u8 *)zero);
    }
    return cdStartRead(0) > 0;
}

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
                cdStartRead(1);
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
