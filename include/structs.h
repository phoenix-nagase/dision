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
} Unk800BCE60;

#endif /* STRUCTS_H */
