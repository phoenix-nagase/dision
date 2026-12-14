#include "common.h"

/* LIBETC VSYNC.OBJ. Its two strings are arrays placed in .rodata by name:
   cc1 writes a literal under `.rdata`, which today's gas aligns to 16 bytes
   and so pads the section to 0x50, where retail's takes 0x44 and the next
   object's strings follow at once. */
/* FAKE(section): string literals go to .rdata, which today's gas pads to 16
   bytes; in .rodata these strings keep the object's 0x44 bytes of read-only data. */
static const char D_80024AE4[] __attribute__((section(".rodata"))) = "VSync: timeout\n";
/* FAKE(section): as above. */
static const char rcsid[] __attribute__((section(".rodata"))) =
    "$Id: intr.c,v 1.75 1997/02/07 09:00:36 makoto Exp $";

int puts(const char *s);
void ChangeClearPAD(int a);
void ChangeClearRCnt(int a, int b);
extern volatile unsigned int *D_800B503C;   /* GPU status register */
extern volatile unsigned int *D_800B5040;   /* root counter 1 (hblank) */
extern volatile int D_800B5044;   /* hcount at the last VSync */
extern volatile int D_800B5048;   /* Vcount at the last VSync */
extern volatile int D_800B6174;   /* Vcount */
static void func_800A2210(int count, int timeout);

/* VSync: mode < 0 returns the vblank count; 1 returns the hblanks since the
   last VSync; 0 waits for the next vblank and n > 1 for the nth since the
   last one, then waits out the interlaced field. Returns the hblanks. */
int VSync(int mode) {
    unsigned int status;
    int count;
    volatile int t;

    status = *D_800B503C;
    do {
        t = *D_800B5040;
    } while (t != *D_800B5040);
    count = (t - D_800B5044) & 0xFFFF;
    if (mode < 0)
        return D_800B6174;
    if (mode == 1)
        return count;
    func_800A2210(mode > 0 ? D_800B5048 + (mode - 1) : D_800B5048, mode > 0 ? mode - 1 : 0);
    status = *D_800B503C;
    func_800A2210(D_800B6174 + 1, 1);
    if ((status & 0x400000) && (int)(status ^ *D_800B503C) >= 0) {
        do ; while (!((status ^ *D_800B503C) & 0x80000000));
    }
    D_800B5048 = D_800B6174;
    do {
        D_800B5044 = *D_800B5040;
    } while (D_800B5044 != *D_800B5040);
    return count;
}

/* v_wait: waits until the vblank count reaches count, giving up (and
   reporting it) after about timeout << 15 polls. */
static void func_800A2210(int count, int timeout) {
    volatile int t;

    t = timeout << 15;
    while (D_800B6174 < count) {
        if (--t == -1) {
            puts(D_80024AE4);
            ChangeClearPAD(0);
            ChangeClearRCnt(3, 0);
            return;
        }
    }
}

