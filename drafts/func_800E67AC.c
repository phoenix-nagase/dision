/* Needs (not in structs.h while parked): Ovl2Cam gains char f244[0xC] at 0x244 (pad6C split), short f294, f296, f298, f29A at 0x294;
   typedef struct { char pad0[4]; u16 f4, f6; short f8, fA; } Ovl2Win;  typedef struct { Ovl2Win *f0; char pad4[0x1010]; } Ovl2WinRow;
   extern int *D_800BCE58; extern void updateCameraPose(Ovl2Cam_28 *); The three-argument call below leaves center X in a3. The resident renderer writes through a3. Do not run on host. */
void func_800E67AC(void)
{
    Ovl2Cam *c;
    Ovl2Win *w;
    u_long *p;
    u_long *q;
    int x, y;
    u16 a, b;

    updateCameraPose(((Ovl2Cam *)D_800BCE54)->f28);
    func_800A7448(&((Ovl2Cam *)D_800BCE54)->f2C, &((Ovl2Cam *)D_800BCE54)->f4C);
    w = *(Ovl2Win **)((int)D_800BCE58 + ((OVL2_CX->f4 * 1029) << 2));
    x = w->f8;
    y = w->fA;
    a = w->f4;
    b = w->f6;
    c = (Ovl2Cam *)D_800BCE54;
    p = (u_long *)c->f14;
    c->f14 += 0xC;
    c->f294 = x;
    c->f296 = y;
    c->f298 = x + ((short)a >> 1);
    c->f29A = y + ((short)b >> 1);
    p[2] = 0;
    p[1] = (c->f296 << 11) | c->f294 | 0xE5000000;
    addPrim(((u_long *)c->f10) + 1, p);
    q = func_80068334(c->f244, (u_long *)c->f10 + 1, (u_long *)c->f14);
    c = (Ovl2Cam *)D_800BCE54;
    x = c->f298;
    y = c->f29A;
    c->f14 = (int)q + 0xC;
    q[2] = 0;
    q[1] = (y << 11) | x | 0xE5000000;
    addPrim(((u_long *)c->f10) + 0xFFF, q);
}
