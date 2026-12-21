#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libgpu.h"

extern Unk800C5A10 D_800C5A10[];
int func_8002DCF8(int);
s32 func_8002DBE0(s32 id)
{
    int c = *(u8 *)&D_800C5A10[id];

    if (c != 0xFF || (c = func_8002DCF8(id)) != 0xFF || (c = func_8002DD38()) != 0xFF) {
        initGameVoice(id, c);
        return c;
    }
    return 0xFF;
}
