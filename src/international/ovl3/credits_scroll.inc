extern int measureCreditsText(int, char *);
extern u_long *drawMenuText(int, char *, u_long *, u_long *, int, int, int);
#ifdef REGION_USA
#define CREDIT_FONT 22
#define CREDIT_LIMIT 489
#else
#define CREDIT_FONT 21
#define CREDIT_LIMIT 521
#endif
#define CREDIT_CENTER (CREDIT_ROWS - 2)
#define CREDIT_IMAGE(x, width, height, tex, mode) { \
    u16 y = p->y[i]; \
    q[1] = 0x66808080; \
    q[2] = ((u32)y << 16) | (x); \
    q[3] = (tex); \
    q[4] = ((height) << 16) | (width); \
    *q = *ot | 0x04000000; \
    *ot = (u_long)q << 8 >> 8; \
    q += 5; \
    setlen(q, 1); \
    q[1] = (mode); \
    addPrim(ot, q); \
    q += 2; \
}

u_long *drawScrollingPictures(Ovl3Records *p, u_long *ot, u_long *prim)
{
    int i;
    u8 step;
    u_long *q;

    ovl3ScrollStep = 0x202;
    step = *(u8 *)&ovl3ScrollStep;
    q = prim;
    /* US locks the scroll to the parity of the starting frame. */
    for (i = p->firstPicture; i < CREDIT_ROWS; i++) {
#ifdef REGION_USA
        int start = ovl3Display->start;
#endif
        int period = 2; /* FAKE(var): retain the signed division in the PSX loop */
#ifdef REGION_USA
        if (p->elapsed % period == (start % 2 == 1))
#else
        if (p->elapsed % period == 0)
#endif
            p->y[i] -= step;
    }
    for (i = p->firstPicture; i < CREDIT_ROWS; i++) {
        if (p->y[i] >= CREDIT_LIMIT)
            break;
        p->lastPicture = i;
    }
    for (i = 0; i < p->lastPicture; i++) {
#ifdef REGION_USA
        int limit = -8;
        switch (p->font[i]) {
        case 2: limit -= 204; break;
        case 3: limit -= 72; break;
        case 4: limit -= 24; break;
        case 5: limit -= 32; break;
        default: limit -= 24; break;
        }
        if (p->y[i] > limit)
#else
        if (p->y[i] >= -211)
#endif
            break;
        p->firstPicture = i + 1;
    }
    for (i = p->firstPicture; i <= p->lastPicture; i++) {
        switch (p->font[i]) {
        case 0:
            if (i != CREDIT_CENTER)
                q = drawMenuText(CREDIT_FONT, p->text[i], ot, q, 48, p->y[i], 0x808080);
            else
                q = drawMenuText(CREDIT_FONT, p->text[CREDIT_CENTER], ot, q,
                                 160 - measureCreditsText(CREDIT_FONT, p->text[CREDIT_CENTER]) / 2,
                                 p->y[CREDIT_CENTER], 0x808080);
            break;
        case 1:
            q = drawMenuText(CREDIT_FONT - 1, p->text[i], ot, q, 64, p->y[i], 0x808080);
            break;
        case 2:
            CREDIT_IMAGE(116, 88, 204, 0xF00000, 0xE100023E);
            break;
        case 3:
            CREDIT_IMAGE(124, 72, 72, 0xF30080, 0xE100023E);
            break;
        case 4:
            CREDIT_IMAGE(64, 192, 24, 0xF20040, 0xE100023D);
            break;
        case 5:
            CREDIT_IMAGE(96, 128, 32, 0xF34880, 0xE100023E);
            break;
        }
    }
    return q;
}

#undef CREDIT_IMAGE
