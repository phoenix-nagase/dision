/* claude-sonnet-5-5, round 1 of 4: size differs: retail 360, built 368 (69 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern volatile unsigned int *D_801934B8;
extern volatile unsigned char D_8019348C[3];
extern volatile unsigned char D_801931CD;
extern char *D_801931D4[];
extern char *D_80193254[];
extern volatile int D_801CB688;
extern volatile int D_801CB68C;
extern char *volatile D_801CB690;
extern char D_80122EB4[];
extern char D_80122EC4[];
extern char D_80122FC0[];
extern int puts(const char *s);
extern int printf(const char *fmt, ...);
extern int CD_flush(void);

int CD_datasync(int wait)
{
    int r;
    D_801CB688 = VSync(-1) + 0x3C0;
    D_801CB68C = 0;
    D_801CB690 = D_80122FC0;
    for (;;) {
        if (D_801CB688 < VSync(-1) || (D_801CB68C++ > 0x3C0000)) {
            puts(D_80122EB4);
            printf(D_80122EC4, D_80193254[D_8019348C[0]], D_801931D4[D_801931CD], D_801CB690, D_80193254[D_8019348C[1]]);
            CD_flush();
            r = -1;
        } else {
            r = 0;
        }
        if (r != 0)
            return -1;
        if (!(*D_801934B8 & 0x1000000))
            return 0;
        if (wait != 0)
            return 1;
    }
}
