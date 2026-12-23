#include "common.h"
#include "ovl3/functions.h"

/* The resident scene descriptor at 0x800B01A4 selects this table
   while overlay 3 occupies the shared slot. */
extern int func_8011BB7C(void);
extern int func_8011E744(void);

int (*overlay3SceneHandlers[2])(void) = {
    func_8011BB7C, func_8011E744,
};
