#include "common.h"
#include "ace3/structs.h"

GameVoice gameVoices[24];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(GameVoice) == 20, "game voice stride");
_Static_assert(__builtin_offsetof(GameVoice, state) == 3, "allocation state");
_Static_assert(__builtin_offsetof(GameVoice, volume) == 4, "voice volume");
_Static_assert(__builtin_offsetof(GameVoice, initialVolume) == 8, "initial volume");
_Static_assert(__builtin_offsetof(GameVoice, initialNote) == 14, "initial note");
#endif
