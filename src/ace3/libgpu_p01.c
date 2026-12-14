#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

/* Packs a colour-lookup-table id from a frame buffer position: the y
   coordinate in the upper bits, x in units of 16 in the lower six. */
u_short GetClut(int x, int y) {
    return ((y << 6) | ((x >> 4) & 0x3F)) & 0xFFFF;
}
