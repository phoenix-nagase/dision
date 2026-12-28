#include "common.h"

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libc2_setjmp", setjmp); /* HASM: save caller registers into the jump buffer */

INCLUDE_ASM("asm/jpn1/main/nonmatchings/libc2_setjmp", longjmp); /* HASM: restore the stack and return through the saved address */
