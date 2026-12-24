int func_800DBAEC(unsigned char *p)
{
    int f, t;

    if (gameDisplayState[0x39C] == 1) {
        p[0] = 0;
    } else {
        p[0] = 1;
    }
    f = *(int *)(gameDisplayState + 0x120);
    if (f & 1) {
        if (f & 2) {
            p[1] = 0;
        } else {
            p[1] = 1;
        }
    } else {
        p[1] = 2;
    }
    t = (unsigned char)gameDisplayState[0x95A];
    if (t == 0) {
        p[2] = 0;
    } else if (t == 1) {
        p[2] = t;
    }
    p[3] = 0;
    resetDrawSlotOffset(2, 0x10);
    setActiveDrawSlotMask(2, 0x10000);
    t = p[3];
    if (t == 0) {
        ((char *)menuGridState[0x17])[0x32] = p[0];
    } else if (t == 1) {
        ((char *)menuGridState[0x17])[0x32] = p[1] + 2;
    } else if (t == 2) {
        ((char *)menuGridState[0x17])[0x32] = p[2] + 5;
    }
    ((char *)menuGridState[0x17])[0x33] = 0;
    ((char *)menuGridState[0x17])[0x34] = p[0];
    ((char *)menuGridState[0x17])[0x35] = p[1];
    ((char *)menuGridState[0x17])[0x36] = p[2];
    t = p[3];
    ((char *)menuGridState[0x17])[0x37] = t;
    return 1;
}
