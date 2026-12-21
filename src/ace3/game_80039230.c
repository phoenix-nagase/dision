#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

/* Opcode zero terminates the list before dispatch. */
void *(*movieCommandHandlers[9])(void *) = {
    func_800393B0, func_80038E98, func_80039028,
    readSlotPose, func_8003916C, func_80039230,
    func_80039380, readCameraCommand, func_80039388,
};

s16 movieStreamIds[96] = {
    0x1847, 0x1848, 0x1849, 0x1849, 0x184A, 0x184B, 0x184C, 0x184E,
    0x184F, 0x1850, 0x1851, 0x1852, 0x1853, 0x1853, 0x1854, 0x1855,
    0x1856, 0x1857, 0x1858, 0x1859, 0x185A, 0x185B, 0x185C, 0x185D,
    0x185E, 0x185E, 0x185F, 0x1860, 0x1861, 0x1862, 0x1863, 0x1864,
    0x1864, 0x1864, 0x1865, 0x1866, 0x1867, 0x1868, 0x1869, 0x186A,
    0x186B, 0x186C, 0x186D, 0x186D, 0x186E, 0x186F, 0x1870, 0x1871,
    0x1872, 0x1872, 0x1872, 0x1873, 0x1874, 0x1875, 0x1876, 0x1877,
    0x1878, 0x1879, 0x187A, 0x187A, 0x187B, 0x187C, 0x187D, 0x187D,
    0x187E, 0x187F, 0x1880, 0x1881, 0x1882, 0x1883, 0x1883, 0x1884,
    0x1885, 0x1886, 0x1887, 0x1889, 0x188A, 0x188B, 0x188C, 0x188D,
    0x188E, 0x188F, 0x188F, 0x188F, 0x1890, 0x1891, 0x1892, 0x1893,
    0x1896, 0x1897, 0x1898, 0x1899, 0x1894, 0x1895, 0x184D, 0x1888,
};

u8 movieSlotIndices[96] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 0, 0, 0,
    1, 0, 1, 0, 0, 0, 1, 2, 3, 0, 0, 1, 2, 0, 0, 1,
    0, 1, 0, 1, 2, 0, 1, 0, 1, 2, 0, 1, 0, 1, 0, 1,
    2, 0, 0, 0, 1, 2, 0, 1, 2, 3, 0, 1, 0, 1, 0, 0,
    0, 1, 0, 1, 0, 1, 2, 0, 0, 1, 2, 0, 0, 1, 2, 0,
    1, 0, 0, 0, 0, 1, 2, 0, 0, 0, 1, 0, 0, 1, 1, 3,
};

volatile int D_800BCF78;

extern void func_8009351C(Unk8009351C *, int);
extern void func_80093484(Unk8009351C *, int);
extern void func_800935AC(Unk80093324 *, int, int);
extern void func_80092B80(void *);
extern void func_80092D90(Unk80093324 *);
extern void func_80093040(Unk8009351C *);
extern void func_8009319C(Unk80093324 *);
extern void func_80093324(Unk80093324 *, int);
extern void func_800937D8(Unk80093324 *, int);

void *func_80039230(void *command)
{
    char *p = command;
    unsigned op;

    op = *(unsigned *)p >> 8;
    op &= 0x1F;

    switch (op) {
    case 0: case 1: case 2: case 3: case 4: case 5:
        func_8009351C((Unk8009351C *)p, op);
        break;
    case 8: case 9:
        func_80093484((Unk8009351C *)p, op - 8);
        break;
    case 10:
        func_800935AC((Unk80093324 *)p, *(short *)(p + 8), 0);
        break;
    case 11:
        func_800935AC((Unk80093324 *)p, *(short *)(p + 8), 1);
        break;
    case 12:
        func_800935AC((Unk80093324 *)p, *(short *)(p + 8), 2);
        break;
    case 13: case 17:
        func_80092B80(p);
        break;
    case 14: case 18: case 19:
        func_80092D90((Unk80093324 *)p);
        break;
    case 15:
        func_80093040((Unk8009351C *)p);
        break;
    case 20:
        func_8009319C((Unk80093324 *)p);
        break;
    case 21:
        func_80093324((Unk80093324 *)p, 0);
        break;
    case 22:
        func_80093324((Unk80093324 *)p, 1);
        break;
    case 23:
        func_80093324((Unk80093324 *)p, 2);
        break;
    case 31:
        func_800937D8((Unk80093324 *)p, 4);
        break;
    default:
        break;
    }
    return p + 0x18;
}

