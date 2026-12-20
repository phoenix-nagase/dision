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

extern struct PadStateInternal *(*D_800B4698)(int);
extern int _padSetActAlign(struct PadStateInternal *, u8 *);
extern int _padSetMainMode(struct PadStateInternal *, int, int);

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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padentry", PadChkMtap);

int PadGetState(int port)
{
    struct PadStateInternal *p;

    p = D_800B4698(port);
    if (p->field34.bytes[3] == 0 && p->field38 == 0) {
        if (p == p->field10 || p->field39 == 0) {
            if (*(p->field30) == 0) {
                return p->field49;
            }
        }
    }
    switch (p->field49) {
    case 2:
        return 1;
    case 3:
        return 1;
    case 6:
        return 4;
    }
    return p->field49;
}

int PadInfoMode(int port, int mode, int param)
{
    struct PadStateInternal *p = D_800B4698(port);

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
    struct PadStateInternal *p = D_800B4698(port);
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
    struct PadStateInternal *p = D_800B4698(port);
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
    struct PadStateInternal *p = D_800B4698(port);
    return _padSetActAlign(p, align);
}

int PadSetMainMode(int port, int mode, int lock)
{
    struct PadStateInternal *p = D_800B4698(port);
    return _padSetMainMode(p, mode & 0xFF, lock & 0xFF);
}

extern void _padSetAct(struct PadStateInternal *, int, int);

void PadSetAct(int port, int data, int length)
{
    struct PadStateInternal *p = D_800B4698(port);
    _padSetAct(p, data, length);
}
