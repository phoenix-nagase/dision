#include "common.h"
#include "sdk_internal.h"

extern int D_800B4704;
extern int (*D_800B469C)(struct PadStateInternal *);
extern int D_800B46C4, D_800B46D4, D_800B46C0;
extern void (*D_800B46B4)(void);
extern void (*D_800B46B0)(void);
extern int _padSioRW(struct PadStateInternal *, int);
extern int _padSioRW2(struct PadStateInternal *, int);

void func_8009C6E0(struct PadStateInternal *p)
{
    int result = D_800B469C(p);
    u8 *status = p->status;

    D_800B4704 = result;
    *status = 0;
    _padSioRW(p, -2);
}

void func_8009C728(struct PadStateInternal *p)
{
    if (D_800B46C4 == D_800B46D4 && D_800B46C0 != 0) {
        D_800B46B4();
        D_800B46B0();
    }
    if (D_800B4704 != 0) {
        D_800B469C(&p->slots[0]);
        D_800B469C(&p->slots[1]);
    }
    if (p->field34.game.command == 0)
        _padSioRW2(p, 0x42);
    else
        _padSioRW2(p, p->field34.game.command);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padif", func_8009C800);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padif", func_8009C8AC);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padif", func_8009C970);
