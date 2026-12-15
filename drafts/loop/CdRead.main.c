/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 256, built 240 (62 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern char D_801934E8[];
extern int D_8019311C;
extern int func_8012C2B4(int);

int CdRead(int sectors, u_long *buf, int mode)
{
    struct CdReadStateLocal {
        int sectors;
        u_long *buf;
        int field8;
        volatile int mode;
        int cmd;
        int field14;
        int field18;
        int vsync;
        int field20;
        CdlCB sync_cb;
        CdlCB ready_cb;
        void (*data_cb)();
    };
    struct CdReadStateLocal *state;
    struct CdReadStateLocal *state2;

    state = (struct CdReadStateLocal *)D_801934E8;
    state->mode = mode;
    switch (state->mode & 0x30) {
    case 0:
        state->cmd = 0x200;
        break;
    case 0x20:
        state->cmd = 0x249;
        break;
    default:
        ((struct CdReadStateLocal *)D_801934E8)->cmd = 0x246;
        break;
    }

    state2 = (struct CdReadStateLocal *)D_801934E8;
    state2->mode |= 0x20;
    state2->buf = buf;
    state2->sectors = sectors;
    state2->sync_cb = CdSyncCallback(0);
    state2->ready_cb = CdReadyCallback(0);
    if (D_8019311C & 1) {
        state2->data_cb = CdDataCallback(0);
    }
    state2->vsync = VSync(-1);
    if (CdStatus() & 0xE0) {
        CdControlB(9, 0, 0);
    }
    return func_8012C2B4(0) > 0;
}
