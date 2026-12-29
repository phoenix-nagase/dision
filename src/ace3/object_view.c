#include "common.h"
#include "ace3/structs.h"

ObjectPathPoint *objectPaths[4];
ObjectViewState objectViewState;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(objectPaths) == 16, "path table");
_Static_assert(sizeof(ObjectViewState) == 48, "object transform and control");
_Static_assert(__builtin_offsetof(ObjectViewState, warningFlags) == 44, "control flags");
#endif
