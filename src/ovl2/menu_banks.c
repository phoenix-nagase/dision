#include "common.h"
#include "ovl2/functions.h"

/* Entries 3 and 4 of the outer table at 0x8010B1E8. */
void (*menuBank3Steps[4])(void) = {
    func_800E6288, func_800E6334, func_800E63F4, func_800E65A4
};
void (*menuBank4Steps[2])(void) = {
    func_800E65F8, func_800E660C
};
