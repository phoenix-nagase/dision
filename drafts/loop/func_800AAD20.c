/* claude-opus-5-5, round 1 of 2: size differs: retail 40, built 48 (12 word(s) differ word by word) (retail has 4 byte(s) of padding  */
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

void func_800AAD20(char *p, int c, int n)
{
    while (n--)
        *p++ = c;
}
