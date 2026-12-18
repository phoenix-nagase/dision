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

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padentry", PadGetState);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padentry", PadInfoMode);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padentry", PadInfoAct);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padentry", PadInfoComb);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padentry", PadSetActAlign);

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/libpad_padentry", PadSetMainMode);

extern void *(*D_800B4698)(int);
extern void _padSetAct(int *, int, int);

void PadSetAct(int port, int data, int length)
{
    int *p = D_800B4698(port);
    _padSetAct(p, data, length);
}
