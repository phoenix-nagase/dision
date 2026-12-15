/* claude-sonnet-5-5, round 1 of 4: size differs: retail 424, built 428 (35 word(s) differ word by word) */
#include "common.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

typedef struct { char pad[2]; unsigned char f; } D12E18T;
extern D12E18T *D_80112E18;

unsigned char *func_800FD48C(unsigned char *p, unsigned *ot, unsigned short *r, unsigned char *c)
{
    p[3] = 9;
    p[7] = 0x2C;
    p[4] = 0x80;
    p[5] = 0x80;
    p[6] = 0x80;
    *(unsigned short *)(p + 8) = r[0];
    *(unsigned short *)(p + 0xA) = r[1];
    *(unsigned short *)(p + 0x10) = r[0] + r[2];
    *(unsigned short *)(p + 0x12) = r[1];
    *(unsigned short *)(p + 0x18) = r[0];
    *(unsigned short *)(p + 0x1A) = r[1] + r[3];
    *(unsigned short *)(p + 0x20) = r[0] + r[2];
    *(unsigned short *)(p + 0x22) = r[1] + r[3];
    p[0xC] = c[0];
    p[0xD] = c[2] + ((1 - D_80112E18->f) << 7);
    p[0x14] = c[0] + c[4];
    p[0x15] = c[2] + ((1 - D_80112E18->f) << 7);
    p[0x1C] = c[0];
    p[0x1D] = c[6] + (c[2] + ((1 - D_80112E18->f) << 7));
    p[0x24] = c[0] + c[4];
    *(unsigned short *)(p + 0x16) = 0x11D;
    p[0x25] = c[6] + (c[2] + ((1 - D_80112E18->f) << 7));
    *(unsigned *)p = (*(unsigned *)p & 0xFF000000) | (*ot & 0xFFFFFF);
    *ot = (*ot & 0xFF000000) | ((unsigned)p & 0xFFFFFF);
    return p + 0x28;
}
