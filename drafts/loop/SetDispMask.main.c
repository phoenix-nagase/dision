/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 152, built 144 (38 word(s) differ word by word) */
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

extern unsigned char D_80192F2A;
extern void (*D_80192F24)(char *, int);
extern GpuDriver *D_80192F20;
extern char D_801229D0[];
extern void func_8012892C(void *, int, int);

void SetDispMask(int mask)
{
    int cmd;

    if (D_80192F2A >= 2) {
        D_80192F24(D_801229D0, mask);
    }

    if (mask == 0) {
        func_8012892C(&D_80192F2A + 0x6A, -1, 0x14);
    }

    cmd = 0x03000001;
    if (mask != 0) {
        cmd = 0x03000000;
    }

    (*(void (**)(int))((char *)D_80192F20 + 0x10))(cmd);
}
