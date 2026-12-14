#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_801946A8;   /* CD_debug */
int func_8012D4A8(int value);   /* CdSetDebug */
int func_8012D4BC(void);   /* ReadInitPadFlag */

/* CdSetDebug */
int func_8012D4A8(int value) {
    int previous = D_801946A8;

    D_801946A8 = value;
    return previous;
}

/* ReadInitPadFlag */
int func_8012D4BC(void) {
    return D_801946A8;
}
