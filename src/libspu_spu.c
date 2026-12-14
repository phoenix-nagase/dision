#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "psyq/libgte.h"
#include "psyq/libspu.h"
#include "psyq/libpress.h"
#include "sdk_internal.h"

unsigned int _spu_FgetRXXa(int i, int shift);
void func_80132548(void);   /* _spu_FsetDelayR */
void func_80132520(void);   /* _spu_FsetDelayW */
void _spu_FsetPCR(int flag);
void _spu_FsetRXX(int i, unsigned int v, int shr);
extern volatile unsigned short *D_801948D8;   /* _spu_RXX */
extern volatile unsigned int *D_801948EC;   /* _spu_delay */
extern int D_80194900;   /* _spu_mem_mode_plus */
int _spu_Fr(int a, int b);   /* _spu_read */
extern volatile unsigned int *D_801948E8;   /* _spu_sys_pcr */
int _spu_t(int mode, ...);
extern int D_801948F4;   /* _spu_transMode */
extern unsigned short D_801948F0;   /* _spu_tsa */
int _spu_Fw(int a, int b);   /* _spu_write */
int func_80131D18(unsigned short *src, unsigned int size);   /* _spu_writeByIO */

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libspu_spu", D_801232F8);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libspu_spu", _spu_init);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libspu_spu", func_80131D18);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libspu_spu", _spu_FiDMA);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libspu_spu", _spu_Fr_);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libspu_spu", _spu_t);

/* Passes (a, b) to _spu_t in mode 3 after setting the transfer address, or to func_80131D18 when D_801948F4 is set; returns b. */
int _spu_Fw(int a, int b) {
    if (D_801948F4 == 0) {
        _spu_t(2, D_801948F0 << D_80194900);
        _spu_t(1);
        _spu_t(3, a, b);
    } else {
        func_80131D18((unsigned short *)a, b);
    }
    return b;
}

int _spu_Fr(int a, int b) {
    _spu_t(2, D_801948F0 << D_80194900);
    _spu_t(0);
    _spu_t(3, a, b);
    return b;
}

/* Writes v to SPU register i; with shr set it is first shifted right by D_80194900. */
void _spu_FsetRXX(int i, unsigned int v, int shr) {
    if (shr == 0) {
        D_801948D8[i] = v;
    } else {
        D_801948D8[i] = v >> D_80194900;
    }
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libspu_spu", _spu_FsetRXXa);

/* Reads SPU register i; unless shift is -1 the value is shifted left by D_80194900. */
unsigned int _spu_FgetRXXa(int i, int shift) {
    unsigned short v = D_801948D8[i];
    if (shift == -1) {
        return v;
    }
    return v << D_80194900;
}

/* Selects the transfer mode bits (0x30000 or 0x50000) in the DMA control word. */
void _spu_FsetPCR(int flag) {
    *D_801948E8 &= 0xFFF8FFFF;
    if (flag) {
        *D_801948E8 |= 0x30000;
    } else {
        *D_801948E8 |= 0x50000;
    }
}

/* _spu_FsetDelayW */
void func_80132520(void) {
    *D_801948EC = (*D_801948EC & 0xF0FFFFFF) | 0x20000000;
}

/* _spu_FsetDelayR */
void func_80132548(void) {
    *D_801948EC = (*D_801948EC & 0xF0FFFFFF) | 0x22000000;
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libspu_spu", _spu_Fw1ts);
