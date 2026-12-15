extern char D_80112DF0[];#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"
int func_800E267C(int a)
{
    char *p = *(char **)&D_80112DF0;
    short *s = (short *)p;

    if (p[a + 0x348] == 0) {
        if (s[a + 0x16] != 2)
            return 0;
        return 6;
    }
    switch (s[a + 0x16]) {
    case 0:
    case 3:
        p = *(char **)&D_80112DF0;
        s = (short *)p;
        switch (s[a + 0x18]) {
        case 0:
            if (p[a + 0x34A] == 1)
                return 5;
            if (p[a + 0x34A] == 0)
                return 4;
            return 1;
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
        }
        return -1;
    case 1:
        return 1;
    case 2:
        return 2;
    }
    return -1;
}
