extern void func_80108478(int);

void func_801093E8(void)
{
    char *s0;
    int *rec;
    int *t, *pp;
    int i;
    int a;
    char *w;

    if (D_80112C08[*(unsigned char *)(D_80112E30 + 0x4000)].f4 == 0) {
        D_80112DDC[1] = 5;
        func_80108478(0);
        return;
    }
    if (*(int *)(D_800BCE60 + 0x44) == 0) {
        a = D_800BCE50->f60;
        *(int *)(D_80112E30 + 0x4004) = a;
        rec = (int *)relocateOffsetList(a);
        s0 = (char *)D_800BCE50;
        i = 0;
        func_80027538(rec[3]);
        func_800ECE38(rec[2], 0x10000);
        func_80027538(rec[2]);
        t = (int *)func_80027410(0x10000);
        func_800AFD08(rec[0], (int)t);
        *(int *)(s0 + 8) = relocateOffsetList((int)t);
        pp = (int *)(s0 + 8);
        if (*t > 0) {
            do {
                a = *(int *)(*pp + (i << 2));
                func_80027380((void *)a, (void *)(a + 4), 6);
                i++;
            } while (i < *t);
        }
        w = D_800BCE5C;
        pp[1] = rec[1];
        *(int *)(*(char **)(D_800BCE54 + 0x250) + 0xC) = *(int *)((char *)D_800BCE50 + 8);
        **(int **)w |= 0x1C000;
        **(int **)((char *)w + 8) = 0;
        D_80112DDC[1] = 5;
    }
}
