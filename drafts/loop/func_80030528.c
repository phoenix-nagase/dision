/* claude-sonnet-5-5, round 2 of 5: 79 word(s) differ */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

typedef struct { short a; unsigned short b, c, d; int x, y, z, w; } R;
typedef struct { int x, y, z, w; short a, b, c; } V16;
extern char D_800C6620[];
extern int D_800C6610;
extern char D_800C6630[];
extern void func_8002F770(void *, void *);
extern void func_8002F6E4(int, int);
extern void func_8002F9AC(void *);

int func_80030528(int *p)
{
    V16 v;
    int vec[3];
    int arr[4];
    int ord[4];
    int i;
    R *q;
    R *s;
    R *base = (R *)(p + 6);
    int idx;
    char *e;

    v.x = p[3] << 12;
    v.y = p[4] << 12;
    v.z = p[5] << 12;
    v.a = ((unsigned short *)p)[2];
    v.b = ((unsigned short *)p)[3];
    v.c = ((unsigned short *)p)[4];
    func_80083DFC(&v, D_800C6620);
    *(V16 *)D_800C6620 = v;
    i = 0;
    q = base;
    if (D_800C6610 > 0) {
        do {
            arr[i] = q->a;
            q++;
            i++;
        } while (i < D_800C6610);
    }
    func_8002F770(arr, ord);
    i = 0;
    q = base;
    if (D_800C6610 > 0) {
        do {
            idx = ord[i];
            e = D_800C6630 + idx * 28;
            *(int *)(e + 12) = q->x << 12;
            *(int *)(e + 16) = q->y << 12;
            *(int *)(e + 20) = q->z << 12;
            i++;
            func_8002F6E4(idx, q->w);
            *(unsigned short *)(e + 28) = q->b;
            *(unsigned short *)(e + 30) = q->c;
            *(unsigned short *)(e + 32) = q->d;
            q++;
        } while (i < D_800C6610);
    }
    func_8002F9AC(&v);
    s = base + 4;
    while (s->a != -1) {
        vec[0] = s->x << 12;
        vec[1] = s->y << 12;
        vec[2] = s->z << 12;
        func_8002F3C0(s->a, vec, 4);
    }
    return 0;
}
