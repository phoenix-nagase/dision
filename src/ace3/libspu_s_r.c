#include "common.h"
#include "psyq/libspu.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

unsigned int SpuRead(unsigned char *a, unsigned int size);   /* SpuWrite */
extern int D_800B47F8;   /* _spu_inTransfer */
extern SpuTransferCallbackProc volatile D_800B47FC;   /* _spu_transferCallback */
int _spu_Fw(int a, int b);

/* Clamps size to 0x7EFF0 and passes it on; D_800B47F8 is cleared when D_800B47FC is 0. */
unsigned int SpuRead(unsigned char *a, unsigned int size) {
    if (size > 0x7EFF0) {
        size = 0x7EFF0;
    }
    _spu_Fw((int)a, size);
    if (D_800B47FC == 0) {
        D_800B47F8 = 0;
    }
    return size;
}
