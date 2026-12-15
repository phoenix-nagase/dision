/* z-ai/glm-5.3-flash, round 2 of 5: 4 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern char D_80010060[];

int func_80027410(unsigned int size) {
    Unk800BCE60 *h;
    unsigned int req, old, newp, limit;

    req = ((size + 3) >> 2) << 2;
    limit = 0x801FB700;
    h = D_800BCE60;
    old = *(unsigned int *)((char *)h + 0x1C);
    newp = old + req;
    *(unsigned int *)((char *)h + 0x1C) = newp;
    if (limit < newp) {
        printf(D_80010060, newp + 0x7FE04900, req);
        return 0;
    }
    return old;
}
