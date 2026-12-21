#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/functions.h"

/* Retail uses a1 left by relocateOffsetList as the count for the upload. */
int func_800D8BA8(int *list)
{
    int *scratch = func_80027410(0x30000);

    if (*list == 0x1A7A6C55) {
        func_800AFD08(list, (int)scratch);
        list = scratch;
    }
    func_8002722C(relocateOffsetList(list), (u16)*list);
    DrawSync(0);
    func_80027538((u32)scratch);
    return 1;
}
