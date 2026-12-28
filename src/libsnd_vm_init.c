#include "common.h"
#include "vab.h"
#include "sdk_internal.h"
#include "psyq/libspu.h"

extern int SpuInitMalloc(int, SpuBlock *);
extern SpuBlock bootSpuBlocks[];
extern void _SsVmFlush(void);
extern s8 skipSilentVoiceCleanup;
extern SpuReverbDepth bootReverbDepth;

void _SsVmInit(int voices)
{
    u16 i;
    int count;
    SpuVoiceAttr attr;

    _spu_setInTransfer(0);
    voiceReleaseOffset = 0;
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
        voiceLimit = SOUND_VOICES;
    else
        voiceLimit = count;

    attr.mask = 0x60093;
    attr.volume.left = 0;
    attr.volume.right = 0;
    attr.pitch = 0x1000;
    attr.addr = 0x1000;
    attr.adsr1 = 0x80FF;
    attr.adsr2 = 0x4000;
    for (i = 0; i < voiceLimit; i++) {
        soundVoices[i].f2 = SOUND_VOICES;
        soundVoices[i].sample = 255;
        soundVoices[i].keyState = 0;
        soundVoices[i].pitch = 0;
        soundVoices[i].envelopeLevel = 0;
        soundVoices[i].sequence = -1;
        soundVoices[i].toneGroup = 0;
        soundVoices[i].program = 0;
        soundVoices[i].tone = 255;
        soundVoices[i].volume = 0;
        soundVoices[i].trackGainIndex = 0;
        soundVoices[i].pan = 64;
#ifdef REGION_INTERNATIONAL
        soundVoices[i].f36 = 0;
#endif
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
        bootVoiceIndex = i;
        _SsVmKeyOffNow(1);
    }
    bootReverbDepth.mask = 0;
    bootReverbDepth.left = 0x3FFF;
    bootReverbDepth.right = 0x3FFF;
    bootReverbDepth.mode = 0;
    pendingKeyOnLow = 0;
    pendingKeyOnHigh = 0;
    pendingKeyOffLow = 0;
    voiceReverbLow = 0;
    voiceReverbHigh = 0;
    pendingNoiseLow = 0;
    pendingNoiseHigh = 0;
    skipSilentVoiceCleanup = 0;
    voiceMono = 0;
#ifdef REGION_INTERNATIONAL
    vabResetWord = 0;
#endif
    vabProgramLimit = 128;
    _SsVmFlush();
}
