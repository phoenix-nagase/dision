/* claude-sonnet-5-5, round 3 of 6: size differs: retail 408, built 404 (87 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

s32 *D_800BCE50;
s32 *D_800BCE48;
extern int func_800272F0(int, int);
extern int func_80027380(int, int, int);
extern int func_800357C0(void);

int func_80035F98(void)
{
    s32 *s2 = D_800BCE50;
    s32 *s3;
    s32 *s1;
    int s0;
    int n;
    s32 *p;

    s3 = (s32 *)func_80027338((void *)s2[0x18]);
    loadSampleBank((void *)s3[3]);
    func_800272F0(s3[2], s3[3]);
    DrawSync(0);
    n = (s3[2] - (int)s3) >> 2;
    s1 = (s32 *)0x801FB700 - n;
    s0 = s1 - s3;
    func_8002759C(s1, s3, n);
    s0 = s0 << 2;
    s1[0] += s0;
    s1[1] += s0;
    s3[0] = (int)(s3 + 4);
    s0 = 0;
    s3[1] = func_800AFD08(s1[0], (s32 *)s3[0]);
    s3[2] = func_800AFD08(s1[1], (s32 *)s3[1]);
    s2[2] = (int)func_80027338((void *)s3[0]);
    s2 += 2;
    if (*(int *)s3[0] > 0) {
        do {
            p = (s32 *)s2[0];
            func_80027380(p[s0], p[s0] + 4, 6);
            s0++;
        } while (s0 < *(int *)s3[0]);
    }
    *(int *)((char *)D_800BCE60 + 0x1040) = *(int *)s3[0];
    s2[1] = s3[1];
    func_80027538(s3[2]);
    D_800BCE50[0x17] = func_80027478(0);
    func_800357C0();
    D_800BCE48[1] = 0;
    D_800BCE48[5] = 0;
    D_800BCE48[0] |= 5;
    return 0x4000000;
}
