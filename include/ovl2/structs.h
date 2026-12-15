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
    u8 pad0[2];
    u8 f2;
    u8 f3;
    u16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s16 fC;
} Unk80112DAC_9C8;

/* A counter entry (digits drawn from f0) of the table at Unk80112DAC.f9DC. */
typedef struct {
    u16 f0;
    s16 f2, f4, f6;
    char pad8[4];
    s16 fC, fE, f10;
    char pad12[2];
    s16 f14, f16, f18;
} Ovl2Counter;

typedef struct {
    u8 pad0[0x20];
    int f20;
    int f24;
    int f28;
    u8 pad2c[0x9C8 - 0x2C];
    Unk80112DAC_9C8 *f9C8;
    char pad9CC[4];
    int f9D0;
    char pad9D4;
    u8 f9D5;
    char pad9D6[2];
    u8 f9D8;
    char pad9D9[3];
    Ovl2Counter *f9DC[3];
} Unk80112DAC;

typedef struct {
    char pad0[0x38];
    char *f38[2];
    char pad40[0x10];
    int f50;
    char pad54[0x30];
    short f84;
    short f86;
} Unk80112DC4_84;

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
    short f0;
    short f2;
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

/* Source of a POLY_G3: three points, then a colour per vertex at 0x10/0x14/0x18. */
typedef struct {
    short x0, y0, x1, y1, x2, y2;
    int pad;
    u8 r0, g0, b0, abe;
    u8 r1, g1, b1, p1;
    u8 r2, g2, b2, p2;
} Ovl2PolySrcG3;

/* The camera block D_800BCE54 points to (ace3 has the same type in more detail). */
typedef struct {
    char pad0[4];
    int f4;
    int f8;
    int fC;
    char pad10[4];
    SVECTOR f14;
    char pad1C[4];
    short f20;
    short f22;
    short f24;
    char pad26[0xC4 - 0x26];
    int fC4;
} Ovl2Cam_28;

/* A 12-byte GPU packet (DR_MODE-sized): the ordering-table link word, then two words. */
typedef struct {
    unsigned tag;
    unsigned code[2];
} Ovl2Tag12;

typedef struct {
    char pad0[0x10];
    unsigned *f10;
    Ovl2Tag12 *f14;
    char pad18[0x10];
    Ovl2Cam_28 *f28;
    MATRIX f2C;
    MATRIX f4C;
} Ovl2Cam;

/* Two-halfword-pair entry of the block D_80112E18 points to. */
typedef struct {
    short a, b, c, d;
} Unk80112E18_38;

/* The block D_80112E18 points to (a ten-step cycle over f10, two phases at f38). */
typedef struct {
    char pad0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 f4;
    char pad5[0xB];
    int f10[10];
    Unk80112E18_38 f38[2];
    u16 f48;
    u16 f4A;
    u16 f4C;
} Unk80112E18;

typedef struct {
    int f0;
    int *f4;
    int *f8;
    char pad0C[0x18];
    short f24, f26, f28, f2A, f2C, f2E, f30, f32;
    int f34, f38, f3C, f40;
} Ovl2Unk800BD044;

/* A 12-byte entry of D_80111A54: two counts, then two lists of indices into D_800BCE60. */
typedef struct {
    unsigned char f0, f1, f2, f3;
    unsigned char f4[4];
    unsigned char f8[4];
} Unk80111A54;
/* What the entries of the pointer table D_800BCE5C point to (ace3's Unk800BCE4C, head only). */
typedef struct {
    s32 f0;
    u8 f4;
    u8 f5;
    u16 f6;
    VECTOR f8;
    SVECTOR f18;
} Ovl2Obj;

/* The first word after a primitive's tag word: colour and GPU command. */
typedef struct {
    u8 pad0[3];
    u8 len;
    u8 r, g, b, code;
} Ovl2PrimHead;

/* A sprite primitive as the menus build them (a SPRT, 0x14 bytes). */
typedef struct {
    Ovl2PrimHead hd;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} Ovl2Sprt;

/* The tpage word of the textured quads at Unk80112DC4_84.f38[]. */
typedef struct {
    char pad0[0xB9A];
    u16 fB9A;
    char padB9C[6];
    u16 fBA2;
} Ovl2QuadTail;

#endif /* OVL2_STRUCTS_H */
