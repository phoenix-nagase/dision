#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_800B61B4;   /* CD_debug */
int func_800A2D28(int value);   /* CdSetDebug */
int func_800A2D3C(void);   /* ReadInitPadFlag */

/* CdSetDebug */
int func_800A2D28(int value) {
    int previous = D_800B61B4;

    D_800B61B4 = value;
    return previous;
}

/* ReadInitPadFlag */
int func_800A2D3C(void) {
    return D_800B61B4;
}
