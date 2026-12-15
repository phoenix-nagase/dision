/* z-ai/glm-5.3-flash, round 1 of 4: 9 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"

extern int func_800AFD08(void);
extern int func_80027338(void *);
extern int func_8002722C(int, int);

int func_800272F0(int a0, void *a1)
{
    int r;

    func_800AFD08();
    r = func_80027338(a1);
    func_8002722C(r, *(int *)a1);
    return r;
}
