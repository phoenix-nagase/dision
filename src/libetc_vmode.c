#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

int currentVideoMode = 0;
int exchangeVideoMode(int value);   /* SetVideoMode (LIBETC VMODE.OBJ): sets the video mode, returns the previous one. */
int readVideoMode(void);

/* SetVideoMode (LIBETC VMODE.OBJ): sets the video mode, returns the previous one. */
int exchangeVideoMode(int value) {
    int previous = currentVideoMode;

    currentVideoMode = value;
    return previous;
}

/* GetVideoMode */
int readVideoMode(void) {
    return currentVideoMode;
}
