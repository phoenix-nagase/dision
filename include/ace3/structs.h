#ifndef ACE3_STRUCTS_H
#define ACE3_STRUCTS_H

/* Structures of the game program (ACE3.BIN in jpn1) only;
   shared ones are in include/structs.h. */

#include "../psyq/libgpu.h"
#include "../structs.h"

typedef struct { char pad0[0xE20]; s32 fE20; } Unk800BCB98;

typedef struct { u8 f0; u8 f1; s16 f2; s32 f4; } Unk800BCFD8;

typedef struct {
    char pad0[0x160];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    char pad170[4];
    s32 f174;
    char pad178[4];
    u32 f17C;
    u32 f180;
} Unk800BCBBC;

typedef struct {
    s32 f0;
    char pad4[0x14];
    u32 f18;
    char pad1C[0x24];
    s32 f40;
} Unk800BCBAC;

typedef struct { char pad0[8]; s32 f8; } Unk800BCBE0;

typedef struct { char pad0[8]; s32 f8; } Unk800BCD8C;

typedef struct { char pad0[0x1548]; s32 f1548; } Unk800BD080;

/* What the entries of the pointer tables at 0x800BCE4C and 0x800BCE5C point to. */
typedef struct {
    s32 f0;
    u8 f4;
    u8 f5;
    u16 f6;
    VECTOR f8;
    SVECTOR f18;
    VECTOR f20;
    SVECTOR f30;
    char f38[0x10];
    s16 f48;
    char pad4A[4];
    s16 f4E;
    char pad50[4];
    s32 f54;
} Unk800BCE4C;

typedef struct { VECTOR f0; SVECTOR f10; char pad18[0x20]; } Unk800B3B94;

typedef struct { char pad[0x14]; } Unk800B3E6C;

typedef struct { char pad[0x10]; } Unk800B3EBC;

typedef struct { u8 f0; u8 f1; u16 f2; u8 f4; u8 f5; u8 f6; u8 f7; void *f8; s32 fC; } Unk80067380;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    char pad10[4];
    s16 f14;
    s16 f16;
    s16 f18;
    char pad1A[2];
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
    s16 f24;
    char pad26[2];
    s16 f28;
    s16 f2A;
    s16 f2C;
    s16 f2E;
    s16 f30;
    char pad32[2];
    void *f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    char pad44[4];
    s16 f48;
    s16 f4A;
    s16 f4C;
    char pad4E[2];
    s32 f50;
    char pad54[0x60];
    s16 fB4;
    s16 fB6;
    s16 fB8;
    char padBA[2];
    s32 fBC;
    s32 fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s16 fD4;
    s16 fD6;
    s16 fD8;
    char padDA[2];
    s32 fDC;
    s32 fE0;
    s32 fE4;
    char padE8[4];
    s32 fEC;
    s32 fF0;
    char padF4[0x18];
    s32 f10C;
    s32 f110;
    s32 f114;
    char pad118[4];
    s16 f11C;
    s16 f11E;
    s16 f120;
    char pad122[2];
    s32 f124;
    s32 f128;
    s32 f12C;
    char pad130[4];
    s32 f134;
    s32 f138;
    s32 f13C;
    char pad140[4];
    s16 f144;
    s16 f146;
    s16 f148;
    char pad14A[2];
    s32 f14C;
    s32 f150;
    s32 f154;
    char pad158[4];
    s16 f15C;
    s16 f15E;
} Unk800BCE54_28;

typedef struct {
    char pad0[2];
    s16 f2;
    s32 f4;
    s32 f8;
    char padC[4];
    s16 f10;
    char pad12[2];
    s32 f14;
    s32 f18;
    s32 f1C;
    s16 f20;
    s16 f22;
    s32 f24;
    s32 f28;
    char pad2C[0x12];
    s16 f3E;
} Unk800BCE54_244_0;

typedef struct {
    Unk800BCE54_244_0 *f0;
    s32 f4;
    s32 f8;
} Unk800BCE54_244;

typedef struct {
    char pad0[4];
    s32 *f4;
} Unk800BCE54_258;

typedef struct {
    char pad0[0x1C];
    u8 f1C;
} Unk800BCE54_268;

