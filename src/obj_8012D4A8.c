#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_801946A8;   /* the video mode */
int exchangeVideoMode(int value);   /* SetVideoMode (LIBETC VMODE.OBJ): sets the video mode, returns the previous one. */
int readVideoMode(void);

/* SetVideoMode (LIBETC VMODE.OBJ): sets the video mode, returns the previous one. */
int exchangeVideoMode(int value) {
    int previous = D_801946A8;

    D_801946A8 = value;
    return previous;
}

/* GetVideoMode */
int readVideoMode(void) {
    return D_801946A8;
}
