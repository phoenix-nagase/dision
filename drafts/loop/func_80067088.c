/* claude-sonnet-5-5, round 1 of 4: 15 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern u_long *func_80066EF8(s16 a0, s16 a1, void *a2, u_long *a3, void *a4);
extern u_long *func_8006701C(s16 a0, void *a1, u_long *a2);
extern u_long *func_8006704C(s16 a0, void *a1, u_long *a2);

typedef struct {
    s32 f0;
    char pad4[8];
    u_long *fC;
    u_long *f10;
    u_long *f14;
    char pad18[0x14];
    char f2C[0x14];
    char f40[8];
    char f48[0x50];
    s16 *f98;
    char pad9C[4];
} Rec_80067088;

void func_80067088(void *arg0, Unk1F800000 *arg1)
{
    Rec_80067088 *rec = (Rec_80067088 *)arg0;
    s16 *p;

    if (rec->f0 >= 0) {
        do {
            p = rec->f98;
            rec->fC = arg1->f4;
            arg1->f4 = func_80066EF8(p[0], p[1], rec->f2C, arg1->f4, &arg1->f14);
            rec->f10 = arg1->f4;
            arg1->f4 = func_8006701C(p[4], rec->f40, arg1->f4);
            rec->f14 = arg1->f4;
            arg1->f4 = func_8006704C(p[2], rec->f48, arg1->f4);
            rec++;
        } while (rec->f0 >= 0);
    }
}
