/* claude-sonnet-5-5, round 1 of 4: size differs: retail 712, built 704 (159 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_800B6260;
extern int D_800B625C;
extern volatile unsigned char cdInterruptStatus[3];
extern volatile unsigned char *cdReg0;
extern char D_800C7EC8[8];
extern char D_800C7EC0[8];
extern char D_800C7ED0[8];
extern int D_800C7ED8;
extern int D_800C7EDC;
extern char *D_800C7EE0;
extern int D_800B6280[];
extern int D_800B6300[];
extern unsigned char D_800B6279;
extern char D_80024D00[];
extern char D_80024D10[];
extern char cdReadyName[];
extern int func_800A34B8(void);
extern int puts(const char *);
extern int printf(const char *, ...);
extern int CD_flush(void);

int CD_ready(int mode, char *result)
{
    int r, fl, st, i;
    char *s, *d;

    D_800C7ED8 = VSync(-1) + 0x3C0;
    D_800C7EDC = 0;
    D_800C7EE0 = cdReadyName;
    for (;;) {
        r = 0;
        if (D_800C7ED8 < VSync(-1) || D_800C7EDC++ > 0x3C0000) {
            puts(D_80024D00);
            printf(D_80024D10, D_800B6300[cdInterruptStatus[0]], D_800B6280[D_800B6279], D_800C7EE0, D_800B6300[cdInterruptStatus[1]]);
            CD_flush();
            r = -1;
        }
        if (r)
            return r;
        if (CheckCallback()) {
            st = *cdReg0 & 3;
            while ((fl = func_800A34B8()) != 0) {
                if (fl & 4) {
                    if (D_800B6260)
                        ((void (*)(int, char *))D_800B6260)(cdInterruptStatus[1], D_800C7EC8);
                }
                if (fl & 2) {
                    if (D_800B625C)
                        ((void (*)(int, char *))D_800B625C)(cdInterruptStatus[0], D_800C7EC0);
                }
            }
            *cdReg0 = st;
        }
        r = cdInterruptStatus[2];
        if (r) {
            cdInterruptStatus[2] = 0;
            if (result) {
                s = D_800C7ED0;
                d = result;
                for (i = 7; i != -1; i--)
                    *d++ = *s++;
            }
            return r;
        }
        r = cdInterruptStatus[1];
        if (r) {
            cdInterruptStatus[1] = 0;
            if (result) {
                s = D_800C7EC8;
                d = result;
                for (i = 7; i != -1; i--)
                    *d++ = *s++;
            }
            return r;
        }
        if (mode)
            return 0;
    }
}
