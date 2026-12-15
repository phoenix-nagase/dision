/* z-ai/glm-5.3-flash, round 1 of 4: size differs: retail 140, built 144 (22 word(s) differ word by word) */
#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

extern u_long **D_800BD050;
extern char D_800BCDC4[];
extern int *D_800BCDA0;
extern int func_8002CC44(int, int, int);

int func_8005B5BC(void) {
    RECT rect;

    func_8002C6A8(0, 0);
    rect.w = 0x140;
    rect.h = 0x1E0;
    rect.x = 0;
    rect.y = 0;
    ClearImage(&rect, 0, 0, 0);
    LoadImage((RECT *)D_800BCDC4, D_800BD050[22]);
    if (D_800BCDA0[1] != 0) {
        func_8002CC44(0xFF, 0, 0);
    }
    return 1;
}
