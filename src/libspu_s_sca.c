#include "common.h"
#include "psyq/libspu.h"

extern volatile unsigned short *spuRegs;

void SpuSetCommonAttr(SpuCommonAttr *attr)
{
    short volL;
    int volR;
    int mode;
    int rightBits;
    unsigned int mask;
    int all;
    unsigned short cnt;

    volL = 0;
    volR = 0;
    mask = attr->mask;
    all = mask == 0;
    if (all || (mask & 1)) {
        if (all || (mask & 4)) {
            switch (attr->mvolmode.left) {
            case 1:
                mode = 0x8000;
                break;
            case 2:
                mode = 0x9000;
                break;
            case 3:
                mode = 0xA000;
                break;
            case 4:
                mode = 0xB000;
                break;
            case 5:
                mode = 0xC000;
                break;
            case 6:
                mode = 0xD000;
                break;
            case 7:
                mode = 0xE000;
                break;
            case 0:
                volL = attr->mvol.left;
                mode = 0;
                break;
            default:
                volL = attr->mvol.left;
                mode = 0;
                break;
            }
        } else {
            volL = attr->mvol.left;
            mode = 0;
        }
        if (mode != 0) {
            if (attr->mvol.left > 0x7F) {
                volL = 0x7F;
            } else if (attr->mvol.left < 0) {
                volL = 0;
            } else {
                volL = attr->mvol.left;
            }
        }
        spuRegs[0xC0] = (volL & 0x7FFF) | mode;
    }
    if (all || (mask & 2)) {
        if (all || (mask & 8)) {
            switch (attr->mvolmode.right) {
            case 1:
                mode = 0x8000;
                break;
            case 2:
                mode = 0x9000;
                break;
            case 3:
                mode = 0xA000;
                break;
            case 4:
                mode = 0xB000;
                break;
            case 5:
                mode = 0xC000;
                break;
            case 6:
                mode = 0xD000;
                break;
            case 7:
                mode = 0xE000;
                break;
            case 0:
                volR = (u16)attr->mvol.right;
                mode = 0;
                break;
            default:
                volR = (u16)attr->mvol.right;
                mode = 0;
                break;
            }
        } else {
            volR = (u16)attr->mvol.right;
            mode = 0;
        }
        if (mode != 0) {
            rightBits = (u16)attr->mvol.right;
            volR = attr->mvol.right > 127 ? 127 : attr->mvol.right < 0 ? 0 : rightBits;
        }
        spuRegs[0xC1] = (volR & 0x7FFF) | mode;
    }
    if (all || (mask & 0x40)) {
        spuRegs[0xD8] = attr->cd.volume.left;
    }
    if (all || (mask & 0x80)) {
        spuRegs[0xD9] = attr->cd.volume.right;
    }
    if (all || (mask & 0x400)) {
        spuRegs[0xDA] = attr->ext.volume.left;
    }
    if (all || (mask & 0x800)) {
        spuRegs[0xDB] = attr->ext.volume.right;
    }
    if (all || (mask & 0x100)) {
        if (attr->cd.reverb == 0) {
            cnt = spuRegs[0xD5];
            cnt &= ~4;
            spuRegs[0xD5] = cnt;
        } else {
            cnt = spuRegs[0xD5];
            cnt |= 4;
            spuRegs[0xD5] = cnt;
        }
    }
    if (all || (mask & 0x200)) {
        if (attr->cd.mix == 0) {
            cnt = spuRegs[0xD5];
            cnt &= ~1;
            spuRegs[0xD5] = cnt;
        } else {
            cnt = spuRegs[0xD5];
            cnt |= 1;
            spuRegs[0xD5] = cnt;
        }
    }
    if (all || (mask & 0x1000)) {
        if (attr->ext.reverb == 0) {
            cnt = spuRegs[0xD5];
            cnt &= ~8;
            spuRegs[0xD5] = cnt;
        } else {
            cnt = spuRegs[0xD5];
            cnt |= 8;
            spuRegs[0xD5] = cnt;
        }
    }
    if (all || (mask & 0x2000)) {
        if (attr->ext.mix == 0) {
            cnt = spuRegs[0xD5];
            cnt &= ~2;
            spuRegs[0xD5] = cnt;
        } else {
            cnt = spuRegs[0xD5];
            cnt |= 2;
            spuRegs[0xD5] = cnt;
        }
    }
}
