/* z-ai/glm-5.3-flash, round 5 of 7: size differs: retail 148, built 156 (38 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void *D_800BD0B8;
extern int func_8007EBB4(void *, int, void *);

void func_8007EC54(void *arg)
{
    int count;
    int x;
    int i;
    int local;

    count = *(int *)D_800BD0B8;
    x = *((int *)D_800BD0B8 + 4);
    if (count > 0) {
        for (i = 0; i < count; i++) {
            local = 0;
            do {
                if (x >= *((int *)D_800BD0B8 + 2)) {
                    x = *((int *)D_800BD0B8 + 1);
                }
                x = func_8007EBB4(&local, x, arg);
            } while (local != 0);
        }
    }
}
