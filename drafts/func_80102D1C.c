#include "common.h"
#include "ovl2/structs.h"
#include "ovl2/variables.h"
#include "ovl2/functions.h"

typedef struct {
    char pad0[0x1274];
    s16 f1274, f1276;
    u8 f1278, f1279;
    char pad127A[2];
    s16 f127C, f127E;
    u8 f1280, f1281;
    char pad1282[2];
    s16 f1284, f1286;
    u8 f1288, f1289;
    char pad128A[2];
    s16 f128C, f128E;
    u8 f1290, f1291;
} Unk80112DC4_38;

extern char *D_80112DAC;

void func_80102D1C(void)
{
    int i;
    Unk80112DC4_38 *e;

    *(int *)(D_80112DAC + 0x8C) = *(short *)(*(char **)(D_80112DAC + 0x9C8) + 4);
    *(int *)(D_80112DAC + 0x88) = 0;
    *(short *)(D_80112DAC + 0x84) = *(unsigned short *)(*(char **)(D_80112DAC + 0x9C8) + 0xC);
    for (i = 0; i < 2; i++) {
        e = *(Unk80112DC4_38 **)((char *)D_80112DC4 + i * 4 + 0x38);
        e->f1274 = 0x20;
        e->f1276 = 0x12C;
        e->f127C = 0x120;
        e->f127E = 0x12C;
        e->f1284 = 0x20;
        e->f128C = 0x120;
        e->f1286 = *(short *)(D_80112DAC + 0x84) * 0x18 + 0x12C;
        e->f128E = *(short *)(D_80112DAC + 0x84) * 0x18 + 0x12C;
        e->f1278 = 0;
        e->f1280 = 0xFF;
        e->f1279 = *(short *)(D_80112DAC + 0x86) * 0xC;
        e->f1288 = 0;
        e->f1281 = *(short *)(D_80112DAC + 0x86) * 0xC;
        e->f1290 = 0xFF;
        e->f1289 = *(short *)(D_80112DAC + 0x86) * 0xC + (*(short *)(D_80112DAC + 0x84) * 0xC - 2);
        e->f1291 = *(short *)(D_80112DAC + 0x86) * 0xC + (*(short *)(D_80112DAC + 0x84) * 0xC - 2);
    }
}
