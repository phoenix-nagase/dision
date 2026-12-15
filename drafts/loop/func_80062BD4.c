/* claude-sonnet-5-5, round 7 of 7: size differs: retail 404, built 384 (101 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

void func_80062BD4(void *arg0, Unk1F800000 *arg1) {
    Unk800BCBAC *s2 = (Unk800BCBAC *)arg0;
    Unk800BCBAC *s0 = (Unk800BCBAC *)((char *)arg0 + 8);
    Unk1F800000 *s1 = arg1;

    if (*(int *)((char *)s2 + 8) < 0)
        return;
    do {
        register int cnt;
        register int *d;
        register u_long *o;
        register short *h;
        int *v;
        void (*cb)(Unk1F800000 *);

        s1->f8 = *(int *)s0;
        *(int *)((char *)s1 + 0xC) = *(int *)s0;
        gte_SetRotMatrix((MATRIX *)((char *)s2 + 0x14));
        cb = *(void (**)(Unk1F800000 *))((char *)s0 + 0x2C);
        if (cb != 0)
            cb(s1);
        v = *(int **)((char *)s0 + 4);
        cnt = v[0];
        d = v + 1;
        o = (u_long *)((char *)s1 + 4);
        h = (short *)((char *)s1 + 0x29E);
        do {
            gte_ldv3c(d);
            gte_rtpt();
            cnt -= 3;
            o += 3;
            h += 3;
            d += 5;
            gte_stsxy3(o, o + 1, o + 2);
            gte_stsz3(h, h + 1, h + 2);
        } while (cnt > 0);
        s1->f8 = *(int *)(*(char **)((char *)s0 + 8) + 0x14);
        func_80062D68(s1);
        s1->f8 = *(int *)(*(char **)((char *)s0 + 8) + 0x18);
        s0 = (Unk800BCBAC *)((char *)s0 + 0x38);
        func_80062EC8(s1);
        s2 = (Unk800BCBAC *)((char *)s2 + 0x38);
    } while (*(int *)s0 >= 0);
}
