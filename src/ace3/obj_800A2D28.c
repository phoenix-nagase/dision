#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_800B61B4;   /* the video mode */
int func_800A2D28(int value);   /* SetVideoMode (LIBETC VMODE.OBJ): sets the video mode, returns the previous one. */
int func_800A2D3C(void);

/* SetVideoMode (LIBETC VMODE.OBJ): sets the video mode, returns the previous one. */
int func_800A2D28(int value) {
    int previous = D_800B61B4;

    D_800B61B4 = value;
    return previous;
}

/* GetVideoMode */
int func_800A2D3C(void) {
    return D_800B61B4;
}
