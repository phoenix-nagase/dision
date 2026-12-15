/* z-ai/glm-5.3-flash, round 3 of 6: 13 word(s) differ */
#include "common.h"

extern char *D_800BCE50;
extern char *D_80112DC4;
extern char *D_800BCE60;
extern char D_8009B904[];
extern int func_8002C63C(char *, int);
extern int func_80027410(int);
extern int func_8002C82C(char *, int, int, char *);

int func_800FB948(void) {
    int r;

    *(int *)(D_800BCE50 + 0x60) = 0x72;
    r = func_80027410(func_8002C63C(D_800BCE50 + 0x60, 1));
    *(int *)(D_80112DC4 + 0x1D0) = r;
    *(int *)(D_800BCE60 + 0x44) = 1;
    func_8002C82C(D_800BCE50 + 0x60, 1, r, D_8009B904);
    return 1;
}
