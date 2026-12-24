/* claude-sonnet-5-5, round 1 of 4: size differs: retail 728, built 720 (157 word(s) differ word by word) */
#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

extern int D_800B6578;
extern int D_800B6270;
extern int D_800B6264;
extern char D_800C7F00[];
extern char cdPathLevelError[];
extern char cdDirectoryMissing[];
extern char cdSearchDiscError[];
extern char cdSearchTrace[];
extern char cdSearchFound[];
extern char cdSearchNotFound[];
extern int func_800A4F20(void);
extern int func_800A51E4(int, char *);
extern int func_800A5288(int);
extern int func_800A4F00(char *, char *);

CdlFILE *CdSearchFile(CdlFILE *fp, char *name)
{
    char buf[16];
    char *p;
    char *s;
    int level;
    int dir;
    int i;
    CdlFILE *ent;
    char *e;

    if (D_800B6578 != D_800B6270) {
        if (func_800A4F20() == 0)
            return 0;
        D_800B6578 = D_800B6270;
    }
    if (*name != '\\')
        return 0;
    buf[0] = 0;
    dir = 1;
    s = name;
    p = buf;
    level = 0;
    do {
        if (*s != '\\') {
            while (*s != 0) {
                *p = *s;
                s++;
                p++;
                if (*s == '\\')
                    break;
            }
        }
        if (*s == 0)
            break;
        s++;
        *p = 0;
        dir = func_800A51E4(dir, buf);
        if (dir == -1)
            break;
        level++;
    } while (level < 8);
    if (level >= 8) {
        if (D_800B6264 > 0) {
            printf(cdPathLevelError, name, level);
            return 0;
        }
        return 0;
    }
    if (buf[0] == 0) {
        if (D_800B6264 > 0)
            printf(cdDirectoryMissing, name);
        return 0;
    }
    *p = 0;
    if (func_800A5288(0) == 0) {
        if (D_800B6264 > 0)
            printf(cdSearchDiscError);
        return 0;
    }
    if (D_800B6264 >= 2)
        printf(cdSearchTrace, buf);
    e = D_800C7F00 - 8;
    for (i = 0, level = 0; level < 64; level++, i += 0x18, e += 0x18) {
        if (D_800C7F00[i] == 0)
            break;
        if (func_800A4F00(D_800C7F00 + i, buf)) {
            if (D_800B6264 >= 2)
                printf(cdSearchFound, buf);
            *fp = *(CdlFILE *)e;
            return (CdlFILE *)e;
        }
    }
    if (D_800B6264 > 0)
        printf(cdSearchNotFound, buf);
    return 0;
}
