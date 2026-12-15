/* claude-sonnet-5-5, round 4 of 7: 11 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"

extern char *D_80112E30;
extern Unk80112C08 D_80112C08[];
extern char D_8009B904[];

void func_80108298(void)
{
    int r;
    int one;

    *(int *)(D_800BCE50 + 0x60) = D_80112C08[(unsigned char)D_80112E30[0x4000]].f0;
    r = func_8002C63C(D_800BCE50 + 0x60, 1);
    r = func_80027410(r);
    one = 1;
    func_8002C82C(D_800BCE50 + 0x60, one, r, D_8009B904);
    *(int *)(D_800BCE60 + 0x44) = one;
    D_80112E30[0x4001] = one;
}
