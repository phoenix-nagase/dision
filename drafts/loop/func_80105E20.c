/* z-ai/glm-5.3-flash, round 2 of 5: 8 word(s) differ */
#include "common.h"

typedef struct { s16 unk00; u8 unk02; u8 pad03[0xD]; s16 unk10; } Rec;
typedef struct { char pad[0x9C8]; Rec *recs; } S1;
typedef struct { char pad[0x50]; int unk50; } S2;

extern S1 *D_80112DAC;
extern S2 *D_80112DC4;
extern void (*D_80112B9C[])(void);
extern void func_80105D54(void);
extern void func_801030E0(void);

void func_80105E20(void)
{
    Rec *rec;

    if (D_80112DAC->recs->unk00 != D_80112DC4->unk50)
    {
        do
        {
            rec = D_80112DAC->recs;
            D_80112B9C[rec->unk02]();
            rec = D_80112DAC->recs;
            D_80112DAC->recs = rec + 1;
        } while (rec->unk10 == D_80112DC4->unk50);
    }

    func_80105D54();
    func_801030E0();
    D_80112DC4->unk50 = D_80112DC4->unk50 + 1;
}
