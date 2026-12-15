/* claude-sonnet-5-5, round 1 of 4: size differs: retail 316, built 320 (77 word(s) differ word by word) */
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
extern unsigned char D_801931BC;
extern int D_80193128[];
extern int CD_cw(int, u_char *, u_char *, int);

int CdControl(u_char com, u_char *param, u_char *result) {
    int retry = 3;
    int cb = D_801931B0;
    int ret = 0;
    int *p = &D_80193128[com];
    do {
        D_801931B0 = 0;
        if (com != 1 && (D_801931BC & 0x10)) {
            CD_cw(1, 0, 0, 0);
        }
        if (param == 0 || *p == 0 || CD_cw(2, param, result, 0) == 0) {
            D_801931B0 = cb;
            if (CD_cw(com, param, result, 0) == 0) {
                return ret + 1;
            }
        }
    } while (--retry != -1);
    D_801931B0 = cb;
    ret = -1;
    return ret + 1;
}
