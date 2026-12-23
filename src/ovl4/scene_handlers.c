#include "common.h"
#include "ovl4/functions.h"

/* The resident scene descriptor at 0x800B01B4 selects this table
   while overlay 4 occupies the shared slot. */
extern int initConsoleScene(void);
extern int updateConsoleScene(void);

int (*overlay4SceneHandlers[2])(void) = {
    initConsoleScene, updateConsoleScene,
};
