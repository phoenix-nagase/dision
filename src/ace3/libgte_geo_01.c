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

extern s16 sdkQuarterSine[1026];

int rcos(int a0)
{
    if (a0 < 0) {
        a0 = -a0;
    }
    a0 &= 0xFFF;
    if (a0 < 0x801) {
        if (a0 < 0x401) {
            return sdkQuarterSine[0x400 - a0];
        }
        return -sdkQuarterSine[a0 - 0x400];
    }
    if (a0 < 0xC01) {
        return -sdkQuarterSine[0xC00 - a0];
    }
    return sdkQuarterSine[a0 - 0xC00];
}
