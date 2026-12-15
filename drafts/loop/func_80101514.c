/* claude-sonnet-5-5, round 6 of 7: size differs: retail 92, built 96 (11 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"

extern void func_800AC7F8(void *, int, int, int, void *);

typedef struct {
    unsigned int v;
} U32U __attribute__((packed));

void *func_80101514(int a, void *ot, void *p)
{
    func_800AC7F8(p, 0, 0, (a & 3) << 5, 0);
    ((U32U *)((char *)p + 2))->v = ((U32U *)((char *)ot + 2))->v;
    ((U32U *)((char *)ot + 2))->v = (unsigned int)p << 8;
    return (char *)p + 12;
}
