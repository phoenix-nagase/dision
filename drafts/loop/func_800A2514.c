/* claude-sonnet-5-5, round 7 of 7: 50 word(s) differ (2 of them relocations to the wrong address) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

typedef struct {
    unsigned short flag;
    unsigned short flag2;
    void (*cb[11])(void);
    unsigned short mask;
} IntrEnvX;

extern IntrEnvX D_800B50AC;
extern unsigned short D_800B50DC;
extern unsigned short D_800B50AE;
extern volatile unsigned short *D_800B613C;
extern volatile unsigned short *D_800B6138;
extern int interruptTimeoutCount;
extern char D_80024B28[];
extern char D_80024B44[];

void func_800A2514(void)
{
    unsigned int m;
    int i;
    void (**p)(void);
    void (**base)(void);
    volatile unsigned short *a;
    volatile unsigned short *b;

    if (D_800B50AC.flag == 0) {
        printf(D_80024B28, *D_800B6138);
        ReturnFromException();
    }
    D_800B50AC.flag2 = 1;
    m = *D_800B613C & (D_800B50AC.mask & *D_800B6138);
    if (m) {
        base = D_800B50AC.cb;
        do {
            i = 0;
            if (m) {
                p = base;
            top:
                if (i >= 11) goto done;
                if (m & 1) {
                    *D_800B6138 = ~(1 << i);
                    if (*p) (*p)();
                }
                p++;
                m >>= 1;
                i++;
                if (m & 0xFFFF) goto top;
            }
        done:
            m = *D_800B613C & (D_800B50DC & *D_800B6138);
        } while (m);
    }
    a = D_800B6138;
    b = D_800B613C;
    if (*a & *b) {
        if (interruptTimeoutCount++ > 0x800) {
            printf(D_80024B44, *a, *b);
            interruptTimeoutCount = 0;
            *D_800B6138 = 0;
        }
    } else {
        interruptTimeoutCount = 0;
    }
    D_800B50AE = 0;
    ReturnFromException();
}
