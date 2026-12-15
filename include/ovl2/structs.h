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
/* Source of a LINE_F4 vertex set: four points, a colour and the abe flag. */
typedef struct {
    short x0, y0, x1, y1, x2, y2, x3, y3;
    u8 r, g, b, abe;
} Ovl2LineSrc4;

/* Source of a LINE_F3 vertex set: three points, a colour and the abe flag. */
typedef struct {
    short x0, y0, x1, y1, x2, y2;
    u8 r, g, b, abe;
} Ovl2LineSrc3;

/* Source of a LINE_F2 or TILE: two points (or position and size), a colour and the abe flag. */
typedef struct {
    short x0, y0, x1, y1;
    u8 r, g, b, abe;
} Ovl2PrimSrc2;

/* Source of a POLY_G3: three points, then a colour per vertex at 0x10/0x14/0x18. */
typedef struct {
    short x0, y0, x1, y1, x2, y2;
    int pad;
    u8 r0, g0, b0, abe;
    u8 r1, g1, b1, p1;
    u8 r2, g2, b2, p2;
} Ovl2PolySrcG3;

/* Source of a POLY_G4: four points, then a colour per vertex at 0x10/0x14/0x18/0x1C (abe flag in the first). */
typedef struct {
    short x0, y0, x1, y1, x2, y2, x3, y3;
    u8 r0, g0, b0, abe;
    u8 r1, g1, b1, p1;
    u8 r2, g2, b2, p2;
    u8 r3, g3, b3, p3;
} Ovl2PolySrcG4;

/* The camera block D_800BCE54 points to (ace3 has the same type in more detail). */
typedef struct {
    char pad0[4];
    int f4;
    int f8;
    int fC;
    char pad10[4];
    SVECTOR f14;
    char pad1C[8];
    short f24;
} Ovl2Cam_28;

typedef struct {
    char pad0[0x10];
    int f10;
    int f14;
    int f18[2];
    int f20[2];
    Ovl2Cam_28 *f28;
    MATRIX f2C;
    MATRIX f4C;
    char pad6C[0x250 - 0x6C];
    int *f250;
} Ovl2Cam;

/* Two-halfword-pair entry of the block D_80112E18 points to. */
typedef struct {
    short a, b, c, d;
} Unk80112E18_38;

/* The block D_80112E18 points to (a ten-step cycle over f10, two phases at f38). */
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    u8 f5;
    char pad6[2];
    int f8[2];
    int f10[10];
    Unk80112E18_38 f38[2];
    u16 f48;
    u16 f4A;
    s16 f4C;
    s16 f4E;
    char f50[0x11050 - 0x50];
    s16 f11050;
    s16 f11052;
    u16 f11054;
    s16 f11056;
} Unk80112E18;

typedef struct {
    int f0;
    int *f4;
    int *f8;
    char pad0C[0x18];
    short f24, f26, f28, f2A, f2C, f2E, f30, f32;
    int f34, f38, f3C, f40;
} Ovl2Unk800BD044;

/* The block D_800BCE60 points to (the game's context record); fields as far as typed. */
typedef struct {
    char pad0[4];
    int f4;
    int f8;
    char pad0C[0x18 - 0xC];
    int f18;
    int f1C;
    char pad20[0x44 - 0x20];
    int f44;
    int f48;
    int f4C;
    char pad50[0x128 - 0x50];
    int f128;
    int f12C;
    char pad130[0x38C - 0x130];
    short f38C;
    short f38E;
    char pad390[0x954 - 0x390];
    short f954;
    char pad956;
    u8 f957;
    char pad958[0x95E - 0x958];
    u8 f95E;
    u8 f95F;
    char pad960[0x964 - 0x960];
    int f964;
    char pad968[4];
    int f96C;
    char pad970[0x103C - 0x970];
    int f103C;
} Ovl2Ctx;

