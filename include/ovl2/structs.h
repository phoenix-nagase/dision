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

#endif /* OVL2_STRUCTS_H */
