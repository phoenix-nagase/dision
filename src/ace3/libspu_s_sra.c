#include "common.h"
#include "sdk_internal.h"

extern volatile unsigned short *spuRegs;

void _spu_setReverbAttr(SpuReverbRegisters *attr)
{
    u32 mask = attr->mask;
    int all = mask == 0;

    if (all || (mask & 0x00000001U))
        spuRegs[0xE0] = attr->values[0];
    if (all || (mask & 0x00000002U))
        spuRegs[0xE1] = attr->values[1];
    if (all || (mask & 0x00000004U))
        spuRegs[0xE2] = attr->values[2];
    if (all || (mask & 0x00000008U))
        spuRegs[0xE3] = attr->values[3];
    if (all || (mask & 0x00000010U))
        spuRegs[0xE4] = attr->values[4];
    if (all || (mask & 0x00000020U))
        spuRegs[0xE5] = attr->values[5];
    if (all || (mask & 0x00000040U))
        spuRegs[0xE6] = attr->values[6];
    if (all || (mask & 0x00000080U))
        spuRegs[0xE7] = attr->values[7];
    if (all || (mask & 0x00000100U))
        spuRegs[0xE8] = attr->values[8];
    if (all || (mask & 0x00000200U))
        spuRegs[0xE9] = attr->values[9];
    if (all || (mask & 0x00000400U))
        spuRegs[0xEA] = attr->values[10];
    if (all || (mask & 0x00000800U))
        spuRegs[0xEB] = attr->values[11];
    if (all || (mask & 0x00001000U))
        spuRegs[0xEC] = attr->values[12];
    if (all || (mask & 0x00002000U))
        spuRegs[0xED] = attr->values[13];
    if (all || (mask & 0x00004000U))
        spuRegs[0xEE] = attr->values[14];
    if (all || (mask & 0x00008000U))
        spuRegs[0xEF] = attr->values[15];
    if (all || (mask & 0x00010000U))
        spuRegs[0xF0] = attr->values[16];
    if (all || (mask & 0x00020000U))
        spuRegs[0xF1] = attr->values[17];
    if (all || (mask & 0x00040000U))
        spuRegs[0xF2] = attr->values[18];
    if (all || (mask & 0x00080000U))
        spuRegs[0xF3] = attr->values[19];
    if (all || (mask & 0x00100000U))
        spuRegs[0xF4] = attr->values[20];
    if (all || (mask & 0x00200000U))
        spuRegs[0xF5] = attr->values[21];
    if (all || (mask & 0x00400000U))
        spuRegs[0xF6] = attr->values[22];
    if (all || (mask & 0x00800000U))
        spuRegs[0xF7] = attr->values[23];
    if (all || (mask & 0x01000000U))
        spuRegs[0xF8] = attr->values[24];
    if (all || (mask & 0x02000000U))
        spuRegs[0xF9] = attr->values[25];
    if (all || (mask & 0x04000000U))
        spuRegs[0xFA] = attr->values[26];
    if (all || (mask & 0x08000000U))
        spuRegs[0xFB] = attr->values[27];
    if (all || (mask & 0x10000000U))
        spuRegs[0xFC] = attr->values[28];
    if (all || (mask & 0x20000000U))
        spuRegs[0xFD] = attr->values[29];
    if (all || (mask & 0x40000000U))
        spuRegs[0xFE] = attr->values[30];
    if (all || (mask & 0x80000000U))
        spuRegs[0xFF] = attr->values[31];
}
