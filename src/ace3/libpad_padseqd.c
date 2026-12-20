#include "common.h"

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padseqd", _padInitDirSeq);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padseqd", func_8009E464);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padseqd", func_8009E574);

typedef struct {
    u8 pad00[0x30];
    u8 *field30;
    u8 pad34[1];
    u8 field35;
    u8 pad36[6];
    u8 *field3C;
    u8 pad40[6];
    u8 field46;
    u8 pad47[2];
    u8 field49;
    u8 field4A;
    u8 pad4B[1];
    int field4C;
    u8 pad50[0x98];
    u8 fieldE8;
} PadSeqData;

extern void (*D_800B4688)(void *);

void _dirFailAuto(PadSeqData *p)
{
    p->field4C++;
    if (p->field46 == 0) goto L870; /* FAKE(goto): share the response check. */
    if (p->field46 == 1) {
        if (p->field4A < 0xB) {
            p->field4A++;
            return;
        }
        p->field49 = 2;
        p->field46 = 0xFF;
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
    if (*p->field3C != 0xF3) {
        p->field30[0] = 0xFF;
        p->field30[1] = 0;
        p->fieldE8 = 0;
        p->field35 = 0;
    }
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padseqd", func_8009E8B8);
