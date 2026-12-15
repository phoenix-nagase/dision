/* claude-sonnet-5-5, round 3 of 6: 7 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

unsigned long *func_800F6CBC(unsigned char *src, unsigned long *p, unsigned long *ot)
{
    unsigned long *q;
    int a, b, c, d;
    int tp;
    unsigned int x;
    int flags;

    q = p;
    a = src[0];
    b = src[1];
    c = src[2];
    d = src[3];
    tp = *(unsigned short *)(src + 6);
    x = *(unsigned short *)(src + 4);
    p = p + 3;
    flags = ((c & 3) << 7) | ((d & 3) << 5);
    flags |= (short)(((tp & 0x100) << 16) >> 20);
    flags |= (x & 0x3FF) >> 6;
    flags |= (short)(tp & 0x200) << 2;
    func_800AC7F8(q, a, b, flags, 0);
    *q = (*q & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((unsigned long)q & 0xFFFFFF);
    return p;
}
