#include "common.h"
#include "ace3/functions.h"

void InitCARD(int val)
{
    int state;

    ChangeClearPAD(0);
    VSync(0);
    state = EnterCriticalSection();
    if (ReadInitPadFlag() == 0)
        val = 0;
    InitCARD2(val);
    _copy_memcard_patch();
    _patch_card();
    _patch_card2();
    _patch_card_info();
    if (state == 1)
        ExitCriticalSection();
}

int StartCARD(void)
{
    int r;

    r = EnterCriticalSection();
    StartCARD2();
    ChangeClearPAD(0);

    if (r == 1) {
        ExitCriticalSection();
        return 0;
    }

    return 0;
}

int StopCARD(void)
{
    StopCARD2();
    _ExitCard();
    return 0;
}
