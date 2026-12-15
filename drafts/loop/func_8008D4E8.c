/* claude-sonnet-5-5, round 1 of 4: size differs: retail 400, built 384 (91 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int D_gte_sz;
extern int D_gte_flag;

void func_8008D4E8(int *p)
{
    int *prim = (int *)p[1];
    short *pos = (short *)&p[4];
    int z = D_gte_sz >> p[3];
    int flag = D_gte_flag;
    int s;
    int off;

    prim[1] = 0x2E838383;
    prim[3] = 0x46562020;
    prim[5] = 0x37203F;
    *(short *)((char *)prim + 0x1C) = 0x3F20;
    *(short *)((char *)prim + 0x24) = 0x3F3F;
    *(int *)&pos[0] = 0;

    if ((unsigned)(z - 0x1F) < 0x77D9) {
        s = (flag << 3) / z;
        if (s < 3)
            s = 3;
        off = (z >> 3) << 2;
        prim[0] = *(int *)(p[0] + off) | 0x9000000;
        *(int *)(p[0] + off) = (unsigned)prim & 0xFFFFFF;
        p[1] = (int)(prim + 10);
        pos[0] -= s >> 1;
        pos[1] -= s >> 1;
        *(short *)((char *)prim + 8) = pos[0];
        *(short *)((char *)prim + 0xA) = pos[1];
        *(short *)((char *)prim + 0x10) = pos[0] + s;
        *(short *)((char *)prim + 0x12) = pos[1];
        *(short *)((char *)prim + 0x18) = pos[0];
        *(short *)((char *)prim + 0x1A) = pos[1] + s;
        *(short *)((char *)prim + 0x20) = pos[0] + s;
        *(short *)((char *)prim + 0x22) = pos[1] + s;
    }
}
