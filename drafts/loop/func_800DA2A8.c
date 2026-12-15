/* claude-sonnet-5-5, round 2 of 5: 6 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"
#include "ovl1/variables.h"
#include "ovl1/functions.h"

extern char *D_800DDA60;
extern int func_800A0E88(char *, int);
extern int func_800A1308(int);

int func_800DA2A8(int arg)
{
    int r;
    char *v1;
    char *a0;
    int ret;

    r = func_800A0E88(D_800DDA60 + 0x18, 5);
    func_800A1308(1);
    if (r == 0) {
        v1 = D_800DDA60 + 0xE0;
        a0 = D_800DDA60 + 0x4E0;
    } else {
        v1 = D_800DDA60 + 0x18;
        a0 = D_800DDA60 + 0x418;
    }
    ret = 1;
    if (arg == 0) {
        ret = (int)v1;
    } else if (arg == 1) {
        ret = (int)a0;
    }
    return ret;
}
