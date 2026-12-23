#include "common.h"
#include "psyq/stdio.h"

static const char D_80123228[] = "VSync: timeout\n";
const char intrRevision[] =
    "$Id: intr.c,v 1.75 1997/02/07 09:00:36 makoto Exp $";

void ChangeClearPAD(int a);
void ChangeClearRCnt(int a, int b);
volatile unsigned int *vsyncGpuStatus = (volatile unsigned int *)0x1F801814;
volatile unsigned int *vsyncHBlankCounter = (volatile unsigned int *)0x1F801110;
volatile int vsyncLastHCount = 0;
volatile int vsyncLastVCount = 0;
extern volatile int D_80194668;   /* Vcount */
static void func_8012C890(int count, int timeout);

/* VSync: mode < 0 returns the vblank count; 1 returns the hblanks since the
   last VSync; 0 waits for the next vblank and n > 1 for the nth since the
   last one, then waits out the interlaced field. Returns the hblanks. */
int VSync(int mode) {
    unsigned int status;
    int count;
    volatile int t;

    status = *vsyncGpuStatus;
    do {
        t = *vsyncHBlankCounter;
    } while (t != *vsyncHBlankCounter);
    count = (t - vsyncLastHCount) & 0xFFFF;
    if (mode < 0)
        return D_80194668;
    if (mode == 1)
        return count;
    func_8012C890(mode > 0 ? vsyncLastVCount + (mode - 1) : vsyncLastVCount, mode > 0 ? mode - 1 : 0);
    status = *vsyncGpuStatus;
    func_8012C890(D_80194668 + 1, 1);
    if ((status & 0x400000) && (int)(status ^ *vsyncGpuStatus) >= 0) {
        do ; while (!((status ^ *vsyncGpuStatus) & 0x80000000));
    }
    vsyncLastVCount = D_80194668;
    do {
        vsyncLastHCount = *vsyncHBlankCounter;
    } while (vsyncLastHCount != *vsyncHBlankCounter);
    return count;
}

/* v_wait: waits until the vblank count reaches count, giving up (and
   reporting it) after about timeout << 15 polls. */
static void func_8012C890(int count, int timeout) {
    volatile int t;

    t = timeout << 15;
    while (D_80194668 < count) {
        if (--t == -1) {
            puts(D_80123228);
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            return;
        }
    }
}

