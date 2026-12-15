/* deepseek/deepseek-v4.1-flash-1214, round 3 of 6: 50 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"

extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void SysDeqIntRP(int, void *);
extern void SysEnqIntRP(int, void *);
extern int ChangeClearRCnt(int, int);

extern int D_80194EE0;
extern int *D_80194F08;
extern char *D_80194EDC;
extern void (*D_80194EAC)(void *);
extern char D_801CEDC8[];
extern int D_801CEDD8[2];

void _padStartCom(void)
{
    int *p;

    D_80194EE0 = 0;
    EnterCriticalSection();
    SysDeqIntRP(2, D_801CEDC8);
    SysEnqIntRP(2, D_801CEDC8);
    p = D_80194F08;
    p[0] = -2;
    p[1] |= 1;
    ChangeClearRCnt(3, 0);
    ExitCriticalSection();
    D_80194EAC(D_80194EDC);
    D_80194EAC(D_80194EDC + 0xF0);
    D_801CEDD8[1] = 0;
    D_801CEDD8[0] = 0;
    D_80194EE0 = 1;
}
