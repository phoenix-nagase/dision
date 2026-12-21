#include "common.h"
#include "vab.h"

typedef struct {
    u8 pad0[0x58];
    short left, right;
    u8 pad5C[0xB0 - 0x5C];
} SeqTrack;

extern u8 *D_801CDB48[];
extern short D_801CEBEC[];

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libsnd_vm_seq", _SsVmSetSeqVol);

int _SsVmGetSeqVol(int sequence, short *left, short *right)
{
    SeqTrack *tracks = (SeqTrack *)D_801CDB48[sequence & 0xFF];

    D_801CEBEC[0] = sequence;
    tracks += (sequence & 0xFF00) >> 8;
    *left = tracks->left;
    *right = tracks->right;
    return D_801CEBEC[0];
}

int _SsVmGetSeqLVol(int sequence)
{
    SeqTrack *tracks = (SeqTrack *)D_801CDB48[sequence & 0xFF];

    D_801CEBEC[0] = sequence;
    tracks += (sequence & 0xFF00) >> 8;
    return tracks->left;
}

int _SsVmGetSeqRVol(int sequence)
{
    SeqTrack *tracks = (SeqTrack *)D_801CDB48[sequence & 0xFF];

    D_801CEBEC[0] = sequence;
    tracks += (sequence & 0xFF00) >> 8;
    return tracks->right;
}

extern unsigned int D_801946B8;

void _SsVmSeqKeyOff(short sequence)
{
    u8 ch;

    for (ch = 0; ch < D_801CEBD4; ch++) {
        if (!(D_801946B8 & (1 << ch)) && soundVoices[ch].sequence == sequence) {
            D_801CEBF0 = ch;
            _SsVmKeyOffNow(0);
        }
    }
}
