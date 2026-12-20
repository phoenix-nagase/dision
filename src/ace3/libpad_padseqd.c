#include "common.h"
#include "sdk_internal.h"

extern int (*D_800B469C)(PadPort *);
extern int (*D_800B46A0)(PadPort *);
extern void (*D_800B46A4)(PadPort *);
int func_8009E464(PadPort *);
int directPadBusy(PadPort *);
void func_8009E574(PadPort *);

void _padInitDirSeq(void)
{
    D_800B469C = func_8009E464;
    D_800B46A0 = directPadBusy;
    D_800B46A4 = func_8009E574;
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padseqd", func_8009E464);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padseqd", func_8009E574);

extern void (*D_800B4688)(void *);

void _dirFailAuto(PadPort *p)
{
    p->field4C++;
    if (p->phase == 0) goto L870; /* FAKE(goto): share the response check. */
    if (p->phase == 1) {
        if (p->field4A < 0xB) {
            p->field4A++;
            return;
        }
        p->field49 = 2;
        p->phase = 0xFF;
        return;
    }
    if (p->field4A < 0xB) {
        p->field4A++;
        return;
    }
    if (p->field49 != 0) {
        D_800B4688(p);
    }
L870:
    if (*p->status != 0xF3) {
        p->field30[0] = 0xFF;
        p->field30[1] = 0;
        p->id = 0;
        p->field34.game.field35 = 0;
    }
}

int directPadBusy(PadPort *p)
{
    if (p->modeId == 0 || p->phase != 0xFF)
        return 1;
    return 0;
}
