#include "common.h"
#include "ace3/structs.h"

InputSpriteState inputState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(InputSpriteState) == 0x20, "inputState extent");
#endif
