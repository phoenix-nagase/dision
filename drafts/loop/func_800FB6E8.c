/* claude-sonnet-5-5, round 1 of 4: 17 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern short D_80111688[];
extern char D_8009B904[];

int func_800FB6E8(void)
{
    int r;
    int v;
    char *q;

    *(int *)((char *)D_800BCE50 + 0x60) =
        D_80111688[*(short *)(D_800BCE60 + 0x38C)];
    r = func_8002C63C((int)((char *)D_800BCE50 + 0x60), 1);
    q = (char *)D_80112DC4;
    *(int *)(q + 0x1C8) += r;
    v = func_80027410(r);
    q = (char *)D_80112DC4;
    *(int *)(q + 0x1D0) = v;
    *(int *)(q + 0x1CC) = 0;
    *(int *)(D_800BCE60 + 0x44) = 1;
    func_8002C82C((int)((char *)D_800BCE50 + 0x60), 1, v, D_8009B904);
    return 1;
}
