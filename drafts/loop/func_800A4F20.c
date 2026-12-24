/* claude-sonnet-5-5, round 4 of 7: size differs: retail 708, built 704 (170 word(s) differ word by word) */
#include "common.h"
#include "psyq/string.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

extern char D_800C9AF8[];
extern int D_800B6264;
extern int D_800B6574;
extern char cdDescriptorReadError[];
extern char cdVolumeSignature[];
extern char cdDescriptorFormatError[];
extern char cdPathTableReadError[];
extern char cdDirectorySearchTrace[];
extern char cdDirectoryEntryFormat[];
extern char cdDirectoryCountFormat[];
extern int D_800C84F8[];
extern int D_800C84FC[];
extern int D_800C8500[];
extern int func_800A5524(int, int, char *);
extern int printf(const char *, ...);
extern int strncmp(const char *, const char *, int);

struct U { char b[4]; };

int func_800A4F20(void)
{
    int pt;
    int r;
    int n;
    int m;
    unsigned char *p;
    unsigned char *end;
    int off;
    char *name;
    char *buf = D_800C9AF8;

    r = func_800A5524(1, 16, buf);
    if (r != 1) {
        if (D_800B6264 > 0)
            printf(cdDescriptorReadError);
        return 0;
    }
    if (strncmp(buf + 1, cdVolumeSignature, 5) != 0) {
        if (D_800B6264 > 0)
            printf(cdDescriptorFormatError);
        return 0;
    }
    *(struct U *)&pt = *(struct U *)(buf + 0x8C);
    if (func_800A5524(1, pt, buf) != r) {
        if (D_800B6264 > 0)
            printf(cdPathTableReadError, pt);
        return 0;
    }
    p = (unsigned char *)buf;
    if (D_800B6264 >= 2)
        printf(cdDirectorySearchTrace);
    end = p + 0x800;
    n = 0;
    while (p < end) {
        if (*p == 0)
            break;
        off = n * 12;
        *(struct U *)((char *)D_800C8500 + off) = *(struct U *)(p + 2);
        m = n + 1;
        name = (char *)D_800C8500 + off + 4;
        D_800C84F8[n * 3] = m;
        D_800C84FC[n * 3] = p[6];
        memcpy(name, p + 8, *p);
        name[*p] = 0;
        p += *p + 8 + (*p & 1);
        if (D_800B6264 >= 2)
            printf(cdDirectoryEntryFormat, D_800C8500[n * 3], D_800C84F8[n * 3], D_800C84FC[n * 3], name);
        n = m;
        if (n >= 128)
            goto done;
    }
    if (n < 128)
        D_800C84FC[n * 3] = 0;
done:
    D_800B6574 = 0;
    if (D_800B6264 >= 2)
        printf(cdDirectoryCountFormat, n);
    return 1;
}
