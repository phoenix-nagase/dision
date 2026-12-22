#include "common.h"
#include "psyq/libapi.h"
#include "psyq/string.h"

typedef int (*FirstHandler)(int *, char *, struct DIRENTRY *);

/* BIOS device table entries are 0x50 bytes with the firstfile handler at 0x34. */
typedef struct {
    char *name;
    int fields[12];
    FirstHandler first;
    int rest[6];
} Device;

extern FirstHandler D_800CBF88;
extern char D_800CBF90[];
extern struct DIRENTRY *firstfile2(char *, struct DIRENTRY *);
int func_800AF794(int *, char *, struct DIRENTRY *);

static __inline__ int saveFirst(void)
{
    Device *base = *(Device **)0x150;
    Device *dev = base;
    unsigned count = *(unsigned *)0x154 / sizeof(Device);

    for (; dev < base + count; dev++) {
        if (dev->name && strcmp(dev->name, D_800CBF90) == 0) {
            D_800CBF88 = dev->first;
            return 1;
        }
    }
    return 0;
}

struct DIRENTRY *firstfile(char *name, struct DIRENTRY *dir)
{
    char *s = name;
    char *d = D_800CBF90;

    while ((signed char)*s > ':')
        *d++ = *s++;
    *d = 0;

    if (!saveFirst())
        return 0;

    /* Install the hook for the first directory lookup only. */
    {
        Device *base = *(Device **)0x150;
        Device *dev = base;
        unsigned count = *(unsigned *)0x154 / sizeof(Device);

        for (; dev < base + count; dev++) {
            if (dev->name && strcmp(dev->name, D_800CBF90) == 0) {
                dev->first = func_800AF794;
                break;
            }
        }
    }
    return firstfile2(name, dir);
}

static __inline__ int restoreFirst(FirstHandler handler)
{
    Device *base = *(Device **)0x150;
    Device *dev = base;
    unsigned count = *(unsigned *)0x154 / sizeof(Device);

    for (; dev < base + count; dev++) {
        if (dev->name && strcmp(dev->name, D_800CBF90) == 0) {
            dev->first = handler;
            return 1;
        }
    }
    return 0;
}

int func_800AF794(int *file, char *name, struct DIRENTRY *dir)
{
    if (!*file)
        *file = 1;
    restoreFirst(D_800CBF88);
    return D_800CBF88(file, name, dir);
}
