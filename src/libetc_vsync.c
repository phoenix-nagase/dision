#include "common.h"

/* LIBETC VSYNC.OBJ. Its two strings are arrays placed in .rodata by name:
   cc1 writes a literal under `.rdata`, which today's gas aligns to 16 bytes
   and so pads the section to 0x50, where retail's takes 0x44 and the next
   object's strings follow at once. */
/* FAKE(section): string literals go to .rdata, which today's gas pads to 16
   bytes; in .rodata these strings keep the object's 0x44 bytes of read-only data. */
static const char D_80123228[] __attribute__((section(".rodata"))) = "VSync: timeout\n";
/* FAKE(section): as above. */
static const char rcsid[] __attribute__((section(".rodata"))) =
    "$Id: intr.c,v 1.75 1997/02/07 09:00:36 makoto Exp $";

int puts(const char *s);
void ChangeClearPAD(int a);
void ChangeClearRCnt(int a, int b);
extern volatile unsigned int *D_80193530;   /* GPU status register */
extern volatile unsigned int *D_80193534;   /* root counter 1 (hblank) */
extern volatile int D_80193538;   /* hcount at the last VSync */
extern volatile int D_8019353C;   /* Vcount at the last VSync */
extern volatile int D_80194668;   /* Vcount */
static void func_8012C890(int count, int timeout);

/* VSync: mode < 0 returns the vblank count; 1 returns the hblanks since the
   last VSync; 0 waits for the next vblank and n > 1 for the nth since the
   last one, then waits out the interlaced field. Returns the hblanks. */
int VSync(int mode) {
    unsigned int status;
    int count;
    volatile int t;

    status = *D_80193530;
    do {
        t = *D_80193534;
    } while (t != *D_80193534);
    count = (t - D_80193538) & 0xFFFF;
    if (mode < 0)
        return D_80194668;
    if (mode == 1)
        return count;
    func_8012C890(mode > 0 ? D_8019353C + (mode - 1) : D_8019353C, mode > 0 ? mode - 1 : 0);
    status = *D_80193530;
    func_8012C890(D_80194668 + 1, 1);
    if ((status & 0x400000) && (int)(status ^ *D_80193530) >= 0) {
        do ; while (!((status ^ *D_80193530) & 0x80000000));
    }
    D_8019353C = D_80194668;
    do {
        D_80193538 = *D_80193534;
    } while (D_80193538 != *D_80193534);
    return count;
}

/* v_wait: waits until the vblank count reaches count, giving up (and
   reporting it) after about timeout << 15 polls. */
static void func_8012C890(int count, int timeout) {
    volatile int t;

    t = timeout << 15;
    while (D_80194668 < count) {
        if (--t == -1) {
            puts(D_80123228);
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            return;
        }
    }
}

