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

struct PadStateInternal {
    char pad0[0x10];
    struct PadStateInternal *field10;
    char pad14[0x1c];
    unsigned char *field30;
    unsigned int field34;
    unsigned char field38;
    char pad39[0x10];
    unsigned char field49;
};
extern void *(*D_80194EBC)(int);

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

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padentry", PadChkMtap);

int PadGetState(int port)
{
    struct PadStateInternal *p;

    p = (struct PadStateInternal *)D_80194EBC(port);
    if ((p->field34 & 0xFFFF0000) == 0) {
        if (p == p->field10 || p->field38 == 0) {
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

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padentry", PadInfoMode);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padentry", PadInfoAct);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padentry", PadInfoComb);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padentry", PadSetActAlign);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libpad_padentry", PadSetMainMode);

extern void _padSetAct(char *, int, int);

void PadSetAct(int port, int data, int length)
{
    char *p = D_80194EBC(port);
    _padSetAct(p, data, length);
}
