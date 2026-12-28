#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"
#include "psyq/stdio.h"

int cdStartRead(int);
void cdReadDmaComplete(void);

extern CdlCB cdReadCompletion;
extern int cdReadModeFlags;
extern CdReadState cdReadState;

const char cdReadSectorError[] = "CdRead: sector error\n";
const char cdReadShellOpen[] = "CdRead: Shell open...\n";
const char cdReadRetry[] = "CdRead: retry...\n";

void cdReadReady(unsigned char intr, unsigned char *result)
{
    int p[3];
    CdReadState *state;
    u_char *volatile *savedResult;
    volatile int *remaining;
    volatile int *lastTime;
    int now;
    CdReadState *timing;

    state = &cdReadState;
    savedResult = &state->result;
    remaining = &state->remain;
    *savedResult = result;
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
                    puts(cdReadSectorError);
                    {
                        /* FAKE(asm): recover the state base in v1 on a sector error. */
                        register CdReadState *ptr __asm__("$3") = &cdReadState;
                        __asm__ ("" : "=r"(ptr) : "0"(ptr));
                        ptr->remain = -1;
                    }
                }
            }
            if (cdReadModeFlags & 1) {
                CdGetSector2(cdReadState.buf, cdReadState.sectsize);
            } else {
                CdGetSector(cdReadState.buf, cdReadState.sectsize);
                {
                    /* FAKE(asm): recover the state base in a0 after synchronous transfer. */
                    register CdReadState *ptr __asm__("$4") = &cdReadState;
                    __asm__ ("" : "=r"(ptr) : "0"(ptr));
                    ptr->buf = cdReadState.buf + cdReadState.sectsize;
                    ptr->remain = ptr->remain - 1;
                    ptr->pos = ptr->pos + 1;
                }
            }
        }
    } else {
        *remaining = -1;
    }
    now = VSync(-1);
    timing = &cdReadState;
    lastTime = &timing->ltime;
    remaining = &timing->remain;
    *lastTime = now;
    if (cdReadState.remain < 0)
        cdStartRead(1);
    if (VSync(-1) > cdReadState.start + 1200)
        *remaining = -1;
    if (cdReadState.remain == 0 || VSync(-1) > cdReadState.start + 1200) {
        CdReadyCallback(cdReadState.oldready);
        if (cdReadModeFlags & 1)
            CdDataCallback(cdReadState.olddata);
        CdControlB(9, 0, 0);
        CdSyncCallback(cdReadState.oldsync);
        if (cdReadCompletion)
            cdReadCompletion(cdReadState.remain == 0 ? 2 : 5, result);
    }
}

/* DMA completion advances the buffer and restores callbacks after the last sector. */
void cdReadDmaComplete(void)
{
    cdReadState.buf += cdReadState.sectsize;
    cdReadState.remain = cdReadState.remain - 1;
    cdReadState.pos = cdReadState.pos + 1;
    if (cdReadState.remain == 0) {
        CdReadyCallback(cdReadState.oldready);
        if (cdReadModeFlags & 1)
            CdDataCallback(cdReadState.olddata);
        CdControlB(9, 0, 0);
        CdSyncCallback(cdReadState.oldsync);
        if (cdReadCompletion)
            cdReadCompletion(2, cdReadState.result);
    }
}

