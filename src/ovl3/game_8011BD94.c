#include "common.h"
#include "ovl3/functions.h"

/* Used by this file alone; defined in another. */
extern void *D_800BD054;
extern char D_8011E98C[];
extern char D_8011E994[];
extern int *D_800BD050;

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011BD94);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011C05C);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011C100);

void func_8011C260(void) {
    void *s = D_800BD054;

    func_8002C928(
        *(int *)((char *)s + 0xCC),
        *(int *)((char *)s + 0xD4),
        *(int *)((char *)s + 0xD0),
        0x2000,
        func_8011C2A0);
}

int func_8011C2A0(void)
{
    char *p = *(char **)&D_800BD054;
    int r = 1;
    p[0xA0] = r;
    return r;
}

int func_8011C2B4(void)
{
    func_8002C6A8(0, 0);
    return 1;
}

int func_8011C2D8(void) {
    return *(unsigned char *)((char *)D_800BD054 + 0x9E) == 0;
}

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011C2F0);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011C39C);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011CB5C);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011D474);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011D59C);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011D8F4);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011E474);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011BD94", func_8011E744);

int func_8011E7FC(void)
{
    func_8002C6A8(0, 0);
    func_800A8440(D_8011E98C, D_800BD050[0x18]);
    func_800A8440(D_8011E994, D_800BD050[0x19]);
    return 1;
}
