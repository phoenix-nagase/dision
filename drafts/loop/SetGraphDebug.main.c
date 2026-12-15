/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 92, built 112 (25 word(s) differ word by word) */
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

extern unsigned char D_80192F2A[];
extern int (*D_80192F24)();
extern char D_80122974[];

int SetGraphDebug(int level)
{
    int old = D_80192F2A[0];
    D_80192F2A[0] = level;
    if ((unsigned char)level) {
        D_80192F24(D_80122974, D_80192F2A[0], D_80192F2A[-2], D_80192F2A[1]);
    }
    return old;
}
