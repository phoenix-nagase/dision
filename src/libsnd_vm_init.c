#include "common.h"
#include "vab.h"
#include "sdk_internal.h"
#include "psyq/libspu.h"

extern int SpuInitMalloc(int, SpuBlock *);
extern SpuBlock bootSpuBlocks[];
extern void _SsVmFlush(void);
extern u16 D_801CEB78;
extern u16 D_801CE3D0, D_801CE3D2, D_801CE3D4, D_801CE3D6;
extern u16 D_801CE3D8, D_801CE3DA, D_801CEAD8;
extern s8 D_801CEC08;
extern s16 D_801CEBC0, D_801CEBC2;
extern SpuReverbDepth D_801CEAE0;

void _SsVmInit(int voices)
{
    u16 i;
    int count;
    SpuVoiceAttr attr;

    _spu_setInTransfer(0);
    D_801CEB78 = 0;
    SpuInitMalloc(32, bootSpuBlocks);
    for (i = 0; i < SOUND_VOICES * 8; i++)
        ((u16 *)voiceRegisters)[i] = 0;
    for (i = 0; i < SOUND_VOICES; i++)
        voiceDirty[i] = 0;
    vabCount = 0;
    for (i = 0; i < VAB_SLOTS; i++)
        vabState[i] = VAB_FREE;
    count = (s8)voices;
    if (count >= SOUND_VOICES || count < 0)
        D_801CEBD4 = SOUND_VOICES;
    else
        D_801CEBD4 = count;

    attr.mask = 0x60093;
    attr.volume.left = 0;
    attr.volume.right = 0;
    attr.pitch = 0x1000;
    attr.addr = 0x1000;
    attr.adsr1 = 0x80FF;
    attr.adsr2 = 0x4000;
    for (i = 0; i < D_801CEBD4; i++) {
        soundVoices[i].f2 = SOUND_VOICES;
        soundVoices[i].f0 = 255;
        soundVoices[i].f1D = 0;
        soundVoices[i].f4 = 0;
        soundVoices[i].f6 = 0;
        soundVoices[i].sequence = -1;
        soundVoices[i].f12 = 0;
        soundVoices[i].f14 = 0;
        soundVoices[i].f16 = 255;
        soundVoices[i].f8 = 0;
        soundVoices[i].fC = 0;
        soundVoices[i].fA = 64;
        soundVoices[i].f1E = 0;
        soundVoices[i].f20 = 0;
        soundVoices[i].f22 = 0;
        soundVoices[i].f24 = 0;
        soundVoices[i].f2A = 0;
        soundVoices[i].f2C = 0;
        soundVoices[i].f2E = 0;
        soundVoices[i].f30 = 0;
        soundVoices[i].f32 = 0;
        soundVoices[i].f26 = 0;
        attr.voice = 1 << i;
        SpuSetVoiceAttr(&attr);
        D_801CEBF0 = i;
        _SsVmKeyOffNow(1);
    }
    D_801CEAE0.mask = 0;
    D_801CEAE0.left = 0x3FFF;
    D_801CEAE0.right = 0x3FFF;
    D_801CEAE0.mode = 0;
    D_801CE3D0 = 0;
    D_801CE3D2 = 0;
    D_801CEAD8 = 0;
    D_801CE3D4 = 0;
    D_801CE3D6 = 0;
    D_801CE3D8 = 0;
    D_801CE3DA = 0;
    D_801CEC08 = 0;
    D_801CEBC0 = 0;
    D_801CEBC2 = 128;
    _SsVmFlush();
}
