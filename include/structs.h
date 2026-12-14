#ifndef STRUCTS_H
#define STRUCTS_H

/* Structures several programs share. */

#include "psyq/libgte.h"

/* The part at 0x95C of what 0x800BCE60 points to. */
typedef struct {
    u8 f0;
    u8 f1;
    char pad2[0xE];
    s32 f10;
    char pad14[0x234];
    u16 f248[0x3C];
    char pad2C0[0xF0];
    u8 f3B0[0x3C];
    char pad3EC[0x104];
    s32 f4F0[0x3C];
    s32 f5E0[0x3C];
    s32 f6D0;
} Unk800BCE60_95C;

/* What the game program's 0x800BCE60 points to; the overlays read it too. */
typedef struct {
    char pad0[4];
    s32 f4;
    char pad8[0x10];
    s32 f18;
    s32 f1C;
    s32 f20;
    char pad24[0x20];
    s32 f44;
    char pad48[0x344];
    s16 f38C;
    s16 f38E;
    char pad390[4];
    s32 f394;
    char pad398[7];
    u8 f39F;
    char pad3A0[9];
    u8 f3A9;
    u8 f3AA;
    u8 f3AB;
    char pad3AC[0x5B0];
    Unk800BCE60_95C f95C;
} Unk800BCE60;

/* What the game program's 0x800BCE48 and 0x800BCE50 point to. */
typedef struct {
    s32 f0;
    s32 f4;
    char pad8[8];
    u8 f10;
    u8 f11;
    u8 f12;
    s32 f14;
} Unk800BCE48;
typedef struct {
    char pad0[0x90];
    SVECTOR f90;
    SVECTOR f98[2];
} Unk800BCE50_C;
typedef struct {
    char pad0[0xC];
    Unk800BCE50_C *fC;
    char pad10[0x50];
    s32 f60;
} Unk800BCE50;

#endif /* STRUCTS_H */
