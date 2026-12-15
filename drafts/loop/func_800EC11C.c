/* claude-sonnet-5-5, round 3 of 6: size differs: retail 548, built 532 (106 word(s) differ word by word) */
#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
#include "psyq/libgpu.h"

extern char D_800CCE9C[];
extern char D_800CCEB8[];
extern char *D_80112DFC;
extern int func_800ADEF8(char *);
extern int func_800ADD88(char *, char *);

struct PathBuf {
    int w[6];
    short h;
    char c;
};

void func_800EC11C(int x)
{
    int a[2];
    int b[3];
    int c[3];
    struct PathBuf pb;
    char *path = (char *)&pb;
    int h;
    int n;

    a[0] = 0x10;
    a[1] = 9;
    c[0] = 0x20C;
    ((short *)c)[2] = 0x300;
    ((short *)c)[3] = 5;
    ((short *)c)[4] = 0x100;
    ((short *)c)[5] = 1;
    b[0] = 0x4C;
    ((short *)b)[2] = 0x380;
    ((short *)b)[3] = 0x100;
    ((short *)b)[4] = 4;
    ((short *)b)[5] = 8;
    pb = *(struct PathBuf *)D_800CCE9C;
    n = func_800ADEF8(path);
    path[n] = x / 1000 + '0';
    path[n + 1] = x / 100 % 10 + '0';
    path[n + 2] = x / 10 % 10 + '0';
    path[n + 3] = x % 10 + '0';
    path[n + 4] = 0;
    func_800ADD88(path, D_800CCEB8);
    h = func_800AF3D8(path, 0x202);
    func_800AF408(h, a, 8);
    func_800AF408(h, c, 0xC);
    func_800AF408(h, *(char **)(D_80112DFC + 0x1AC) + 4, 0x200);
    func_800AF408(h, b, 0xC);
    func_800AF408(h, *(void **)(*(char **)(D_80112DFC + 0x1AC) + x * 4 + 0x204), 0x40);
    func_800AF418(h);
}
