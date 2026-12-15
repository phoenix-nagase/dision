/* claude-sonnet-5-5, round 1 of 4: size differs: retail 548, built 556 (138 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern Unk800B03AC D_800B03AC[];
extern Unk800BCBAC *D_800BCE88;

u_long *func_8002D10C(u_long *ot, u_long *prim)
{
    int i;
    u_long *a0;
    u_long *a3 = prim;
    u8 *e;
    u16 *hp;
    int n, q, r, a1, t2, t4;
    unsigned char *b;

    hp = (u16 *)&D_800B03AC[*(int *)D_800BCE88];
    e = (u8 *)hp;
    for (i = 0; i < 3; i++, hp++) {
        n = ((u8 *)D_800BCE88)[4 + i];
        if (n != 0) {
            n = n - 1;
            q = n / e[2];
            r = n % e[2];
            a1 = r * e[1];
            a0 = a3;
            ((u8 *)a3)[3] = 9;
            ((u8 *)a3)[7] = 0x2C;
            t2 = (q & 7) << 6;
            t4 = q >> 1;
            if (e[6])
                ((u8 *)a3)[7] = 0x2E;
            else
                ((u8 *)a3)[7] = 0x2C;
            ((u8 *)a0)[4] = e[3];
            ((u8 *)a0)[5] = e[4];
            ((u8 *)a0)[6] = e[5];
            ((u16 *)a0)[4] = e[7];
            ((u16 *)a0)[5] = hp[4];
            ((u16 *)a0)[8] = e[7] + e[0];
            ((u16 *)a0)[9] = hp[4];
            ((u16 *)a0)[12] = e[7];
            ((u16 *)a0)[13] = hp[4] - 1 + e[1] * 2;
            ((u16 *)a0)[16] = e[7] + e[0];
            ((u8 *)a0)[0xC] = 0;
            ((u8 *)a0)[0xD] = a1;
            ((u16 *)a0)[17] = hp[4] - 1 + e[1] * 2;
            ((u8 *)a0)[0x14] = e[0];
            ((u8 *)a0)[0x15] = a1;
            ((u8 *)a0)[0x1C] = 0;
            ((u8 *)a0)[0x1D] = e[1] + a1;
            ((u8 *)a0)[0x24] = e[0];
            ((u8 *)a0)[0x25] = e[1] + a1;
            a3 = a0 + 10;
            ((u16 *)a0)[7] = t2 + 0x4A16;
            ((u16 *)a0)[11] = *(u16 *)((u8 *)D_800BCE88 + 0x1C) + t4;
            *a0 = (*a0 & 0xFF000000) | (*ot & 0xFFFFFF);
            *ot = (*ot & 0xFF000000) | ((u32)a0 & 0xFFFFFF);
        }
    }
    return a3;
}
