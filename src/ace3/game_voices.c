#include "common.h"
#include "ace3/structs.h"

GameVoice gameVoices[24];

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(GameVoice) == 20, "game voice stride");
_Static_assert(__builtin_offsetof(GameVoice, state) == 3, "allocation state");
_Static_assert(__builtin_offsetof(GameVoice, x) == 4, "left volume");
#endif
