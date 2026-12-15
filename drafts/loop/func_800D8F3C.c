/* claude-opus-5-5, round 2 of 2: 35 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

DR_MODE *func_800D8F3C(unsigned char *src, DR_MODE *buf, u32 *ot)
{
    DR_MODE *p;
    unsigned short h4, h6;

    p = buf;
    h6 = *(unsigned short *)(src + 6);
    h4 = *(unsigned short *)(src + 4);
    buf++;
    func_800AC7F8(p, src[0], src[1],
                  ((src[2] & 3) << 7) | ((src[3] & 3) << 5)
                  | (short)((short)(h6 & 0x100) >> 4)
                  | ((h4 & 0x3FF) >> 6)
                  | ((short)(h6 & 0x200) << 2), 0);
    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
    return buf;
}
