/* claude-opus-5-5, round 2 of 2: size differs: retail 56, built 52 (9 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libspu.h"

typedef struct {
    u8 a;
    u8 pad;
    s16 b;
} Unk8002F294;

unsigned char D_800BCE99;
extern Unk8002F294 D_800C6570[];

void func_8002F294(int a0, int a1)
{
    Unk8002F294 *p = &D_800C6570[D_800BCE99];
    p->b = a0;
    p->a = a1;
    D_800BCE99 = (D_800BCE99 + 1) & 0x1F;
}
