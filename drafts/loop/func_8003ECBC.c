/* claude-sonnet-5-5, round 1 of 4: size differs: retail 644, built 712 (165 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/variables.h"
#include "ace3/functions.h"

extern u8 **D_800BCFB8;
extern u8 *D_800BCFBC;
void func_8003F284(void);
void func_800409AC(void);

void func_8003ECBC(void)
{
    int i, j;

    D_800BCFB8 = func_80027410(0x18);
    for (i = 0; i < 2; i++) {
        D_800BCFBC = func_80027410(0x1558);
        D_800BCFB8[i] = D_800BCFBC;
        for (j = 0; j < 0x40; j++) {
            D_800BCFBC[j * 16 + 0xB] = 3;
            D_800BCFBC[j * 16 + 0xF] = 0x40;
            D_800BCFBC[j * 16 + 0xC] = 0;
            D_800BCFBC[j * 16 + 0xD] = 0xFF;
            D_800BCFBC[j * 16 + 0xE] = 0;
            (D_800BCFBC + j * 16 + 8)[7] |= 2;
        }
        for (j = 0; j < 0x80; j++) {
            D_800BCFBC[j * 0x18 + 0x40B] = 5;
            D_800BCFBC[j * 0x18 + 0x40F] = 0x48;
            (D_800BCFBC + j * 0x18 + 0x408)[4] = 0;
            *(u32 *)(D_800BCFBC + j * 0x18 + 0x408 + 0x14) = 0x55555555;
            D_800BCFBC[j * 0x18 + 0x40D] = 0xFF;
            D_800BCFBC[j * 0x18 + 0x40E] = 0;
            (D_800BCFBC + j * 0x18 + 0x408)[7] |= 2;
        }
        for (j = 0; j < 0x40; j++) {
            D_800BCFBC[j * 0x14 + 0x100B] = 4;
            D_800BCFBC[j * 0x14 + 0x100F] = 0x64;
            *(short *)(D_800BCFBC + j * 0x14 + 0x1016) = 0x7F9B;
            (D_800BCFBC + j * 0x14 + 0x1008)[7] |= 2;
        }
        for (j = 0; j < 4; j++) {
            D_800BCFBC[j * 0x14 + 0x150B] = 4;
            D_800BCFBC[j * 0x14 + 0x150F] = 0x64;
            *(short *)(D_800BCFBC + j * 0x14 + 0x1516) = 0x7F98;
            (D_800BCFBC + j * 0x14 + 0x1508)[7] |= 2;
        }
        D_800BCFBC[3] = 1;
        *(u32 *)(D_800BCFBC + 4) = 0xE1000636;
    }
    func_8003F284();
    func_800409AC();
}
