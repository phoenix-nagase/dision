/* claude-sonnet-5-5, round 2 of 5: 2 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void **D_800BD060;

void func_8005E2C0(void)
{
    int i;
    void *t;

    D_800BD060 = (void **)func_80027410(8);
    for (i = 0; i < 2; i++) {
        t = func_80027410(0x424);
        D_800BD060[i] = t;
        func_8005E10C(t);
    }
}
