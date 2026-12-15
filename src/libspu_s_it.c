#include "common.h"

extern int D_8019490C;

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libspu_s_it", _spu_setInTransfer);

int _spu_getInTransfer(void)
{
    return (D_8019490C ^ 1) != 0;
}
