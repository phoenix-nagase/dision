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

extern struct PadStateInternal *(*padPortLookupHook)(int);

/* LIBPAD PADENTRY.OBJ: the public entries, each a call of PADMAIN.OBJ's. */
int _padChkVsync(void);
void _padStartCom(void);
void _padStopCom(void);

int PadChkVsync(void) {
    return _padChkVsync();
}

void PadStartCom(void) {
    _padStartCom();
}

void PadStopCom(void) {
    _padStopCom();
}

extern int padMultitapEnabled;
extern PadPort *padPorts;

int PadChkMtap(int port)
{
    if (padMultitapEnabled)
        return padPorts[port >> 4].id == 8;
    return 0;
}

int PadGetState(int port)
{
    struct PadStateInternal *p;

    p = padPortLookupHook(port);
    if (p->commandState.bytes[3] == 0 && p->latchedCommand == 0) {
        if (p == p->field10 || p->field39 == 0) {
            if (*(p->directBuffer) == 0) {
                return p->state;
            }
        }
    }
    switch (p->state) {
    case 2:
        return 1;
    case 3:
        return 1;
    case 6:
        return 4;
    }
    return p->state;
}

int PadInfoMode(int port, int mode, int param)
{
    struct PadStateInternal *p = padPortLookupHook(port);

    switch (mode) {
    case 1:
        return p->id;
    case 2:
        return p->modeId;
    case 3:
        return p->modeOffset;
    case 4:
        if (param < 0)
            return p->modeCount;
        if (param < p->modeCount)
            return p->modes[param];
        return 0;
    case 100:
        return p->field4C;
    }
    return 0;
}

int PadInfoAct(int port, int act, int id)
{
    struct PadStateInternal *p = padPortLookupHook(port);
    u8 *entry;

    if (act < 0)
        return p->actuatorCount;
    if (act >= p->actuatorCount)
        return 0;
    entry = p->actuators + act * 5;
    switch (id) {
    case 1:
        return entry[0];
    case 2:
        return entry[1];
    case 3:
        return entry[2];
    case 4:
        return entry[3];
    case 5:
        return entry[4];
    }
    return 0;
}

int PadInfoComb(int port, int combo, int index)
{
    struct PadStateInternal *p = padPortLookupHook(port);
    PadCombination *entry;

    if (combo < 0)
        return p->combinationCount;
    if (combo >= p->combinationCount)
        return 0;
    entry = &p->combinations[combo];
    if (index < 0)
        return entry->count;
    if (index >= entry->count)
        return 0;
    return entry->indices[index];
}

int PadSetActAlign(int port, u8 *align)
{
    struct PadStateInternal *p = padPortLookupHook(port);
    return _padSetActAlign(p, align);
}

int PadSetMainMode(int port, int mode, int lock)
{
    struct PadStateInternal *p = padPortLookupHook(port);
    return _padSetMainMode(p, mode & 0xFF, lock & 0xFF);
}

void PadSetAct(int port, u8 *data, int length)
{
    struct PadStateInternal *p = padPortLookupHook(port);
    _padSetAct(p, data, length);
}
