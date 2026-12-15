/* claude-sonnet-5-5, round 1 of 4: size differs: retail 204, built 208 (2 word(s) differ word by word) */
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

extern int (*D_800B4698)(void);

int PadGetState(void) {
    unsigned char *p = (unsigned char *)D_800B4698();
    int s;

    if (p[0x37] != 0 || p[0x38] != 0 ||
        ((unsigned char *)*(unsigned char **)(p + 0x10) != p && p[0x39] != 0) ||
        *(*(unsigned char **)(p + 0x30)) != 0) {
        s = p[0x49];
        switch (s) {
        case 3:
            return 1;
        case 2:
            return 1;
        case 6:
            return 4;
        }
    }
    return p[0x49];
}
