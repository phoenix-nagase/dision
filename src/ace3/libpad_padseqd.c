#include "common.h"
#include "sdk_internal.h"

extern int (*padPrepareCommandHook)(PadPort *);
extern int (*padBusyHook)(PadPort *);
extern void (*padProcessReplyHook)(PadPort *);
int prepareDirectPadCommand(PadPort *);
int directPadBusy(PadPort *);
void processDirectPadReply(PadPort *);

void _padInitDirSeq(void)
{
    padPrepareCommandHook = prepareDirectPadCommand;
    padBusyHook = directPadBusy;
    padProcessReplyHook = processDirectPadReply;
}

extern void (*padPortResetHook)(void *);
void _padCmdParaMode(PadPort *, u8);
void _padSendAtLoadInfo(PadPort *);
int _padRecvAtLoadInfo(PadPort *);

int prepareDirectPadCommand(PadPort *p)
{
    if (*p->status == 0xF3) {
        if (!p->id) {
            _padCmdParaMode(p, 0);
            return 0;
        }
        if (p->phase == 0xFF) {
            _padCmdParaMode(p, 0);
            return 0;
        }
        if (p->field49 == 2)
            padPortResetHook(p);
    }
    switch (p->phase) {
    case 0:
        break;
    case 1:
        _padCmdParaMode(p, 1);
        break;
    case 0xFE:
        _padCmdParaMode(p, 0);
        break;
    case 0xFF:
        break;
    default:
        if (p->send)
            p->send(p);
        else
            _padSendAtLoadInfo(p);
    }
    return 0;
}

void processDirectPadReply(PadPort *p)
{
    unsigned char c;
    unsigned char prev;
    int i;

    c = *p->status;
    if ((c & 0xF0) == 0) {
        p->field30[0] = 0xFF;
        p->field30[1] = 0;
        p->id = 0;
        p->field34.game.field35 = 0;
        padPortResetHook(p);
        return;
    }
    c >>= 4;
    prev = p->id;
    p->id = c;
    if (c == 0xF) {
        p->id = prev;
    } else {
        p->field30[0] = 0;
        p->field30[1] = *p->status;
        p->field34.game.field35 = p->rxIndex;
        for (i = 2; i < p->rxIndex; i++)
            p->field30[i] = p->status[i];
    }
    if ((!p->status[1] && (p->phase != 1 || p->send) && !p->field50) || p->id != prev)
        padPortResetHook(p);
    p->field4A = 0;
    if (p->phase == 0xFF)
        return;
    if (p->phase != 0 && p->field34.game.command == 0)
        return;
    if ((unsigned char)(p->phase - 2) < 0xFC && *p->status != 0xF3) {
        padPortResetHook(p);
        return;
    }
    switch (p->phase) {
    case 0:
        p->field49 = 1;
        p->phase++;
        break;
    case 1:
        p->index = 0;
        p->phase++;
        break;
    case 0xFE:
        p->phase = 0xFF;
        break;
    default:
        if (p->receive)
            p->phase += p->receive(p);
        else
            p->phase += _padRecvAtLoadInfo(p);
    }
}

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
        padPortResetHook(p);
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
