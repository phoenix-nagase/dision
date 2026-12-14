#ifndef STRUCTS_H
#define STRUCTS_H

/* Structures several programs share. */

/* What the game program's 0x800BCE60 points to; the overlays read it too. */
typedef struct {
    char pad0[0x18];
    s32 f18;
    s32 f1C;
    s32 f20;
    char pad24[0x20];
    s32 f44;
    char pad48[0x924];
    s32 f96C;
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
typedef struct { char pad0[0x60]; s32 f60; } Unk800BCE50;

#endif /* STRUCTS_H */
