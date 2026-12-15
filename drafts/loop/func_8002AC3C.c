/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 152, built 164 (31 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern int D_800BCBAC[];
extern int D_800BCBB0;
extern char D_800BCBA8[];

int func_8002AC3C(int a0)
{
    int ret;
    int cmd;

    CdReadyCallback(0);
    CdSyncCallback(0);
    D_800BCBAC[0] = 0;
    D_800BCBAC[1] = 0;
    D_800BCBAC[2] = 0;
    D_800BCBB0 = 0;
    func_8002999C(1);
    if (CdSync(1, D_800BCBA8 + 0x28) == 2)
    {
        if (a0 == 0)
            cmd = 9;
        else if (a0 == 1)
            cmd = 7;
        else
            cmd = 8;
        ret = CdControl(cmd, 0, D_800BCBA8 + 0x28) != 0;
    }
    else
    {
        ret = 0;
    }
    return ret;
}
