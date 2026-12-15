extern int func_800EC4EC(int, int, int, int, int);

int func_800EC6B4(int a0, int a1, int a2, int a3, int arg4, int arg5)
{
    int *t;
    int i;
    char *d;

    D_80112DFC = (char *)func_80027410(0xCDCC);
    t = (int *)func_80027338(arg4);
    d = D_80112DFC;
    *(int *)(d + 0x1A4) = t[0];
    *(int *)(d + 0x1AC) = t[2];
    for (i = 0; i < **(int **)(d + 0x1A4); i++) {
        *(int *)(*(int *)(d + 0x1A4) + i * 12 + 0xC) += t[1];
    }
    d = D_80112DFC;
    for (i = 0; i < **(int **)(d + 0x1AC); i++) {
        *(int *)(*(int *)(d + 0x1AC) + i * 4 + 0x204) += t[3];
    }
    func_800EC4EC(a0, a1, a2, a3, arg5);
    return **(int **)(D_80112DFC + 0x1A4);
}
