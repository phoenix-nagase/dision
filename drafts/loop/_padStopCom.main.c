/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: 5 word(s) differ */
#include "common.h"

extern void EnterCriticalSection(void);
extern int ChangeClearRCnt(int, int);
extern int SysDeqIntRP(int, void *);
extern void ExitCriticalSection(void);
extern char D_801CEDC8[];

void _padStopCom(void)
{
    EnterCriticalSection();
    ChangeClearRCnt(3, 1);
    SysDeqIntRP(2, D_801CEDC8);
    ExitCriticalSection();
}