/* The block D_80112DC4 points to (graphics state: the ordering table, the frame counters). */
typedef struct {
    char pad0[0x8 - 0x0];
    int f8;
    char padC[0x1C - 0xC];
    int *f1C;
    char pad20[0x24 - 0x20];
    int *f24;
    int f28;
    char pad2C[0x30 - 0x2C];
    short f30;
    short f32;
    short f34;
    char pad36[0x4C - 0x36];
    int f4C;
    int f50;
    char pad54[0x7C - 0x54];
    u8 f7C;
    u8 f7D;
    u8 f7E;
    u8 f7F;
    int f80;
    short f84;
    short f86;
    short f88;
    short f8A;
    char pad8C[0x94 - 0x8C];
    int f94;
    int f98;
    char pad9C[0xA0 - 0x9C];
    int fA0;
    int fA4;
    int fA8;
    char padAC[0xB8 - 0xAC];
    int fB8;
    char padBC[0xC0 - 0xBC];
    int fC0;
    int fC4;
    char padC8[0xD0 - 0xC8];
    int fD0;
    int fD4;
    short fD8;
    short fDA;
    short fDC;
    short fDE;
    int fE0;
    int fE4;
    char padE8[0xF4 - 0xE8];
    int fF4;
    char padF8[0x108 - 0xF8];
    int f108;
    char pad10C[0x118 - 0x10C];
    int f118;
    int f11C;
    char pad120[0x130 - 0x120];
    int f130;
    int f134;
    int f138;
    int f13C;
    int f140;
    int f144;
    int f148;
    char pad14C[0x1B0 - 0x14C];
    u8 f1B0;
    u8 f1B1;
    u8 f1B2;
    char pad1B3;
    u16 f1B4;
    short f1B6;
    int f1B8;
    char pad1BC[0x1C4 - 0x1BC];
    short f1C4;
    short f1C6;
    int f1C8;
    int f1CC;
    int f1D0;
    int *f1D4;
    int *f1D8;
    int *f1DC;
    short f1E0[1];
    char pad1E2[0x270 - 0x1E2];
    int f270;
    int f274;
    int f278[1];
} Ovl2Gs;

/* The record D_80112E10 points to (menu state: mode and step halfwords, flags at 0x10, a 0x18-byte block copy at 0x124). */
typedef struct {
    short f0;
    short f2;
    int f4;
    int f8;
    int fC;
    int f10;
    char pad14[0x120 - 0x14];
    int f120;
    int f124[6];
} Ovl2Menu;

/* Record D_80112E14 points to (read as three halfwords at 6, 8 and 0xA). */
typedef struct {
    char pad0[6];
    u16 f6;
    s16 f8;
    s16 fA;
} Ovl2Unk80112E14;

/* The record D_80112E0C points to (sound/BGM request state: flags, current and requested index, table at 0x1018). */
typedef struct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    char pad18[0x1018 - 0x18];
    int f1018;
} Ovl2Snd;

/* Entry of the table D_800BCE5C points to (flag byte at 5, halfword at 6). */
typedef struct {
    int f0;
    char pad4;
    u8 f5;
    u16 f6;
} Ovl2Ent;

/* Record D_80112DD0 points to (a menu list: index bytes at 2 and 3, a count byte at 4, the primitive buffer at 0x200, a byte table at 0x204, counts at 0x254). */
typedef struct {
    u8 f0, f1, f2, f3, f4;
    char pad5[0x200 - 5];
    char *f200;
    u8 f204[0x50];
    int f254;
    int f258;
    int f25C;
} Ovl2Dd0;

/* Record the pointer at D_80112DC0 + 0x5C points to (per-object flag bytes). */
typedef struct {
    u8 f0, f1, f2, f3, f4, f5;
    char pad6[0x32 - 6];
    u8 f32, f33, f34;
    u8 f35[4];
    u8 f39[4];
} Ovl2Dc0_Rec;

/* Block D_80112DC0 points to. */
typedef struct {
    char pad0[0x5C];
    Ovl2Dc0_Rec *f5C;
} Ovl2Dc0;

/* Record D_80112DB8 points to (a page selector: two index bytes at 2 and 3, a byte table at 4, a count at 0xB8). */
typedef struct {
    u8 f0, f1, f2, f3;
    u8 f4[0xB4];
    int fB8;
} Ovl2Db8;

/* Entry of the 8-byte table D_80109E28 (the icon index is at 5). */
typedef struct {
    u8 f0, f1, f2, f3, f4, f5, f6, f7;
} Ovl2Tab9E28;

/* Source rectangle of a textured quad: texture page position, then size. */
typedef struct {
    short x, y;
    u16 w, h;
} Ovl2TexRect;

#endif /* OVL2_STRUCTS_H */
