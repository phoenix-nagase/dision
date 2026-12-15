/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 220, built 240 (60 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern char *D_800BD0B8;
extern char *D_800BCE5C;

void func_8007F0F8(void)
{
    if (*(int *)D_800BD0B8 == 0) {
        int v;
        int s2;
        int s3;
        int i;

        v = *(int *)(D_800BD0B8 + 4);
        *(int *)(D_800BD0B8 + 0x10) = v;
        *(int *)(D_800BD0B8 + 0xC) = v;

        s2 = 0x18;
        s3 = 0x818;
        for (i = 0; i < 0x40; i++) {
            char *dst;
            char *p;

            dst = D_800BD0B8 + s2;
            p = *(char **)(D_800BCE5C + i * 4);
            s2 += 0x20;
            func_8002759C(dst, p, 8);
            func_8002759C(D_800BD0B8 + s3, p, 8);
            s3 += 0x20;
        }
    }

    func_8007E720();
    func_8007DFC4(0, 0, 0, 0);
    *(int *)D_800BD0B8 = *(int *)D_800BD0B8 + 1;
}
