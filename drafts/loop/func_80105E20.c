/* claude-sonnet-5-5, round 2 of 5: 3 word(s) differ */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/inline_c.h"
#include "psyq/libgpu.h"

typedef struct { s16 a; u8 b; u8 pad[13]; } Rec16;
extern char *D_80112DAC;
extern void (*D_80112B9C[])(int);
extern void func_80105D54(void);

void func_80105E20(void)
{
    Rec16 *p;
    Rec16 *q;

    if (((Rec16 *)*(Rec16 **)(D_80112DAC + 0x9C8))->a != D_80112DC4[0x14])
    {
        goto done;
    }
    do
    {
        p = *(Rec16 **)(D_80112DAC + 0x9C8);
        D_80112B9C[p->b](p->a);
        q = *(Rec16 **)(D_80112DAC + 0x9C8);
        *(Rec16 **)(D_80112DAC + 0x9C8) = q + 1;
    } while (q[1].a == D_80112DC4[0x14]);
done:
    func_80105D54();
    func_801030E0();
    D_80112DC4[0x14] = D_80112DC4[0x14] + 1;
}
