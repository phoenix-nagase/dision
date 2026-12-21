#include "common.h"
#include "structs.h"
#include "ovl3/structs.h"
#include "ovl3/functions.h"
#include "psyq/libgpu.h"

/* The whole of the overlay's state block, of which Ovl3State names the start. */
typedef struct {
    int state;
    void *f4;
    void *f8;
    char padC[0x48];
    short width;
    short height;
    int f58;
    int f5C;
    u_long *f60;
    u_long *f64;
    int f68;
    char f6C[0x2E8];
    char f354[0x153C];
    int f1890;
} Ovl3Block;

extern Ovl3Block *D_800BD050;
extern Unk800BCE60 *D_800BCE60;
extern Unk800BCE48 *D_800BCE48;
extern short *D_800BCD94;
extern void *func_80027410(int);
extern int func_800A84A0(RECT *, u_long *);
extern int func_800A8318(RECT *, u_char, u_char, u_char);
extern void func_8011B328(void *);
extern void func_8011B39C(void *);

int func_8011BB7C(void)
{
    Unk800BCE48 *flags;

    if (D_800BCE60->f4 == 0)
        return 0;
    flags = D_800BCE48;
    flags->f10 = 0;
    flags->f4 = 1;
    flags->f14 = 0;
    D_800BCE48->f11 = 0;
    D_800BCE48->f12 = 0;
    D_800BCE48->f0 |= 9;
    D_800BCE60->f0 |= 0x10000000;
    D_800BD050 = func_80027410(sizeof(Ovl3Block));
    D_800BD050->f4 = func_80027410(0x2000);
    D_800BD050->f8 = func_80027410(0x2000);
    D_800BD050->width = 0x140;
    D_800BD050->state = 0;
    D_800BD050->height = 0xF0;
    D_800BD050->f58 = D_800BCD94[0x78];
    D_800BD050->f5C = 0;
    {
        RECT rect = { 0x140, 0, 0xA0, 0x200 };
        RECT clear;

        D_800BD050->f60 = func_80027410(0x28000);
        func_800A84A0(&rect, D_800BD050->f60);
        rect.x = 0x1E0;
        rect.y = 0x100;
        rect.w = 0x60;
        rect.h = 0x100;
        D_800BD050->f64 = func_80027410(0xC000);
        func_800A84A0(&rect, D_800BD050->f64);
        clear.x = 0;
        clear.y = 0;
        clear.w = 0x1E0;
        clear.h = 0xF0;
        func_800A8318(&clear, 0, 0, 0);
        clear.x = 0;
        clear.y = 0x100;
        func_800A8318(&clear, 0, 0, 0);
    }
    DrawSync(0);
    ovl3UploadImages();
    D_800BD050->f1890 = D_800BCE60->f24;
    D_800BD050->f68 = 1;
    func_8011B328(D_800BD050->f6C);
    func_8011B39C(D_800BD050->f354);
    return 0x04000000;
}
