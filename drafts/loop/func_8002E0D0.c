/* claude-sonnet-5-5, round 2 of 5: 11 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern Unk800C5A10 D_800C5A10[];

void func_8002E0D0(int n)
{
    Unk8002DF98 s;
    char *e = (char *)&D_800C5830[n];
    char *g = (char *)D_800BCE60;
    char *t = (char *)&D_800C5A10[*(unsigned char *)e];
    int vol = *(unsigned char *)(g + 0x398);
    int a, b, x;

    s.voice = 1 << n;
    s.mask = 0x600E3;
    if (*(unsigned char *)(g + 0x39A) & 1) {
        a = *(short *)(e + 4);
        b = *(short *)(e + 6);
        if (a < 0) a = -a;
        if (b < 0) b = -b;
        x = (vol * (a + b)) >> 9;
        s.volL = x;
        s.volR = x;
    } else {
        int v2 = vol;
        s.volL = (*(short *)(e + 4) * v2) >> 8;
        s.volR = (*(short *)(e + 6) * v2) >> 8;
    }
    s.note = *(unsigned short *)(e + 0xC);
    *(unsigned short *)&s.pad18[0] = *(unsigned short *)(t + 0xA);
    *(int *)&s.pad18[0x4] = *(int *)(t + 0x10);
    *(unsigned short *)&s.pad18[0x22] = *(unsigned short *)(t + 0xC);
    *(unsigned short *)&s.pad18[0x24] = *(unsigned short *)(t + 0xE);
    SpuSetVoiceAttr(&s);
}
