/* claude-sonnet-5-5, round 1 of 4: 85 word(s) differ (2 of them relocations to the wrong address) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

extern volatile unsigned short *D_800B47C4;
extern volatile unsigned int *D_800B47D4;
extern int D_800B47E0;
extern int D_800B47E4;
extern int D_800B47E8;
extern int D_800B47EC;
extern int D_800B47F0;
extern int D_800B47F4;
extern int D_800B47F8;
extern int D_800B47FC;
extern int D_800B4800;
extern int D_800B4804[];
extern unsigned short D_800B47DC;
extern short D_800C7EA0[];
extern char D_80024A14[];
extern char D_80024A24[];
extern void _spu_Fw1ts();
extern void func_8009F458();

int _spu_init(int flag)
{
    int i;
    unsigned int t;
    short *p;
    volatile unsigned char *r;

    *D_800B47D4 |= 0xB0000;
    D_800B47E0 = 0;
    D_800B47E4 = 0;
    D_800B47DC = 0;
    D_800B47C4[0xC0] = 0;
    D_800B47C4[0xC1] = 0;
    D_800B47C4[0xD5] = 0;
    _spu_Fw1ts();
    D_800B47C4[0xC0] = 0;
    D_800B47C4[0xC1] = 0;
    t = 0;
    if ((D_800B47C4[0xD7] & 0x7FF) != 0) {
        for (;;) {
            t++;
            if (t >= 0xF01) {
                printf(D_80024A14, D_80024A24);
                break;
            }
            if ((D_800B47C4[0xD7] & 0x7FF) == 0)
                break;
        }
    }
    i = 0;
    D_800B47E8 = 2;
    D_800B47EC = 3;
    D_800B47F0 = 8;
    D_800B47F4 = 7;
    {
        volatile unsigned short *q = D_800B47C4;
        q[0xD6] = 4;
        q[0xC2] = 0;
        q[0xC3] = 0;
        q[0xC6] = 0xFFFF;
        q[0xC7] = 0xFFFF;
        q[0xCC] = 0;
        q[0xCD] = 0;
    }
    for (p = D_800C7EA0; i < 10; i++, p++)
        *p = 0;
    if (flag == 0) {
        volatile unsigned short *q;
        D_800B47DC = 0x200;
        q = D_800B47C4;
        q[0xC8] = 0;
        q[0xC9] = 0;
        q[0xCA] = 0;
        q[0xCB] = 0;
        q[0xD8] = 0;
        q[0xD9] = 0;
        q[0xDA] = 0;
        q[0xDB] = 0;
        func_8009F458(D_800B4804, 0x10);
        q = D_800B47C4;
        for (i = 0; i < 0x18; i++) {
            q[0] = 0;
            q[1] = 0;
            q[2] = 0x3FFF;
            q[3] = 0x200;
            q[4] = 0;
            q[5] = 0;
            q += 8;
        }
        D_800B47C4[0xC4] = 0xFFFF;
        D_800B47C4[0xC5] = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        D_800B47C4[0xC6] = 0xFFFF;
        D_800B47C4[0xC7] = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
    }
    D_800B47F8 = 1;
    D_800B47C4[0xD5] = 0xC000;
    D_800B47FC = 0;
    D_800B4800 = 0;
    return 0;
}
