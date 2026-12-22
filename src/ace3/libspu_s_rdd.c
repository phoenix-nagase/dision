#include "common.h"
#include "psyq/libspu.h"

extern void _spu_Fr_(void *, int, int);
extern volatile unsigned short *D_800B47C4;

int SpuReadDecodedData(SpuDecodedData *data, int mode)
{
    u16 status;
    int start;
    int blocks;
    void *dest = data;

    switch (mode) {
    case 5:
        start = 0;
        blocks = 0x20;
        break;
    case 6:
        dest = data->voice1;
        start = 0x100;
        blocks = 0x20;
        break;
    default:
        start = 0;
        blocks = 0x40;
        break;
    }
    _spu_Fr_(dest, start, blocks);
    status = D_800B47C4[0xD7] & 0x800;
    return status != 0;
}
