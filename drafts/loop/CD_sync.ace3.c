/* claude-sonnet-5-5, round 4 of 7: 61 word(s) differ */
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
extern unsigned char D_800B6279;
extern int D_800B6280[];
extern int D_800B6300[];
extern volatile int D_800C7ED8;
extern volatile int D_800C7EDC;
extern char *D_800C7EE0;
extern char D_80024D00[];
extern char D_80024D10[];
extern char D_80024D88[];
extern int func_800A34B8(void);

int CD_sync(int mode, unsigned char *result)
{
    int s0;
    int s1;
    int r;
    int c;
    unsigned char *d;
    char *s;
    int n;
    int *tab1 = D_800B6280;
    int *tab2 = D_800B6300;
    volatile unsigned char *st = cdInterruptStatus;
    volatile unsigned char *st1 = cdInterruptStatus + 1;
    int two = 2;

    D_800C7ED8 = VSync(-1) + 0x3C0;
    D_800C7EDC = 0;
    D_800C7EE0 = D_80024D88;
    for (;;) {
        if (VSync(-1) > D_800C7ED8 || D_800C7EDC++ > 0x3C0000) {
            puts(D_80024D00);
            printf(D_80024D10, D_800C7EE0, tab1[D_800B6279],
                   tab2[st[0]], tab2[st[1]]);
            CD_flush();
            r = -1;
        } else {
            r = 0;
        }
        if (r)
            return r;
        if (CheckCallback()) {
            s1 = *cdReg0 & 3;
            while ((s0 = func_800A34B8()) != 0) {
                if (s0 & 4) {
                    if (D_800B6260)
                        ((void (*)(int, char *))D_800B6260)(*st1, D_800C7EC8);
                }
                if (s0 & 2) {
                    if (D_800B625C)
                        ((void (*)(int, char *))D_800B625C)(st[0], D_800C7EC0);
                }
            }
            *cdReg0 = s1;
        }
        c = st[0];
        if (c == two || c == 5) {
            st[0] = two;
            if (result) {
                s = D_800C7EC0;
                d = result;
                for (n = 7; n != -1; n--)
                    *d++ = *s++;
            }
            return c;
        }
        if (mode)
            return 0;
    }
}
