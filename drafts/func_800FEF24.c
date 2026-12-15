#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

extern unsigned char D_80112750[];
extern int *D_8011278C;

int func_800FEF24(void)
{
    int a0;
    int v;
    int *s;
    unsigned char t;

    a0 = func_8002B504();
    if (a0 == 0) {
        D_8011278C[0] = 1;
        return 0;
    }
    s = D_8011278C;
    t = D_80112750[s[2]];
    if (t == 3 || a0 == 3) {
        s[0] = 0;
        return 2;
    }
    if (a0 == 4 || a0 == -1) {
        if (t == 1) {
            v = 4;
            if (s[1] == 0)
                v = 2;
            s[0] = v;
        }
        s = D_8011278C;
        if (D_80112750[s[2]] == 2) {
            v = 5;
            if (s[1] == 0)
                v = 3;
            s[0] = v;
        }
        goto L26;
    }
    if (a0 == 1) {
        if (t != a0) {
            if (s[1] == 0)
                s[0] = 3;
            else
                s[0] = 5;
            goto L26;
        }
        goto L22;
    }
    if (a0 == 2) {
        if (t == a0) {
L22:
            s[0] = 6;
            return 2;
        }
        if (s[1] == 0)
            s[0] = a0;
        else
            s[0] = 4;
L26:
        func_8002B428();
        return 1;
    }
    return 0;
}
