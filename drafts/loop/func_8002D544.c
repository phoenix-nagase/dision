/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 28, built 32 (8 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "ace3/functions.h"

extern int *D_800BCE88;

int func_8002D544(void) {
    return (*(int *)(D_800BCE88 + 1) & 0xFFFFFF) != 0;
}