typedef struct {
    char pad0[4];
    s32 f4;
    s32 f8;
    s16 fC;
    char padE[2];
    u_long *f10;
    u_long *f14;
    char pad18[0x10];
    Unk800BCE54_28 *f28;
    char pad2C[0x20];
    MATRIX f4C;
    char pad6C[0x1D8];
    Unk800BCE54_244 f244;
    char pad250[8];
    Unk800BCE54_258 **f258;
    char pad25C[0xC];
    Unk800BCE54_268 *f268;
    char pad26C[0x24];
    u16 f290;
    u16 f292;
} Unk800BCE54;

/* The scratchpad as the drawing functions of game_800581C4 lay it out. */
typedef struct {
    u_long *f0;
    u_long *f4;
    s32 f8;
    void *fC;
    void *f10;
    VECTOR f14;
    char pad24[0x3D0];
    s16 f3F4;
} Unk1F800000;

/* Two ordering tables of five entries, and the one in use. */
typedef struct {
    s32 f0;
    u_long *f4[2];
    u_long fC[2][5];
    u_long *f34;
    u_long *f38;
} Unk800BD050;

typedef struct {
    s32 f0;
    u8 f4;
    u8 f5;
    u8 f6;
    u8 f7;
    s16 f8;
    s16 fA;
    char padC[0xC];
    s16 f18;
    s16 f1A;
    s32 f1C;
    s32 f20;
    s32 f24;
    char pad28[4];
    s16 f2C;
    s16 f2E;
    s16 f30;
    char pad32[2];
    u8 f34;
    u8 f35;
    char pad36[2];
    s32 f38;
    s32 f3C;
    s32 f40;
    char pad44[4];
    s32 f48;
    s32 f4C;
    s32 f50;
    char pad54[4];
    s16 f58;
    s16 f5A;
    s16 f5C;
    char pad5E[2];
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    char pad74[8];
    s16 f7C;
    s16 f7E;
    s32 f80;
    s32 f84;
    s32 f88;
    char pad8C[0xC];
    s32 f98;
    s32 f9C;
    s32 fA0;
} Unk800BD080_C8;

typedef struct { char pad0[4]; s32 f4; } Unk800BCDA0;

typedef struct {
    char pad0[0x24];
    s32 f24;
    s32 f28;
    s32 f2C;
    char pad30[4];
    s16 f34;
    s16 f36;
    s16 f38;
} Unk80076924;

typedef struct {
    SPRT f0;
    SPRT f14;
    LINE_F2 f28;
    LINE_F2 f38;
} Unk8005DEFC;

typedef struct { s32 *f0; char pad4[0xC]; } Unk80066DCC_4;

typedef struct {
    u8 f0;
    u16 f2;
    Unk80066DCC_4 *f4;
    s32 f8;
    u_long *fC;
    s32 *f10;
    char pad14[0x24];
} Unk80066DCC;

typedef struct { VECTOR f0; SVECTOR f10; } Unk80071770;

typedef struct { char pad0[0x1C]; s32 f1C; } Unk800BD098;

typedef struct { char pad0[0x34]; Unk800BCE54_28 *f34; } Unk80063E4C;

typedef struct {
    char pad0[8];
    u8 f8;
    u8 f9;
    u8 fA;
    char padB[3];
    u8 fE;
    char padF[1];
    u8 f10;
} Unk800C6D60;

/* The primitives of the seven parts func_8005E178 draws, behind one tag. */
typedef struct {
    u_long tag;
    char pad4[4];
    char f8[0x94];
    char f9C[0x11C];
    char f1B8[0x8C];
    char f244[0xC8];
    char f30C[0x78];
    char f384[0x58];
    char f3DC[4];
} Unk8005E178;

typedef struct { s32 v[6]; } Unk80024718;

typedef struct { s32 f0; s32 f4; s32 f8; char padC[0x46]; s16 f52; } Unk800BD094;

typedef struct { s32 v[8]; } Unk800246F8;

/* A slot of the three pools of 32 below. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
} Unk800BCF90_60C;

/* Three pools with a mask of the slots in use and of those taken since the last clear. */
typedef struct {
    s32 f0[3];
    Unk800BCF90_60C fC[3][32];
    s32 fA8C[3];
} Unk800BCF90_600;

typedef struct {
    char pad0[0x5C8];
    s32 f5C8;
    s32 f5CC;
    char pad5D0[0x30];
    Unk800BCF90_600 f600;
    s32 f1098;
    char pad109C[0x2324];
    s32 f33C0;
    char pad33C4[0x300];
    s32 f36C4;
    char pad36C8[0x29C];
    s32 f3964;
    char pad3968[0x1C0];
    s32 f3B28;
} Unk800BCF90;

