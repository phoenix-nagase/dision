/* claude-sonnet-5-5, round 1 of 4: 77 word(s) differ (1 of them relocations to the wrong address) */
#include "common.h"

extern int padCommunicationActive;
extern int padMultitapEnabled;
extern void *padSerialResultHook;
extern void *padPortResetHook;
extern void *padTransmitByteHook;
extern void *padPrepareDataHook;
extern void *padPortCodeHook;
extern void *padPortLookupHook;
extern void *padFinishReplyHook;
extern char *padPorts;
extern char D_800C7CB8[];
extern char D_800C7C70[];
extern char D_800C7C28[];
extern void func_8009DF98();
extern void func_8009DF30();
extern void func_8009E09C();
extern void func_8009E158();
extern void func_8009E3D4();
extern void func_8009E40C();
extern void latchDirectPadCommand();
extern void _padInitDirSeq();
extern void bzero();
extern void _padSetVsyncParam();

void PadInitDirect(char *a0, char *a1)
{
    char *p;
    char *q;
    char *s;
    char *t;
    int i;
    int j;

    padCommunicationActive = 0;
    padMultitapEnabled = 0;
    _padInitDirSeq();
    p = D_800C7CB8;
    padSerialResultHook = (void *)func_8009DF98;
    padPortResetHook = (void *)func_8009DF30;
    padTransmitByteHook = (void *)func_8009E09C;
    padPrepareDataHook = (void *)func_8009E158;
    padPortCodeHook = (void *)func_8009E3D4;
    padPortLookupHook = (void *)func_8009E40C;
    padPorts = p;
    padFinishReplyHook = (void *)latchDirectPadCommand;
    bzero(p, 0x1E0);
    s = D_800C7C70;
    t = D_800C7C28;
    *(char **)(p + 0x30) = a0;
    *(char **)(p + 0x120) = a1;
    for (i = 0; i < 2; i++) {
        char *b;
        *(int *)(p + 0xC) = 0;
        *(char **)(p + 0x10) = p;
        b = *(char **)(p + 0x30);
        *b = 0xFF;
        b = *(char **)(p + 0x30);
        b[1] = 0;
        *(char **)(p + 0x3C) = t;
        *(char **)(p + 0x40) = s;
        q = p + 0x5D;
        j = 5;
        do {
            *q = 0xFF;
            j--;
            q++;
        } while (j >= 0);
        s += 0x23;
        t += 0x23;
        p += 0xF0;
    }
    _padSetVsyncParam();
    padCommunicationActive = 1;
}
