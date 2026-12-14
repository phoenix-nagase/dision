/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 172, built 168 (42 word(s) differ word by word) */
#include "common.h"

extern char *D_800BD054;
extern int func_8011C39C(char *);
extern void func_8002C4DC(void);
extern void func_800A2098(int);

int func_8011C2F0(int arg)
{
    volatile int i;

    if (arg != 0) {
        if (func_8011C39C(D_800BD054)) {
            return 1;
        }
        return 0;
    }

    for (i = 0x78; i >= 0; i--) {
        if (func_8011C39C(D_800BD054)) {
            return 1;
        }
        func_8002C4DC();
        func_800A2098(0);
    }

    D_800BD054[0xA0] = 1;
    return 1;
}
