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

extern int D_80194860;   /* _spu_EVdma */
extern int spuTransferComplete;
extern int D_80194868;   /* _spu_trans_mode */

/* Returns 1 if a transfer is already flagged done; otherwise polls, waiting
   when arg is 1, and returns no value. */
int SpuIsTransferCompleted(int arg)
{
    int result;

    if (D_80194868 == 1 || spuTransferComplete == 1)
        return 1;

    result = TestEvent(D_80194860);
    if (arg == 1) {
        while (result == 0)
            result = TestEvent(D_80194860);
        spuTransferComplete = 1;
    } else if (result == 1) {
        spuTransferComplete = result;
    }
}
