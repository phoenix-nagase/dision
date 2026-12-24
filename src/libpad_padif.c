#include "common.h"
#include "sdk_internal.h"

extern int D_80194F28;
extern int (*D_80194EC0)(struct PadStateInternal *);
extern int D_80194EE8, D_80194EF8, D_80194EE4;
extern void (*D_80194ED8)(void);
extern void (*D_80194ED4)(void);
extern int (*D_80194EB0)(PadPort *, int);
extern int D_80194F00[2];
extern PadPort *D_80194EDC;
extern void (*D_80194EC8)(PadPort *);
extern void (*D_80194ECC)(PadPort *);
extern void (*D_80194EB4)(PadPort *);
extern void (*D_80194EA8)(int);
extern volatile PadSerial *D_80194F24;

int beginPadTransfer(struct PadStateInternal *p)
{
    int result = D_80194EC0(p);
    u8 *status = p->status;

    D_80194F28 = result;
    *status = 0;
    return _padSioRW(p, -2);
}

int sendPadSerialCommand(struct PadStateInternal *p)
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
extern int D_80194F20;

int readPadReplyId(struct PadStateInternal *p)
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

int checkPadReplyAck(PadPort *p)
{
    int multi;
    int r;

    multi = 0;
    if ((p->status[0] >> 4) == 8)
        multi = p->field34.boot.command == 0;

    r = D_80194EB0(p, multi);
    r = _padSioRW2(p, r & 0xFF);

    if (r == 0x5A || r == 0 || r < 0)
        return r;
    return -9;
}

int finishPadTransfer(PadPort *arg)
{
    PadPort *p = arg;
    int i, other, r;
    int multi;
    PadPort *slot;
    int first;

    D_80194EB4(p);
    multi = 0;
    if (D_80194EF4) {
        first = p->status[0];
        if ((first >> 4) == 8)
            multi = p->field34.boot.command == 0;
    }
    if (multi) {
        for (i = -1; i < 4; i++) {
            if (--D_80194F20 <= 0)
                break;
            if (i >= 0)
                D_80194EB4(&p->slots[i]);
            r = _padSioRW2(p, D_80194EB0(p, 1) & 0xFF);
            if (r < 0)
                return r;
            setRC2wait(60);
            if (!_padClrIntSio0())
                return -3;
        }
    }
    other = !D_80194EE8;
    while (D_80194F20 > 1 && D_80194F00[other] >= 0) {
        if (D_80194F00[other] > 0) {
            slot = D_80194EDC[other].slots + D_80194F00[other] - 1;
            D_80194EC8(slot);
        }
        switch (D_80194F00[other]) {
        case 4:
            D_80194F00[other] = 3;
            break;
        case 3:
            /* Process the adjacent slot in the same transfer interval. */
            D_80194EC8(slot - 1);
            D_80194F00[other] = 1;
            break;
        case 1:
        case 0:
            slot = &D_80194EDC[other];
            D_80194EC8(slot);
            D_80194ECC(slot);
            D_80194F00[other] = -1;
            break;
        }
        r = _padSioRW(p, D_80194EB0(p, multi) & 0xFF);
        if (r < 0)
            return r;
        setRC2wait(60);
        if (!_padClrIntSio0())
            return -3;
        D_80194F20--;
    }
    while (--D_80194F20 > 0) {
        r = _padSioRW(p, D_80194EB0(p, multi) & 0xFF);
        if (r < 0)
            return r;
        setRC2wait(60);
        if (!_padClrIntSio0())
            return -3;
    }
    _padWaitRXready();
    p->status[p->rxIndex++] = D_80194F24->data;
    D_80194EA8(0);
    return 0;
}
