/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 184, built 176 (36 word(s) differ word by word) */
#include "common.h"

extern char *D_800BCE60;
extern char *D_800BD050;
extern void func_800A8680();
extern int func_8011BD94();
extern void func_800A8788();
extern void func_8011E7FC();

int func_8011E744(void)
{
    int n;

    n = *(int *)(D_800BCE60 + 4);
    *(char **)(D_800BD050 + 0x40) = D_800BD050 + n * 24 + 0xC;
    *(int *)(D_800BD050 + 0x3C) = *(int *)(D_800BD050 + n * 4 + 4);
    func_800A8680(D_800BD050 + n * 24 + 0xC, 6);
    if (func_8011BD94() == 0) {
        func_800A8788(*(char **)(D_800BD050 + 0x40) + 0x14);
        return 0;
    }
    func_8011E7FC();
    return *(int *)(D_800BCE60 + 0x3A0) | 0x60000000;
}
