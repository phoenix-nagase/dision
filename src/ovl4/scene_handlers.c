#include "common.h"
#include "ovl4/functions.h"

/* The resident scene descriptor at 0x800B01B4 selects this table
   while overlay 4 occupies the shared slot. */
extern int func_800CED74(void);
extern int func_800CEEFC(void);

int (*overlay4SceneHandlers[2])(void) = {
    func_800CED74, func_800CEEFC,
};
