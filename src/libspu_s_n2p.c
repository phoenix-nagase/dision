#include "common.h"
#include "sdk_internal.h"

/* Q15 ratios for semitones and 1/128 semitone increments. */
unsigned short spuSemitones[12] = {
    0x8000, 0x879C, 0x8FAC, 0x9837, 0xA145, 0xAADC, 0xB504, 0xBFC8,
    0xCB2F, 0xD744, 0xE411, 0xF1A1,
};

unsigned short spuFineSteps[128] = {
    0x8000, 0x800E, 0x801D, 0x802C, 0x803B, 0x804A, 0x8058, 0x8067,
    0x8076, 0x8085, 0x8094, 0x80A3, 0x80B1, 0x80C0, 0x80CF, 0x80DE,
    0x80ED, 0x80FC, 0x810B, 0x811A, 0x8129, 0x8138, 0x8146, 0x8155,
    0x8164, 0x8173, 0x8182, 0x8191, 0x81A0, 0x81AF, 0x81BE, 0x81CD,
    0x81DC, 0x81EB, 0x81FA, 0x8209, 0x8218, 0x8227, 0x8236, 0x8245,
    0x8254, 0x8263, 0x8272, 0x8282, 0x8291, 0x82A0, 0x82AF, 0x82BE,
    0x82CD, 0x82DC, 0x82EB, 0x82FA, 0x830A, 0x8319, 0x8328, 0x8337,
    0x8346, 0x8355, 0x8364, 0x8374, 0x8383, 0x8392, 0x83A1, 0x83B0,
    0x83C0, 0x83CF, 0x83DE, 0x83ED, 0x83FD, 0x840C, 0x841B, 0x842A,
    0x843A, 0x8449, 0x8458, 0x8468, 0x8477, 0x8486, 0x8495, 0x84A5,
    0x84B4, 0x84C3, 0x84D3, 0x84E2, 0x84F1, 0x8501, 0x8510, 0x8520,
    0x852F, 0x853E, 0x854E, 0x855D, 0x856D, 0x857C, 0x858B, 0x859B,
    0x85AA, 0x85BA, 0x85C9, 0x85D9, 0x85E8, 0x85F8, 0x8607, 0x8617,
    0x8626, 0x8636, 0x8645, 0x8655, 0x8664, 0x8674, 0x8683, 0x8693,
    0x86A2, 0x86B2, 0x86C1, 0x86D1, 0x86E0, 0x86F0, 0x8700, 0x870F,
    0x871F, 0x872E, 0x873E, 0x874E, 0x875D, 0x876D, 0x877D, 0x878C,
};

unsigned short _spu_note2pitch(unsigned short center, unsigned short centerFine,
                              unsigned short note, unsigned short fine)
{
    short delta, octave, step;
    unsigned int pitch;

    fine += centerFine;
    delta = note + (fine >> 7) - center;
    fine %= 128;
    octave = delta / 12 - 2;
    step = delta % 12;
    if (step < 0) {
        step += 12;
        octave--;
    }
    pitch = (spuSemitones[step] * spuFineSteps[fine]) >> 16;
    if (octave >= 0) {
        pitch = 0x3FFF;
    } else {
        pitch += 1 << (-octave - 1);
        pitch >>= -octave;
    }
    return pitch;
}

/* Requires nonzero pitch so both descending searches find a step. */
int _spu_pitch2note(unsigned short center, unsigned short centerFine, unsigned short pitch)
{
    int i;
    unsigned short fine;
    unsigned short step;
    int top = 0;
    unsigned short ratio;

    if (pitch > 0x3FFF) {
        pitch = 0x3FFF;
    }
    for (i = 0; i < 14; i++) {
        if ((pitch >> i) & 1) {
            top = i;
        }
    }
    pitch <<= 15 - top;
    for (i = 11; i >= 0; i--) {
        if (pitch >= spuSemitones[i]) {
            step = i;
            break;
        }
    }
    ratio = ((unsigned int)pitch << 15) / spuSemitones[step];
    for (i = 127; i >= 0; i--) {
        if (ratio >= spuFineSteps[i]) {
            fine = i;
            break;
        }
    }
    fine += centerFine + 1;
    step = center + (top - 12) * 12 + step + (fine / 128);
    fine %= 128;
    return (step << 8) | (fine & ~1);
}
