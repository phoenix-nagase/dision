/* claude-sonnet-5-5, round 2 of 5: size differs: retail 332, built 336 (65 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

extern int D_801931B0;
extern volatile unsigned char D_801931BC;
extern int D_80193128[];
extern int CD_cw(int, u_char *, u_char *, int);
extern int CD_sync(int, u_char *);

int CdControlB(u_char com, u_char *param, u_char *result)
{
    int retry = 3;
    int one = 1;
    unsigned char c = com;
    int saved = D_801931B0;
    int *tab = D_80193128 + c;
    int neg = -1;
    int ret;

    do {
        D_801931B0 = 0;
        if (c != one && (D_801931BC & 0x10)) {
            CD_cw(1, 0, 0, 0);
        }
        if (param && *tab) {
            if (CD_cw(2, param, result, 0))
                goto again;
        }
        D_801931B0 = saved;
        ret = CD_cw(com, param, result, 0);
        if (!ret)
            goto done;
    again:
        ret = -1;
    } while (--retry != neg);
    D_801931B0 = saved;
done:
    if (ret == 0) {
        return CD_sync(0, result) == 2;
    }
    return 0;
}
