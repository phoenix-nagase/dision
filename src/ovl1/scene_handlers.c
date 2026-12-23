#include "common.h"
#include "ovl1/functions.h"

/* The resident scene descriptor at 0x800B0174 selects this table
   while overlay 1 occupies the shared slot. */
extern int func_800CCE98(void);
extern int func_800CD07C(void);
extern int func_800CC5D8(void);
extern int func_800CC764(void);

int (*overlay1SceneHandlers[4])(void) = {
    func_800CCE98, func_800CD07C, func_800CC5D8, func_800CC764,
};
