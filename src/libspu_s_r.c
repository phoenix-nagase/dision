#include "common.h"
#include "psyq/libspu.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

unsigned int SpuWrite(unsigned char *a, unsigned int size);
extern int spuTransferComplete;
extern SpuTransferCallbackProc volatile spuTransferCallback;
int _spu_Fw(int a, int b);

/* Clamps size to 0x7EFF0 and passes it on; spuTransferComplete is cleared when spuTransferCallback is 0. */
unsigned int SpuWrite(unsigned char *a, unsigned int size) {
    if (size > 0x7EFF0) {
        size = 0x7EFF0;
    }
    _spu_Fw((int)a, size);
    if (spuTransferCallback == 0) {
        spuTransferComplete = 0;
    }
    return size;
}
