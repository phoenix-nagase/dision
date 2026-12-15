/* z-ai/glm-5.3-flash, round 6 of 7: 11 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct { char c[4]; } S4;

extern char D_8001038C[];
extern int printf(char *, ...);
extern void *CdSearchFile(void *file, char *name);

int func_8002ACD4(char **names, int count, S4 *out, int *sizes)
{
    char file[20];
    int *sz;
    S4 *o;
    int i;
    char **p;

    o = out;
    sz = sizes;
    i = 0;
    if (count > 0) {
        p = names;
        do {
            if (CdSearchFile(file, *p) == 0) {
                printf(D_8001038C, *p);
                return -1;
            }
            i++;
            p++;
            *o = *(S4 *)file;
            o++;
            *sz = *(int *)(file + 4);
            sz++;
        } while (i < count);
    }
    return 1;
}
