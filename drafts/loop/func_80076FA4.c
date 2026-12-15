/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 96, built 100 (19 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern Unk800BD094 *D_800BD094;
typedef struct { char pad[0x4E]; unsigned short f4E; } Unk800BCE5C_S;
extern Unk800BCE5C_S **D_800BCE5C;
void func_80029588(void);
void func_8006CB44(int arg);

void func_80076FA4(void) {
    int pad[2];
    Unk800BD094 *p;
    Unk800BCE5C_S *q;

    p = D_800BD094;
    if ((p->f0 & 0x7000) == 0) {
        q = *D_800BCE5C;
        q->f4E = q->f4E - 1;
        func_80029588();
        func_8006CB44(2);
    }
}
