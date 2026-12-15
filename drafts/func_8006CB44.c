#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
extern u16 D_800B2CBC[][2];
extern u16 D_800B2CDC[][2];
extern u16 D_800B2CFC[][2];
/* needs f28C and f28E split out of pad26C in Unk800BCE54 (u16 each) */
void func_8006CB44(int arg0)
{
    int k = arg0;
    u16 *t;
    u16 (*tbl)[2];
    int i;
    if (D_800BCE54->f28->f50 & 3) {
        i = (s32)D_800BCE60->f28 & 7; /* FAKE(expr): f28 is a pointer in Unk800BCE60, a flag word here */
        if (k == 1) {
            t = D_800B2CBC[i];
            D_800BCE54->f28C += t[0];
            D_800BCE54->f28E += t[1];
            D_800BCE54->f290 += t[0];
            D_800BCE54->f292 += t[1];
        }
        if (k == 0)
            tbl = D_800B2CDC;
        else
            tbl = D_800B2CFC;
        t = tbl[i];
        D_800BCE54->f28C += t[0];
        D_800BCE54->f28E += t[1];
        D_800BCE54->f290 += t[0];
        D_800BCE54->f292 += t[1];
        if ((s16)D_800BCE54->f28C >= 7)
            D_800BCE54->f28C = 6;
        if ((s16)D_800BCE54->f28E >= 7)
            D_800BCE54->f28E = 6;
        if ((s16)D_800BCE54->f290 >= 7)
            D_800BCE54->f290 = 6;
        if ((s16)D_800BCE54->f292 >= 7)
            D_800BCE54->f292 = 6;
    }
}
