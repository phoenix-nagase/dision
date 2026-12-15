/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 104, built 112 (2 word(s) differ word by word) */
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
extern int (*D_80192F24)(char *, int);
extern char *D_80192F20;
extern char D_801229E4[];

int DrawSync(int mode)
{
    if (D_80192F2A >= 2) {
        D_80192F24(D_801229E4, mode);
    }
    return (*(int (**)(int))(D_80192F20 + 0x3C))(mode);
}
