/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 184, built 0 (46 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

/* func_800616B0 is a handwritten GTE routine (mvmva + rtpt loop storing
 * three SXY/flag pairs). It cannot be expressed in C; it is linked in
 * from handwritten assembly and is intentionally not compiled here. */
