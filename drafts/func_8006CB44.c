#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern u16 cameraBonusOffsets[][2];
extern u16 cameraZeroOffsets[][2];
extern u16 cameraNonzeroOffsets[][2];

void func_8006CB44(int arg0)
{
    int k = arg0;
    u16 *t;
    u16 (*tbl)[2];
    int i;
    if (D_800BCE54->f28->f50 & 3) {
        i = D_800BCE60->frameCounter & 7;
        if (k == 1) {
            t = cameraBonusOffsets[i];
            D_800BCE54->f28C += t[0];
            D_800BCE54->f28E += t[1];
            D_800BCE54->f290 += t[0];
            D_800BCE54->f292 += t[1];
        }
        if (k == 0)
            tbl = cameraZeroOffsets;
        else
            tbl = cameraNonzeroOffsets;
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
