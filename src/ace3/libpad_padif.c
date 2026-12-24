#include "common.h"
#include "sdk_internal.h"

extern int D_800B4704;
extern int (*D_800B469C)(struct PadStateInternal *);
extern int D_800B46C4, D_800B46D4, D_800B46C0;
extern void (*D_800B46B4)(void);
extern void (*D_800B46B0)(void);
extern int D_800B46D0;
extern int D_800B46FC;
extern int D_800B4708;
extern int (*D_800B468C)(PadPort *, int);
extern int D_800B46DC[2];
extern PadPort *D_800B46B8;
extern void (*D_800B46A4)(PadPort *);
extern void (*D_800B46A8)(PadPort *);
extern void (*D_800B4690)(PadPort *);
extern void (*D_800B4684)(int);
extern volatile PadSerial *D_800B4700;

int beginPadTransfer(struct PadStateInternal *p)
{
    int result = D_800B469C(p);
    u8 *status = p->status;

    D_800B4704 = result;
    *status = 0;
    return _padSioRW(p, -2);
}

int sendPadSerialCommand(struct PadStateInternal *p)
{
    int result;

    if (D_800B46C4 == D_800B46D4 && D_800B46C0 != 0) {
        D_800B46B4();
        D_800B46B0();
    }
    if (D_800B4704 != 0) {
        D_800B469C(&p->slots[0]);
        D_800B469C(&p->slots[1]);
    }
    if (p->field34.game.command == 0)
        result = _padSioRW2(p, 0x42);
    else
        result = _padSioRW2(p, p->field34.game.command);
    return result;
}

int readPadReplyId(struct PadStateInternal *p)
{
    int r;
    int t;
    int request;

    if (D_800B4704 != 0) {
        D_800B469C(&p->slots[2]);
        D_800B469C(&p->slots[3]);
    }

    request = 0;
    if (p->field34.game.command == 0)
        request = D_800B46D0;

    r = _padSioRW2(p, request);
    if (r < 0)
        return r;

    t = (r & 0xF) << 1;
    D_800B46FC = t;
    if (t == 0)
        D_800B46FC = 0x20;

    return 0;
}

int checkPadReplyAck(PadPort *p)
{
    int multi = 0;
    int r;

    if (D_800B46D0 != 0) {
        if ((p->status[0] >> 4) == 8) {
            multi = p->field34.game.command == 0;
        }
    }
    D_800B4708 = multi;
    if (multi == 0) {
        D_800B4690(p);
    }
    r = D_800B468C(p, D_800B4708);
    r = _padSioRW2(p, r & 0xFF);
    if (r == 0x5A || r == 0 || r < 0)
        return r;
    return -4;
}

int finishPadTransfer(PadPort *arg)
{
    PadPort *p = arg;
    int i, other, r;
    int multi;
    PadPort *slot;

    if (D_800B4708)
        D_800B4690(p);
    multi = D_800B4708;
    if (multi) {
        for (i = -1; i < 4; i++) {
            if (--D_800B46FC <= 0)
                break;
            if (i >= 0)
                D_800B4690(&p->slots[i]);
            r = _padSioRW2(p, D_800B468C(p, 1) & 0xFF);
            if (r < 0)
                return r;
            setRC2wait(60);
            if (!_padClrIntSio0())
                return -3;
        }
    }
    slot = 0;
    other = !D_800B46C4;
    while (D_800B46FC > 1 && D_800B46DC[other] >= 0) {
        if (D_800B46DC[other] > 0) {
            slot = D_800B46B8[other].slots + D_800B46DC[other] - 1;
            D_800B46A4(slot);
        }
        switch (D_800B46DC[other]) {
        case 4:
            D_800B46DC[other] = 3;
            break;
        case 3:
            /* Process the adjacent slot in the same transfer interval. */
            D_800B46A4(slot - 1);
            D_800B46DC[other] = 1;
            break;
        case 1:
        case 0:
            slot = &D_800B46B8[other];
            D_800B46A4(slot);
            D_800B46A8(slot);
            D_800B46DC[other] = -1;
            break;
        }
        r = _padSioRW(p, D_800B468C(p, multi) & 0xFF);
        if (r < 0)
            return r;
        setRC2wait(60);
        if (!_padClrIntSio0())
            return -3;
        D_800B46FC--;
    }
    while (--D_800B46FC > 0) {
        r = _padSioRW(p, D_800B468C(p, multi) & 0xFF);
        if (r < 0)
            return r;
        if (D_800B4700->baud == 0x22)
            continue;
        setRC2wait(60);
        if (!_padClrIntSio0())
            return -3;
    }
    _padWaitRXready();
    p->status[p->rxIndex++] = D_800B4700->data;
    D_800B4684(0);
    return 0;
}