/* A slot of the pool at 0x33C0 of Unk800BCF90 (func_8007FDB4 hands one out). */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s16 f14;
    s16 f16;
} Unk800BCF90_33C0;

/* What func_80093484 and func_8009351C fill a slot from. */
typedef struct {
    char pad0[2];
    s16 f2;
    s32 f4;
    char pad8[2];
    s16 fA;
    s32 fC;
    s32 f10;
    s32 f14;
} Unk8009351C;

/* A slot of the pool at 0x3968 of Unk800BCF90 (func_80082FF0 hands one out). */
typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} Unk800BCF90_3968;

/* What func_80093944 fills a slot from. */
typedef struct {
    char pad0[2];
    s16 f2;
    u8 f4;
    char pad5[1];
    s16 f6;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
} Unk80093944;

/* A vertex func_80096518 averages: a position, a colour and a texture coordinate. */
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    char pad6[6];
    u32 fC;
    char pad10[2];
    u16 f12;
} Unk80096518;

/* A screen point of the scratchpad below, read whole or by half. */
typedef union {
    s32 w;
    struct {
        s16 x;
        s16 y;
    } v;
} Unk1F80001C_E8;

/* The scratchpad from 0x1F80001C as func_800962B8 and what it calls lay it out. */
typedef struct {
    SVECTOR f0;
    MATRIX f8;
    u16 f28;
    char pad2A[2];
    s32 f2C[5][2];
    s32 f54[5][2];
    s32 f7C[7];
    s32 f98[5][4];
    Unk1F80001C_E8 fE8[4];
    s32 fF8[4];
    char pad108[3];
    s8 f10B;
    s32 f10C;
    s32 f110;
    s32 f114[21];
    s32 f168;
    s32 f16C;
    s32 f170;
} Unk1F80001C;

/* The scratchpad's first words in the same functions: the ordering table and the next free primitive. */
typedef struct {
    u_long *f0;
    u_long *f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
} Unk1F800000_962B8;

/* A projected point: a clip code (-1 when the projection failed), the screen position and a colour. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Unk8009830C_Out;

typedef struct {
    char pad0[0x4C];
    s32 f4C[20];
} Unk8009830C;

typedef struct {
    char pad0[0x20];
    s32 f20;
    s32 f24;
    s32 f28;
} Unk80098714;

/* The fifth argument of func_80099894 as func_8009A484 fills it. */
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s32 f8;
    char padC[8];
    s32 f14;
} Unk8009A484;

/* A slot of the pool at 0x1098 of Unk800BCF90 (func_8007FDB4 hands one out). */
typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    s32 f8;
    s32 fC;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1A;
} Unk800BCF90_1098;

/* What func_80093324 fills a slot from. */
typedef struct {
    char pad0[2];
    s16 f2;
    s16 f4;
    s16 f6;
    s16 f8;
    s16 fA;
    s32 fC;
    s32 f10;
    s32 f14;
} Unk80093324;

/* The third argument of func_8009B4EC. */
typedef struct {
    char pad0[4];
    u8 f4;
    u8 f5;
    u16 f6;
    s32 f8;
    s32 fC;
    s32 f10;
} Unk8009B4EC;

/* What func_800928F4 steps: a counter at 6 and a position. */
typedef struct {
    s32 f0;
    char pad4[2];
    s16 f6;
    s32 f8;
    s32 fC;
    s32 f10;
    char f14[0xC];
    char f20[4];
} Unk800928F4;

/* A slot of the pool at 0x36C4 of Unk800BCF90 (func_8007FDB4 hands one out). */
typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    s32 f8;
    s32 fC;
    void (*f10)();
} Unk800BCF90_36C4;

/* An entry of the position tables func_8009423C spawns from. */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Unk800B445C;

/* A projected point of func_8009757C: a clip code (-1 when the projection
   failed), the screen position, two shorts and a colour. */
typedef struct {
    s32 f0;
    s32 f4;
    s16 f8;
    s16 fA;
    s32 fC;
} Unk8009757C;

/* A line func_80090A74 draws: two screen points, two depths and a state
   (0 unused, negative ends the list). */
typedef struct {
    s32 f0;
    s32 f4;
    s16 f8;
    s16 fA;
    s32 fC;
} Unk80090A74;

#endif /* ACE3_STRUCTS_H */
