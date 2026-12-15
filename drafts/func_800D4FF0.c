
typedef struct {
    char f0[2];
    u8 f2;
    u8 f3;
    char f4[0x40];
    s32 f44[3];
    s16 f50;
    char f52[5];
    u8 f57;
    s32 f58;
    s32 f5C;
    s32 f60[8];
    s32 f80[3][32];
    s32 f200[32];
} Unk800DDA44;
extern Unk800DDA44 *D_800DDA44;
extern s32 func_800CCE38(void *, s32 **);

void func_800D4FF0(char *a0, s32 arg1)
{
    s32 *tab[4];
    s32 n;
    s32 i;
    s32 j;

    D_800DDA44 = (Unk800DDA44 *)func_80027410(0x280);
    strcpy(D_800DDA44->f0, "SC");
    D_800DDA44->f2 = 0x13;
    D_800DDA44->f3 = 2;
    strcpy(D_800DDA44->f4, "\203G\201[\203X\203R\203\223\203o\203b\203g\202R\201@\203G\203\214\203N\203g\203\215\203X\203t\203B\203A");
    for (i = 2; i >= 0; i--) {
        D_800DDA44->f44[i] = 0;
    }
    D_800DDA44->f50 = 1;
    strcpy(D_800DDA44->f52, "CRD0");
    D_800DDA44->f52[4] = 0;
    D_800DDA44->f57 = 0;
    D_800DDA44->f58 = 0;
    D_800DDA44->f5C = 0;
    n = func_800CCE38(a0, tab);
    D_800DDA44->f2 = n + 0x10;
    for (i = 0; i < 8; i++) {
        D_800DDA44->f60[i] = tab[0][i + 5];
    }
    for (i = 0; i < n; i++) {
        for (j = 0; j < 0x20; j++) {
            D_800DDA44->f80[i][j] = tab[i][j + 0x10];
        }
    }
    for (i = 0; i < 0x20; i++) {
        D_800DDA44->f200[i] = ((s32 *)arg1)[i];
    }
}
