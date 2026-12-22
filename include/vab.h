#ifndef VAB_H
#define VAB_H

#include "types.h"

/* Boot program LIBSND state. The bank opener owns the slot transitions. */
enum { VAB_FREE = 0, VAB_READY = 1, VAB_PENDING = 2, VAB_SLOTS = 16 };

extern unsigned char vabState[];
extern unsigned int vabBodySize[];
extern unsigned short vabCount;
extern unsigned int vabSpuAddress[];

typedef struct {
    u8 priority, mode, volume, pan, center, shift, pad[16];
    s16 sample;
    u8 rest[8];
} VmTone;

typedef struct {
    s8 count, bank, note, fine, volume, pan, prog, index;
    s8 f8, f9, progVol, progPan, tone, vol, tpan, priority;
    s8 center, shift, mode, pad;
    s16 sequence, sample;
    u16 voice;
} VmState;

/* The selection view starts at bank. Key-off addresses voice directly. */
extern VmState bootVoiceState;

typedef int (*VabAllocator)(int size, int address, int bank);
extern int _SsVabOpenHeadWithMode(unsigned char *, short, VabAllocator, int);
extern void _spu_setInTransfer(int);

/* One VAB program record. Index selects a group of 16 tones. */
typedef struct {
    u8 tones, volume, f2, f3, pan, pad5[3], index, pad9[7];
} VmProgram;
extern VmProgram *D_801CEBC4;
extern u8 *D_801CEBD0;
int _SsVmVSetUp(short, short);

/* The boot voice manager advances by 54 bytes in both setup and flush. */
enum { SOUND_VOICES = 24 };
typedef struct {
    s16 f0, f2, f4;
    u16 f6;
    s16 f8;
    u8 fA, padB;
    s16 fC, fE;
    s16 sequence, f12, f14, f16, f18;
    u8 pad1A[3], f1D;
    s16 f1E, f20, f22, f24, f26;
    u8 pad28[2];
    s16 f2A, f2C, f2E, f30, f32, f34;
} SoundVoice;

extern SoundVoice soundVoices[SOUND_VOICES];
extern u16 D_801CEBF0;
extern s8 D_801CEBD4;
extern void _SsVmKeyOffNow(int);
extern u8 voiceDirty[SOUND_VOICES];
extern u16 voiceRegisters[SOUND_VOICES][8];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(SoundVoice) == 54, "voice stride");
_Static_assert(__builtin_offsetof(SoundVoice, sequence) == 16, "sequence selector");
_Static_assert(__builtin_offsetof(SoundVoice, f34) == 52, "last halfword");
#endif

#endif
