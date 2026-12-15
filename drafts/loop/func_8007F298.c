/* claude-sonnet-5-5, round 5 of 7: 4 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern void *memset(void *, int, int);
extern void func_800849EC();
extern void func_8007DA1C();
extern void func_800796B8();
extern void func_80079730();

char *D_800BD0B8;

void func_8007F298(void) {
    int i;
    SVECTOR sv;
    MATRIX m;
    int a, b, c;

    *(int *)(D_800BD0B8 + 0x1018) = 0;
    *(int *)(D_800BD0B8 + 0x1840) = -1;
    *(int *)(D_800BD0B8 + 0x1844) = -1;
    *(int *)(D_800BD0B8 + 0x1848) = 0;
    *(int *)(D_800BD0B8 + 0x101C) = *(int *)(D_800BD0B8 + 0x10);
    memset(&sv, 0, 8);
    sv.vz = 0x4800;
    func_80030778((SVECTOR *)(D_800BD0B8 + 0x1038), &m);
    gte_SetRotMatrix(&m);
    gte_ldv0(&sv);
    gte_rtv0();
    gte_stlvnl((VECTOR *)(D_800BD0B8 + 0x1820));
    a = *(int *)(D_800BD0B8 + 0x1820);
    b = *(int *)(D_800BD0B8 + 0x1828);
    *(int *)(D_800BD0B8 + 0x1830) = 0;
    *(int *)(D_800BD0B8 + 0x1834) = 0;
    *(int *)(D_800BD0B8 + 0x1838) = 0;
    *(int *)(D_800BD0B8 + 0x1820) = a << 3;
    c = *(int *)(D_800BD0B8 + 0x1824);
    *(int *)(D_800BD0B8 + 0x1828) = b << 3;
    *(int *)(D_800BD0B8 + 0x1824) = c << 3;
    func_800849EC();
    func_8007DA1C();
    func_8006C530();
    for (i = 0; i < 0x40; i++) {
        func_8002759C((int *)(D_800BD0B8 + 0x1020 + i * 0x20), (int *)(D_800BD0B8 + 0x18 + i * 0x20), 8);
    }
    for (i = 0; i < 0x40; i++) {
        func_8002759C((int *)D_800BCE5C[i], (int *)(D_800BD0B8 + 0x18 + i * 0x20), 8);
    }
    func_800796B8((char *)*D_800BCE5C + 8, D_800BD0B8 + 0x1820);
    func_80079730(0, 0, 0);
}