void *func_80039380(void *arg0)
{
    return (u8 *)arg0 + 4;
}

void *func_80039388(void *arg) {
    void *s0;

    s0 = arg;
    func_80093944(s0);
    return (u8 *)s0 + 0x20;
}

void *func_800393B0(void *p)
{
    return (u32 *)p + 1;
}

void *func_800393B8(void *a)
{
    int v;

    while ((v = *(int *)a & 0x7F) != 0) {
        a = movieCommandHandlers[v](a);
    }
    return a;
}

void func_80039420(s32 result)
{
    D_800BCF78 = 1;
}

Unk800BCE54 *D_800BCE54;
Unk800BCE60 *D_800BCE60;
u32 D_800BCF60;
int D_800BCF64, D_800BCF6C, D_800BCF70;
union { int value; u16 low; } D_800BCF68;
unsigned short D_800BCF74;
extern void func_800798EC(void);
extern int func_800304F4(void);
extern void func_800849EC(void);
extern void func_8007DA1C(void);

void func_80039430(void) {
    int idx;
    int **tbl;
    void *p;
    int h;
    int k;

    D_800BCF60 = 0x80201000;
    tbl = (int **)D_800BCE54->f26C;
    D_800BCF68.value = *tbl[movieSlotIndices[*(int *)((char *)D_800BCE60 + 0x1038)]] - 1;
    D_800BCF74 = D_800BCF68.low;
    D_800BCF70 = 0;
    func_800798EC();
    D_800BCE54->f0 |= 1;
    *(int *)D_800BCE60 |= 0x10000000;
    func_8002C6A8(0, 0);
    p = func_80027410(0x48C0);
    k = *(int *)((char *)D_800BCE60 + 0x1038);
    D_800BCF78 = 0;
    func_8002C928(movieStreamIds[k],
                  (int)p, 0x48C0, 0x3000, func_80039420);
    func_800304F4();
    func_800849EC();
    func_8007DA1C();
    resetParticlePools();
    func_8002CC44(1, 0, 0);
    h = *(short *)((char *)D_800BCE60 + 0x3AC);
    D_800BCF6C = 0;
    if (h != 0) {
        idx = *(int *)((char *)D_800BCE60 + 0x1038);
        switch (idx) {
        case 5: case 15: case 19: case 21: case 37: case 39: case 40:
        case 46: case 54: case 60: case 72: case 75: case 76: case 84:
        case 88: case 89: case 90: case 92: case 93:
            func_80032F18(0x40, D_800BCE54->f8);
            D_800BCF64 = 5;
            return;
        }
    }
    func_80032F18(0x20, D_800BCE54->f8);
    D_800BCF64 = 0;
}

extern void func_80038E48(void);
extern void func_80038E58(void);
extern void func_80038D1C(int);

void func_800395D4(void)
{
    u8 idx;
    u32 *base;
    u8 *p;
    int flag;

    func_8002C6A8(0, 0);
    idx = movieSlotIndices[*(s32 *)((u8 *)D_800BCE60 + 0x1038)];
    base = D_800BCE54->f26C;
    D_800BCF60 = base[idx] + 4;
    func_80038E48();
    func_80038E58();
    func_800393B8((void *)D_800BCF60);
    func_8002CC44(0xFF, 0, 0);
    func_80030750();
    p = (u8 *)D_800BCE60;
    *(u32 *)p &= 0xEFFFFFFF;
    switch (*(s32 *)(p + 0x1038)) {
    case 2:
    case 4:
    case 0x14:
    case 0x1E:
    case 0x44:
    case 0x55:
        flag = 1;
        break;
    default:
        flag = 0;
        break;
    }
    func_80038D1C(flag);
}

INCLUDE_ASM("asm/jpn1/ace3/nonmatchings/game_80039230", func_800396E8);
