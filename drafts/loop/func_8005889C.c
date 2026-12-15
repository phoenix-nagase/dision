/* z-ai/glm-5.3-flash, round 2 of 5: 18 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern int func_80058938(void *);
extern void func_8002C4DC(void);
extern char *D_800BD054;

int func_8005889C(int a0) {
    volatile int i;
    unsigned char flag;

    if (a0) {
        if (func_80058938(D_800BD054)) {
            return 1;
        }
        return 0;
    }

    i = 0x78;
    flag = 1;
    do {
        if (func_80058938(D_800BD054)) {
            return 1;
        }
        func_8002C4DC();
        VSync(0);
        i = i - 1;
    } while (i >= 0);

    D_800BD054[0xA0] = flag;
    return 1;
}
