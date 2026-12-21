#include "common.h"

extern int func_800FB4F0(void);
extern int func_800FB574(void);
extern int func_800FB58C(void);
extern int func_800FB6E8(void);
extern int func_800FB7A4(void);
extern int func_800FB7F4(void);
extern int func_800FB948(void);
extern int func_800FB9C4(void);
extern int func_800FBA30(void);
extern int func_800FBB74(void);
extern int func_800FBBE0(void);
extern int func_800FBC0C(void);

/* The loader indexes the files by the halfword at +0x38C and the
   sound cues by the word at +0x80 in the graphics state. */
short groundBundleIds[60] = {
    0x7E, 0x7F, 0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87,
    0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8D, 0x8E, 0x8F, 0x90, 0x91,
    0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B,
    0x9C, 0x9D, 0x9E, 0x9F, 0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5,
    0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF,
    0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8, 0xB9,
};

int groundCueIds[4] = {0x56, 0x54, 0x55, 0x57};

/* Both state machines index by the byte at +0x7D. The shared six steps
   occupy slots 0..5 in the first table and 3..8 in the second. */
int (*D_80111710[])(void) = {
    func_800FB6E8, func_800FB7A4, func_800FB7F4, func_800FB948,
    func_800FB9C4, func_800FBA30, func_800FBBE0, func_800FBC0C,
};

int (*D_80111730[])(void) = {
    func_800FB4F0, func_800FB574, func_800FB58C, func_800FB6E8,
    func_800FB7A4, func_800FB7F4, func_800FB948, func_800FB9C4,
    func_800FBA30, func_800FBB74,
};
