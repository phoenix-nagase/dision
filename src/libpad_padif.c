#include "common.h"
#include "sdk_internal.h"

extern int D_80194F28;
extern int (*D_80194EC0)(struct PadStateInternal *);
extern int D_80194EE8, D_80194EF8, D_80194EE4;
extern void (*D_80194ED8)(void);
extern void (*D_80194ED4)(void);
extern int _padSioRW(struct PadStateInternal *, int);
extern int _padSioRW2(struct PadStateInternal *, int);

int func_80135F68(struct PadStateInternal *p)
{
    int result = D_80194EC0(p);
    u8 *status = p->status;

    D_80194F28 = result;
    *status = 0;
    return _padSioRW(p, -2);
}

int func_80135FB0(struct PadStateInternal *p)
{
    int result;

    if (D_80194EE8 == D_80194EF8 && D_80194EE4 != 0) {
        D_80194ED8();
        D_80194ED4();
    }
    if (D_80194F28 != 0) {
        D_80194EC0(&p->slots[0]);
        D_80194EC0(&p->slots[1]);
    }
    if (p->field34.boot.command == 0)
        result = _padSioRW2(p, 0x42);
    else
        result = _padSioRW2(p, p->field34.boot.command);
    return result;
}

extern int D_80194EF4;
extern volatile int D_80194F20;

int func_80136088(struct PadStateInternal *p)
{
    int r;
    int t;
    int a1;

    if (D_80194F28 != 0) {
        D_80194EC0(&p->slots[2]);
        D_80194EC0(&p->slots[3]);
    }

    a1 = 0;
    if (p->field34.boot.command == 0)
        a1 = D_80194EF4;

    r = _padSioRW2(p, a1);
    if (r < 0)
        return r;

    if ((r & 0xF0) == 0)
        return -9;

    t = (r & 0xF) << 1;
    D_80194F20 = t;
    if (t == 0)
        D_80194F20 = 0x20;

    return 0;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padif", func_80136148);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padif", func_801361D4);
