/* z-ai/glm-5.3-flash, round 3 of 6: size differs: retail 252, built 268 (65 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern char **D_800BCE54;
extern char *D_800BCF50;

void func_80038B2C(void)
{
    char *p;
    int i;

    p = D_800BCE54[0x98];
    D_800BCF50 = p;
    if (*(int *)p == 3) {
        i = rand() % 3;
        D_800BCF50 = D_800BCF50 + *(int *)(D_800BCF50 + 4 + i * 4);
    }
    func_8004D1AC();
    func_80053E08();
    func_80053BAC();
    func_8002CBCC();
    func_80056198();
    func_8004CE9C();
    func_8005B648();
    func_8004856C();
    func_80038A6C();
    func_80038AD4();
    func_80045FF0();
    func_80038AF4(D_800BCE54[10]);
    func_80048BDC();
    func_80051824();
}
