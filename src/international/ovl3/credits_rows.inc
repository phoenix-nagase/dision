/* International stores text and image selectors in 72-byte rows. */
typedef struct {
    int font;
    char text[64];
    short x, y;
} CreditsRow;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(CreditsRow) == 72, "credit row stride on disc");
#endif

extern CreditsRow creditsRows[CREDIT_ROWS];
extern char *strcpy(char *, const char *);

void initCreditsPictures(Ovl3Records *p)
{
    u8 pad[8]; /* FAKE(pad): both releases leave eight bytes untouched above the outgoing arguments */
    int i;

    p->firstPicture = 0;
    p->lastPicture = 0;
    for (i = 0; i < CREDIT_ROWS; i++) {
        p->font[i] = creditsRows[i].font;
        strcpy(p->text[i], creditsRows[i].text);
        p->x[i] = creditsRows[i].x;
        p->y[i] = creditsRows[i].y + 680;
    }
    p->elapsed = 0;
}

/* The first two temporary rectangles are reused after DrawSync. */
extern RECT ovl3UploadRects[8];
extern short image0X, image0Y, image0W, image0H, image0ClutX, image0ClutY;
extern u_long creditsImage0Pixels[], creditsPalette0[];
extern short image1X, image1Y, image1W, image1H, image1ClutX, image1ClutY;
extern u_long creditsImage1Pixels[], creditsPalette1[];
extern short image2X, image2Y, image2W, image2H, image2ClutX, image2ClutY;
extern u_long creditsImage2Pixels[], creditsPalette2[];
extern short image3X, image3Y, image3W, image3H, image3ClutX, image3ClutY;
extern u_long creditsImage3Pixels[], creditsPalette3[];
extern short image4X, image4Y, image4W, image4H, image4ClutX, image4ClutY;
extern u_long creditsImage4Pixels[], creditsPalette4[];

#define UPLOAD_IMAGE(i, image, pixels) \
    (r[i].x = image##X, \
     r[i].y = image##Y, \
     r[i].w = image##W, \
     r[i].h = image##H, \
     LoadImage(&r[i], pixels))

void ovl3UploadImages(void)
{
    RECT *r = ovl3UploadRects;

    UPLOAD_IMAGE(0, image4, creditsImage4Pixels);
    r[1].x = image4ClutX;
    r[1].y = image4ClutY;
    r[1].w = 16;
    r[1].h = 1;
    LoadImage(&r[1], creditsPalette4);
    DrawSync(0);
    UPLOAD_IMAGE(0, image0, creditsImage0Pixels);
    UPLOAD_IMAGE(1, image1, creditsImage1Pixels);
    UPLOAD_IMAGE(2, image2, creditsImage2Pixels);
    UPLOAD_IMAGE(3, image3, creditsImage3Pixels);
    r[4].x = image0ClutX;
    r[4].y = image0ClutY;
    r[4].w = 16;
    r[4].h = 1;
    LoadImage(&r[4], creditsPalette0);
    r[5].x = image1ClutX;
    r[5].y = image1ClutY;
    r[5].w = 16;
    r[5].h = 1;
    LoadImage(&r[5], creditsPalette1);
    DrawSync(0);
    r[6].x = image2ClutX;
    r[6].y = image2ClutY;
    r[6].w = 16;
    r[6].h = 1;
    LoadImage(&r[6], creditsPalette2);
    r[7].x = image3ClutX;
    r[7].y = image3ClutY;
    r[7].w = 16;
    r[7].h = 1;
    LoadImage(&r[7], creditsPalette3);
    DrawSync(0);
}

#undef UPLOAD_IMAGE
