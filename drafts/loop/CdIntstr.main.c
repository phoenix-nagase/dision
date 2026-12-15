/* deepseek/deepseek-v4.1-flash-1214, round 1 of 4: size differs: retail 52, built 48 (10 word(s) differ word by word) */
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

extern char *D_80193254[];
extern char D_80122D68[];

char *CdIntstr(u_char intr)
{
    if (intr < 7)
        return D_80193254[intr];
    return D_80122D68;
}
