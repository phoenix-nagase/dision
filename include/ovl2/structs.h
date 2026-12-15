#ifndef OVL2_STRUCTS_H
#define OVL2_STRUCTS_H

/* Structures of overlay 2 (ACE.BPB entry 2) only;
   shared ones are in include/structs.h. */

#include "../structs.h"

typedef struct { char pad[0xC]; short f; } Unk80112DDC;

typedef struct {
    char pad_[0x14];
    void *f14;
} Unk80112DB0;

typedef struct {
    short unk0;
    unsigned short unk2;
    unsigned short unk4;
    unsigned short unk6;
    unsigned short unk8;
    unsigned short unkA;
    unsigned short unkC;
    unsigned short unkE;
} Unk80112DB0_14;

typedef struct {
    u8 pad0[6];
    s16 f6;
    u8 pad8[2];
    s16 fA;
} Unk80112DAC_9C8;

typedef struct {
    u8 pad0[0x20];
    int f20;
    int f24;
    int f28;
    u8 pad2c[0x9C8 - 0x2C];
    Unk80112DAC_9C8 *f9C8;
} Unk80112DAC;

typedef struct { char pad[0x84]; short f84; short f86; } Unk80112DC4_84;

typedef struct { char pad[0xE0]; int fE0; } Unk80112DDC_E0;

typedef struct {
    short f0;
    short f2;
    short f4;
    unsigned short f6;
    unsigned short f8;
    short fA;
} Unk80112DC4_16C;

typedef struct {
    char pad0[0x54];
    unsigned short f54[2];
    unsigned short f58[2];
    char f5C[2][15][0x14];
} Unk80112DF0;
/* 0x18-byte record the command stream at Unk80112DB0.f14 steps over. */
typedef struct {
    s16 f0, f2;
    u16 f4, f6;
    s16 f8;
    u16 fA, fC, fE;
    s16 f10;
    s16 pad12;
    u8 f14, f15, f16, f17;
} Unk80112DB0_R18;

typedef struct {
    char pad0[0x2C];
    MATRIX m2C;
    MATRIX m4C;
    char pad6C[0x88 - 0x6C];
    int f88, f8C;
    VECTOR v90;
    VECTOR vA0;
} Unk801016A4_0;

typedef struct { char padD8[0xD8]; VECTOR vD8; } Unk801016A4_1;

typedef struct {
    int f0;
    short f4;
    short f6;
} Unk80112C08;

typedef struct {
    u8 f0, f1;
    u16 f2;
    u8 f4, f5;
    s16 f6;
    int f8;
    int fC;
} Unk801073B0_R;

#endif /* OVL2_STRUCTS_H */
