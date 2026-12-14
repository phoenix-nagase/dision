#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

unsigned int SpuRead(unsigned char *a, unsigned int size);   /* SpuWrite */
extern int D_8019490C;   /* _spu_inTransfer */
extern volatile int D_80194910;   /* _spu_transferCallback */
int _spu_Fw(int a, int b);   /* _spu_write */

/* SpuWrite */
/* Clamps size to 0x7EFF0 and passes it on; D_8019490C is cleared when D_80194910 is 0. */
unsigned int SpuRead(unsigned char *a, unsigned int size) {
    if (size > 0x7EFF0) {
        size = 0x7EFF0;
    }
    _spu_Fw((int)a, size);
    if (D_80194910 == 0) {
        D_8019490C = 0;
    }
    return size;
}