int cdStartRead(int mode)
{
    unsigned char param[4];
    unsigned char m;
    /* FAKE(asm): the sector mode address goes in s1. */
    register volatile int *md __asm__("$17");
    CdReadState *read;
    CdReadState *state;
    volatile int *remaining;
    volatile int *start;
    int frame;
    CdlCB cb;
    int position;
    volatile int *pos;
    u_long *volatile *buffer;

    CdSyncCallback(0);
    CdReadyCallback(0);
    if (cdReadModeFlags & 1)
        CdDataCallback(0);
    if (CdStatus() & 0x10) {
        if ((VSync(-1) & 0x3F) == 0)
            puts(cdReadShellOpen);
        CdControlF(1, 0);
        frame = VSync(-1);
        state = &cdReadState;
        remaining = &state->remain;
        start = &state->start;
        *start = frame;
        *remaining = -1;
        return cdReadState.remain;
    }
    if (mode) {
        puts(cdReadRetry);
        CdControl(9, 0, 0);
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
            {
                /* FAKE(asm): reload the base in v0 on the shared failure path. */
                register CdReadState *failed __asm__("$2") = &cdReadState;
                __asm__ ("" : "=r"(failed) : "0"(failed));
                failed->remain = -1;
                return failed->remain;
            }
        }
    }
    position = CdPosToInt(CdLastPos());
    cb = cdReadReady;
    /* FAKE(asm): load the callback before the read state base. */
    __asm__ ("" : "=r"(cb) : "0"(cb));
    read = &cdReadState;
    pos = &read->pos;
    buffer = &read->buf;
    *pos = position;
    CdReadyCallback(cb);
    if (cdReadModeFlags & 1)
        CdDataCallback(cdReadDmaComplete);
    *buffer = cdReadState.addr;
    /* FAKE(asm): keep the state base across the read command. */
    __asm__ ("" : "=r"(read) : "0"(read));
    CdControlF(6, 0);
    read->remain = read->nsector;
    read->ltime = VSync(-1);
    return read->remain;
}

/* Finish DMA before cancelling the read and restoring the saved callbacks. */
void CdReadBreak(void)
{
    CdReadState *state;
    volatile int *remaining;

    if (cdReadModeFlags & 1)
        CdDataSync(0);
    state = &cdReadState;
    remaining = &state->remain;
    *remaining = 0;
    CdReadyCallback(cdReadState.oldready);
    if (cdReadModeFlags & 1)
        CdDataCallback(cdReadState.olddata);
    CdControlB(9, 0, 0);
    CdSyncCallback(cdReadState.oldsync);
}

int CdRead(int sectors, u_long *buf, int mode)
{
    CdReadState *state = &cdReadState;
    volatile int *readMode = &state->mode;
    volatile int *sectorSize = &state->sectsize;
    CdReadState *read;
    u_long *volatile *address;
    CdlCB volatile *sync, *ready;
    DmaHandler volatile *data;
    int m;

    *readMode = mode;
    m = cdReadState.mode & 0x30;
    switch (m) {
    case 0:
        *sectorSize = 0x200;
        break;
    case 0x20:
        /* FAKE(asm): keep the 585-word case out of the default branch delay slot. */
        __asm__ volatile("" : : : "memory");
        *sectorSize = 0x249;
        break;
    default: {
        /* FAKE(asm): hold the default word count in v0. */
        register int words __asm__("$2") = 0x246;
        CdReadState *dest = &cdReadState;
        /* FAKE(asm): reload the state address before storing the sector size. */
        __asm__ ("" : "=r"(dest) : "0"(dest));
        dest->sectsize = words;
        break;
    }
    }
    cdReadState.mode |= 0x20;
    read = &cdReadState;
    address = &read->addr;
    sync = &read->oldsync;
    ready = &read->oldready;
    data = &read->olddata;
    *address = buf;
    cdReadState.nsector = sectors;
    *sync = CdSyncCallback(0);
    *ready = CdReadyCallback(0);
    if (cdReadModeFlags & 1)
        *data = CdDataCallback(0);
    cdReadState.start = VSync(-1);
    /* FAKE(asm): keep the start store before the CdStatus call, outside its delay slot. */
    __asm__ volatile(".set push\n\t.set noreorder\n\t.set pop" : : : "memory");
    {
        /* FAKE(asm): use independent MIPS zero operands for both Pause pointers. */
        register int zero __asm__("$0");
        __asm__ ("" : "=r"(zero));
        if (CdStatus() & 0xE0)
            CdControlB(9, (u8 *)zero, (u8 *)zero);
    }
    return cdStartRead(0) > 0;
}

/* Polls until the CD state settles or times out (always once when a is nonzero); returns the result or -1. */
int CdReadSync(int a, u_char *b) {
    int r;
    do {
        r = -1;
        if (VSync(-1) <= cdReadState.start + 0x4B0) {
            if (cdReadState.remain < 0 || VSync(-1) > cdReadState.ltime + 0x3C) {
                cdStartRead(1);
                r = cdReadState.nsector;
            } else {
                r = cdReadState.remain;
            }
        }
    } while (a == 0 && r > 0);
    CdReady(1, (unsigned char *)b);
    return r;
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
