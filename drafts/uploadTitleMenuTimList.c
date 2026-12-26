#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/functions.h"

extern s32 **relocateOffsetList(void *list, ...);

/* Retail uses a1 left by relocateOffsetList as the count for the upload. */
int uploadTitleMenuTimList(int *list)
{
    int *scratch = allocResidentBytes(0x30000);
    int count = *list;
    int *source;
    int **items;

    if (count == 0x1A7A6C55) {
        func_800AFD08(list, (int)scratch);
        source = scratch;
        count = *scratch;
    } else {
        source = list;
    }
    items = relocateOffsetList(source, count);
    uploadTimList(items, (u16)((int *)items)[-1]);
    DrawSync(0);
    setResidentArenaCursor((u32)scratch);
    return 1;
}
