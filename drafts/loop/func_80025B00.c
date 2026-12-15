/* claude-sonnet-5-5, round 1 of 4: size differs: retail 200, built 204 (13 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libapi.h"
#include "psyq/stdio.h"

typedef struct { char d[8]; } St8;

extern char D_800BCB7C[];
extern char D_800BCB74[8];

void func_80025B00(void)
{
    St8 st;

    st = *(St8 *)D_800BCB7C;
    ResetCallback();
    func_800A2D28(0);
    while (!CdInit())
        ;
    CdSetDebug(0);
    VSync(3);
    ResetGraph(0);
    SetDispMask(1);
    InitGeom();
    SsUtReverbOff();
    InitCARD(0);
    StartCARD();
    _bu_init();
    func_8002654C((char *)D_800BCE60 + 0x50, D_800BCB74, 2, 3);
    ExitCriticalSection();
}
