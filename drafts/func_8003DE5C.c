#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern Unk80024718 D_80023DEC;
s32 emitRadarBlip(RadarBlip *blip);
void func_8003E274(Unk80024718 *arg0);

void func_8003DE5C(void)
{
    s32 i;
    Unk80024718 tbl;

    for (i = 2; i < 0x40; i++) {
        if (!(~D_800C6FD0[i] & 0x2000) && D_800C6A60[i].color == 0)
            emitRadarBlip(&D_800C6A60[i]);
    }
    for (i = 2; i < 0x40; i++) {
        if (!(~D_800C6FD0[i] & 0x2000) && D_800C6A60[i].color != 0)
            emitRadarBlip(&D_800C6A60[i]);
    }
    if (D_800C6D60.f1C <= 0x8000) {
        for (i = 0; i < 0x20; i++)
            emitRadarBlip(&D_800C68E0[i]);
    }
    if ((D_800BCE60->f38C == 0x12 || D_800BCE60->f38C == 0x25) && D_800BCE54->f8 == 1) {
        tbl = D_80023DEC;
        func_8003E274(&tbl);
    }
}
