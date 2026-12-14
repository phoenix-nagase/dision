#include "common.h"
#include "ovl3/structs.h"

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800CBFEC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800CFBEC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800D37EC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800D73EC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800DAFEC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800E27EC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800EA00C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800F180C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800F900C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_800F902C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_8010082C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_8010802C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_8010F82C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_8011702C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_80117A4C);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_801181CC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_801189CC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_801191CC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_801195CC);

void func_8011B328(void *v)
{
    St_8011B328 *s = (St_8011B328 *)v;
    int i;

    i = 0;
    s->u04 = 0x10;
    s->u06 = 0x18;
    s->c0C = 0x80;
    s->c0D = 0x80;
    s->c0E = 0x80;
    s->u00 = 0;
    s->u02 = 0;
    s->c0F = 0x60;
    s->f10 = 0;
    s->f2D0 = 0;
    s->f2D4 = 0;
    s->f2D8 = 0;
    s->f2DC = 0;
    s->f2E0 = 0;
    for (; i < 100; i++) {
        s->h[i] = 0;
        s->b[i] = 0;
    }
    s->f2E4 = 0;
}

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_80119FCC);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_8011B258);

INCLUDE_RODATA("asm/jpn1/ovl3/nonmatchings/game_8011B328", D_8011B274);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011B328", func_8011B39C);

INCLUDE_ASM("asm/jpn1/ovl3/nonmatchings/game_8011B328", func_8011B690);
