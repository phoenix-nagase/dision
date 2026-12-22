#include "common.h"
#include "psyq/kernel.h"
#include "psyq/libapi.h"
#include "psyq/libetc.h"
#include "psyq/libcd.h"
#include "psyq/libgpu.h"
#include "sdk_internal.h"

extern int D_801931B4;   /* CD_cbready */
extern int D_801931B0;   /* CD_cbsync */
int CD_getsector(int a0, int a1);
void CD_initintr(void);
int CD_initvol(void);
void CD_set_test_parmnum(int value);
extern WordByte D_801931BC;   /* CD_status */
extern int D_801931C0;   /* CD_status1 */
int CD_vol(unsigned char *a);
void InterruptCallback(int a, int b);
void func_8012B3D0(void);   /* callback */
extern volatile unsigned int *D_80193484;   /* cd_com_delay_reg */
extern volatile unsigned int *D_801934B4;   /* cd_dma3_bcr_reg */
extern volatile unsigned int *D_801934B8;   /* cd_dma3_chcr_reg */
extern volatile unsigned int *D_801934B0;   /* cd_dma3_madr_reg */
extern volatile unsigned int *D_801934AC;   /* cd_dpcr_reg */
extern volatile unsigned char D_8019348C[3];   /* cd_intr_status */
extern volatile unsigned char *D_80193474;   /* cd_reg0 */
extern volatile unsigned char *D_80193478;   /* cd_reg1 */
extern volatile unsigned char *D_8019347C;   /* cd_reg2 */
extern volatile unsigned char *D_80193480;   /* cd_reg3 */
extern char D_801CB678[8];   /* cd_result_ready */
extern char D_801CB670[8];   /* cd_result_sync */
extern volatile unsigned int *D_801934A8;   /* cd_rom_delay_reg */
extern volatile unsigned short *D_80193488;   /* cd_spu_regs */
extern int cdParameterCount[32];
int func_80129D48(void);   /* getintr */

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_bios", D_80122EB4);

INCLUDE_RODATA("asm/jpn1/main/nonmatchings/libcd_bios", D_80122EC4);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_bios", func_80129D48);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_bios", CD_sync);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_bios", CD_ready);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_bios", CD_cw);

/* Writes four command bytes from a to the CD-ROM parameter registers, with a fixed 0x20 last, and returns 0. */
int CD_vol(unsigned char *a) {
    *D_80193474 = 2;
    *D_8019347C = a[0];
    *D_80193480 = a[1];
    *D_80193474 = 3;
    *D_80193478 = a[2];
    *D_8019347C = a[3];
    *D_80193480 = 0x20;
    return 0;
}

/* CD_flush: acknowledges every pending CD-ROM interrupt, clears the
   recorded statuses and resets the controller's register bank. */
void CD_flush(void) {
    *D_80193474 = 1;
    while (*D_80193480 & 7) {
        *D_80193474 = 1;
        *D_80193480 = 7;
        *D_8019347C = 7;
    }
    D_8019348C[1] = D_8019348C[2] = 0;
    D_8019348C[0] = 2;
    *D_80193474 = 0;
    *D_80193480 = 0;
    *D_80193484 = 0x1325;
}

int CD_initvol(void)
{
    unsigned char data[4];

    if (D_80193488[0xDC] == 0) {
        if (D_80193488[0xDD] == 0) {
            D_80193488[0xC0] = 0x3FFF;
            D_80193488[0xC1] = 0x3FFF;
        }
    }
    D_80193488[0xD8] = 0x3FFF;
    D_80193488[0xD9] = 0x3FFF;
    D_80193488[0xD5] = 0xC001;

    data[2] = 0x80;
    data[0] = 0x80;
    data[3] = 0;
    data[1] = 0;

    D_80193474[0] = 2;
    D_8019347C[0] = data[0];
    D_80193480[0] = data[1];

    D_80193474[0] = 3;
    D_80193478[0] = data[2];
    D_8019347C[0] = data[3];
    D_80193480[0] = 0x20;

    return 0;
}

void CD_initintr(void) {
    D_801931B4 = 0;
    D_801931B0 = 0;
    D_801931C0 = 0;
    D_801931BC.word = 0;
    ResetCallback();
    InterruptCallback(2, (int) &func_8012B3D0);
}

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_bios", CD_init);

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libcd_bios", CD_datasync);

int CD_getsector(int a0, int a1)
{
    *D_80193474 = 0;
    *D_80193480 = 0x80;
    *D_801934A8 = 0x20943;
    *D_80193484 = 0x1323;
    *D_801934AC |= 0x8000;
    *D_801934B0 = a0;
    *D_801934B4 = a1 | 0x10000;
    while ((*D_80193474 & 0x40) == 0)
        ;
    *D_801934B8 = 0x11000000;
    while (*D_801934B8 & 0x1000000)
        ;
    *D_80193484 = 0x1325;
    return 0;
}

int CD_getsector2(int madr, int bcr)
{
    volatile u32 readback __attribute__((unused));

    *D_80193474 = 0;
    *D_80193480 = 0x80;
    *D_801934A8 = 0x21020843;
    *D_80193484 = 0x1325;
    *D_801934AC |= 0x8000;
    *D_801934B0 = madr;
    *D_801934B4 = bcr | 0x10000;

    while (!(*D_80193474 & 0x40))
        ;

    *D_801934B8 = 0x11400100;
    /* The SDK reads CHCR back once without waiting for completion. */
    readback = *D_801934B8;

    return 0;
}

void CD_set_test_parmnum(int value) {
    cdParameterCount[0x19] = value;
}

/* callback */
void func_8012B3D0(void)
{
    int result;
    unsigned char status;
    volatile unsigned char *p;
    volatile unsigned char *prev;

    p = (unsigned char *) &D_8019348C[1];
    prev = p - 1;
    status = *D_80193474 & 3;

    for (;;) {
        result = func_80129D48();
        if (result == 0) {
            break;
        }

        if (result & 4) {
            if (D_801931B4 != 0) {
                ((void (*)(unsigned char, char *))D_801931B4)(
                    *p, D_801CB678);
            }
        }

        if (!(result & 2)) {
            continue;
        }
        if (D_801931B0 == 0) {
            continue;
        }

        ((void (*)(unsigned char, char *))D_801931B0)(
            *prev, D_801CB670);
    }

    *D_80193474 = status;
}
