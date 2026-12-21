#include "common.h"
#include "psyq/libspu.h"

/* _SpuInit resets these from voice 23 down to voice 0. */
unsigned short spuCenterNotes[24] = {
    0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000,
    0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000,
    0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000,
    0xC000, 0xC000, 0xC000, 0xC000, 0xC000, 0xC000,
};

extern volatile unsigned short *D_800B47C4;
extern int _spu_FsetRXXa(int, unsigned int);
extern unsigned short _spu_note2pitch(int, int, int, int);

void SpuSetVoiceAttr(SpuVoiceAttr *arg)
{
    SpuVoiceAttr *attr = arg;
    volatile int i, n;
    int voice, ofs;
    unsigned int mask = attr->mask;
    int all = mask == 0;
    unsigned short value, mode, reg;
    int sweep;

    /* A zero mask selects every attribute. Individual envelope fields
       are applied after the whole ADSR words. */
    for (voice = 0; voice < 24; voice++) {
        if (!(attr->voice & (1 << voice))) {
            continue;
        }
        ofs = voice << 3;
        if (all || (mask & 0x10)) {
            D_800B47C4[ofs + 2] = attr->pitch;
        }
        if (all || (mask & 0x40)) {
            spuCenterNotes[voice] = attr->sample_note;
        }
        if (all || (mask & 0x20)) {
            D_800B47C4[ofs + 2] = _spu_note2pitch(spuCenterNotes[voice] >> 8, spuCenterNotes[voice] & 255,
                                                attr->note >> 8, attr->note & 255);
        }
        if (all || (mask & 1)) {
            value = attr->volume.left & 0x7FFF;
            sweep = 0;
            if (all || (mask & 4)) {
                switch (attr->volmode.left) {
                case 1: sweep = 0x8000; break;
                case 2: sweep = 0x9000; break;
                case 3: sweep = 0xA000; break;
                case 4: sweep = 0xB000; break;
                case 5: sweep = 0xC000; break;
                case 6: sweep = 0xD000; break;
                case 7: sweep = 0xE000; break;
                }
            }
            if (sweep) {
                if (attr->volume.left > 127) {
                    value = 127;
                } else if (attr->volume.left < 0) {
                    value = 0;
                }
            }
            D_800B47C4[ofs] = value | sweep;
        }
        if (all || (mask & 2)) {
            value = attr->volume.right & 0x7FFF;
            sweep = 0;
            if (all || (mask & 8)) {
                switch (attr->volmode.right) {
                case 1: sweep = 0x8000; break;
                case 2: sweep = 0x9000; break;
                case 3: sweep = 0xA000; break;
                case 4: sweep = 0xB000; break;
                case 5: sweep = 0xC000; break;
                case 6: sweep = 0xD000; break;
                case 7: sweep = 0xE000; break;
                }
            }
            if (sweep) {
                if (attr->volume.right > 127) {
                    value = 127;
                } else if (attr->volume.right < 0) {
                    value = 0;
                }
            }
            D_800B47C4[ofs + 1] = value | sweep;
        }
        if (all || (mask & 0x80)) {
            _spu_FsetRXXa(ofs | 3, attr->addr);
        }
        if (all || (mask & 0x10000)) {
            _spu_FsetRXXa(ofs | 7, attr->loop_addr);
        }
        if (all || (mask & 0x20000)) {
            D_800B47C4[ofs + 4] = attr->adsr1;
        }
        if (all || (mask & 0x40000)) {
            D_800B47C4[ofs + 5] = attr->adsr2;
        }
        if (all || (mask & 0x800)) {
            value = attr->ar;
            if (value > 127) value = 127;
            mode = 0;
            if (all || (mask & 0x100)) {
                if (attr->a_mode == 5) mode = 0x80;
            }
            reg = D_800B47C4[ofs + 4];
            D_800B47C4[ofs + 4] = (reg & 0xFF) | ((value | mode) << 8);
        }
        if (all || (mask & 0x1000)) {
            value = attr->dr;
            if (value > 15) value = 15;
            reg = D_800B47C4[ofs + 4];
            D_800B47C4[ofs + 4] = (reg & 0xFF0F) | (value << 4);
        }
        if (all || (mask & 0x2000)) {
            value = attr->sr;
            if (value > 127) value = 127;
            mode = 0x100;
            if (all || (mask & 0x200)) {
                switch (attr->s_mode) {
                case 1: mode = 0; break;
                case 5: mode = 0x200; break;
                case 7: mode = 0x300; break;
                }
            }
            reg = D_800B47C4[ofs + 5];
            D_800B47C4[ofs + 5] = (reg & 0x3F) | ((value | mode) << 6);
        }
        if (all || (mask & 0x4000)) {
            value = attr->rr;
            if (value > 31) value = 31;
            mode = 0;
            if (all || (mask & 0x400)) {
                switch (attr->r_mode) {
                case 3: mode = 0; break;
                case 7: mode = 0x20; break;
                }
            }
            reg = D_800B47C4[ofs + 5];
            D_800B47C4[ofs + 5] = (reg & 0xFFC0) | (value | mode);
        }
        if (all || (mask & 0x8000)) {
            value = attr->sl;
            if (value > 15) value = 15;
            reg = D_800B47C4[ofs + 4];
            reg &= 0xFFF0;
            reg |= value;
            D_800B47C4[ofs + 4] = reg;
        }
    }
    /* Short delay after programming the voices. */
    n = 1;
    for (i = 0; i < 2; i++) {
        n = n * 13;
    }
}
