#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

int func_8012C2B4(int);

extern CdlCB cdReadCompletion;
extern int cdReadModeFlags;
extern CdReadState cdReadState;

const char cdReadSectorError[] = "CdRead: sector error\n";
const char cdReadShellOpen[] = "CdRead: Shell open...\n";
const char cdReadRetry[] = "CdRead: retry...\n";

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_cdread", func_8012BF68);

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

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_cdread", func_8012C2B4);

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

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_cdread", CdRead);

/* Polls until the CD state settles or times out (always once when a is nonzero); returns the result or -1. */
int CdReadSync(int a, u_char *b) {
    int r;
    do {
        r = -1;
        if (VSync(-1) <= cdReadState.start + 0x4B0) {
            if (cdReadState.remain < 0 || VSync(-1) > cdReadState.ltime + 0x3C) {
                func_8012C2B4(1);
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
