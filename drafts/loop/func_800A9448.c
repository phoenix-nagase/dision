/* claude-opus-5-5, round 1 of 2: 5 word(s) differ */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

u_long func_800A9448(int dfe, int dtd, int tpage)
{
    u_long a;
    u_long b;

    a = 0xE1000000;
    if (dtd) {
        a = 0xE1000200;
    }
    b = tpage & 0x9FF;
    if (dfe) {
        b |= 0x400;
    }
    return a | b;
}
