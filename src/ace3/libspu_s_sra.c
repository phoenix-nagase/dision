#include "common.h"
#include "sdk_internal.h"

extern volatile unsigned short *D_800B47C4;

void _spu_setReverbAttr(SpuReverbRegisters *attr)
{
    u32 mask = attr->mask;
    int all = mask == 0;

    if (all || (mask & 0x00000001U))
        D_800B47C4[0xE0] = attr->values[0];
    if (all || (mask & 0x00000002U))
        D_800B47C4[0xE1] = attr->values[1];
    if (all || (mask & 0x00000004U))
        D_800B47C4[0xE2] = attr->values[2];
    if (all || (mask & 0x00000008U))
        D_800B47C4[0xE3] = attr->values[3];
    if (all || (mask & 0x00000010U))
        D_800B47C4[0xE4] = attr->values[4];
    if (all || (mask & 0x00000020U))
        D_800B47C4[0xE5] = attr->values[5];
    if (all || (mask & 0x00000040U))
        D_800B47C4[0xE6] = attr->values[6];
    if (all || (mask & 0x00000080U))
        D_800B47C4[0xE7] = attr->values[7];
    if (all || (mask & 0x00000100U))
        D_800B47C4[0xE8] = attr->values[8];
    if (all || (mask & 0x00000200U))
        D_800B47C4[0xE9] = attr->values[9];
    if (all || (mask & 0x00000400U))
        D_800B47C4[0xEA] = attr->values[10];
    if (all || (mask & 0x00000800U))
        D_800B47C4[0xEB] = attr->values[11];
    if (all || (mask & 0x00001000U))
        D_800B47C4[0xEC] = attr->values[12];
    if (all || (mask & 0x00002000U))
        D_800B47C4[0xED] = attr->values[13];
    if (all || (mask & 0x00004000U))
        D_800B47C4[0xEE] = attr->values[14];
    if (all || (mask & 0x00008000U))
        D_800B47C4[0xEF] = attr->values[15];
    if (all || (mask & 0x00010000U))
        D_800B47C4[0xF0] = attr->values[16];
    if (all || (mask & 0x00020000U))
        D_800B47C4[0xF1] = attr->values[17];
    if (all || (mask & 0x00040000U))
        D_800B47C4[0xF2] = attr->values[18];
    if (all || (mask & 0x00080000U))
        D_800B47C4[0xF3] = attr->values[19];
    if (all || (mask & 0x00100000U))
        D_800B47C4[0xF4] = attr->values[20];
    if (all || (mask & 0x00200000U))
        D_800B47C4[0xF5] = attr->values[21];
    if (all || (mask & 0x00400000U))
        D_800B47C4[0xF6] = attr->values[22];
    if (all || (mask & 0x00800000U))
        D_800B47C4[0xF7] = attr->values[23];
    if (all || (mask & 0x01000000U))
        D_800B47C4[0xF8] = attr->values[24];
    if (all || (mask & 0x02000000U))
        D_800B47C4[0xF9] = attr->values[25];
    if (all || (mask & 0x04000000U))
        D_800B47C4[0xFA] = attr->values[26];
    if (all || (mask & 0x08000000U))
        D_800B47C4[0xFB] = attr->values[27];
    if (all || (mask & 0x10000000U))
        D_800B47C4[0xFC] = attr->values[28];
    if (all || (mask & 0x20000000U))
        D_800B47C4[0xFD] = attr->values[29];
    if (all || (mask & 0x40000000U))
        D_800B47C4[0xFE] = attr->values[30];
    if (all || (mask & 0x80000000U))
        D_800B47C4[0xFF] = attr->values[31];
}
