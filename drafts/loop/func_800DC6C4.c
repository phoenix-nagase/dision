/* z-ai/glm-5.3-flash, round 3 of 6: 51 word(s) differ */
#include "common.h"
#include "psyq/libgpu.h"
#include "ovl1/structs.h"

typedef void *(*Fn)(void *, int, int);
typedef void (*Fn0)(void);
extern void *D_800DD9DC;
extern Fn D_800DD934[7];
extern Fn0 D_800DD950[];

void func_800DC6C4(int idx)
{
    char *obj = (char *)D_800DD9DC;
    int *a1 = ((int **)obj)[9]; /* +0x24 */
    int s2 = *(int *)(obj + 0x10);
    unsigned v1;
    int s0;

    if (*a1 != -1) {
        s0 = idx * 12;
        do {
            v1 = *a1;
            if (v1 >= 7) {
                break;
            }
            a1 = (int *)D_800DD934[v1]((void *)(a1 + 1), s2,
                                       *(int *)(obj + 0x20) + s0);
        } while (*a1 != -1);
    }
    D_800DD950[idx]();
}
