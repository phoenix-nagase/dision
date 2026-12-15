/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 144, built 140 (33 word(s) differ word by word) */
#include "common.h"

extern void *D_800BCE50;
extern void *D_80112DC4;
extern void *D_800BCE60;
extern char D_8009B904[];
int func_8002C63C();
int func_80027410();
void func_8002C82C();

void func_800CE75C(void) {
    int r;

    *(int *)((int *)D_800BCE50 + 0x18) =
        func_8002C63C((int *)D_800BCE50 + 0x18, 1);
    r = func_80027410();
    *(int *)((int *)D_80112DC4 + 0x42) = r;
    *(int *)((int *)D_800BCE60 + 0x11) = 1;
    func_8002C82C((int *)D_800BCE50 + 0x18, 1, r, D_8009B904);
    (*(unsigned short *)((char *)D_80112DC4 + 0x1C6)) += 1;
}
