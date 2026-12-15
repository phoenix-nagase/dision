/* claude-sonnet-5-5, round 1 of 4: 29 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef struct {
    short a;
    short b;
    int c;
    int d;
} Ent80068454;

typedef struct {
    char pad[0x33E0];
    int mask;
    Ent80068454 e[1];
} Big80068454;

extern Big80068454 *D_800BD080;

int func_80068454(int a0, int a1, short a2, short a3)
{
    int mask = D_800BD080->mask;
    int i;

    if (mask == -1)
        return 0;
    i = 0;
    if (mask & 1) {
        do {
            i++;
        } while (mask & (1 << i));
    }
    mask |= 1 << i;
    D_800BD080->mask = mask;
    D_800BD080->e[i].a = a3;
    D_800BD080->e[i].b = a2;
    D_800BD080->e[i].c = a1;
    D_800BD080->e[i].d = a0;
}
