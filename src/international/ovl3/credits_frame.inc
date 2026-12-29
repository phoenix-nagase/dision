extern int measureCreditsText(int, char *);
#ifdef REGION_USA
/* The shared menu renderer passes its packet cursor as a PSX word. */
extern int drawMenuText(int, char *, u_long *, int, int, int, int);
#define drawCreditsText(font, text, ot, packet, x, y, color) \
    ((u_long *)drawMenuText(font, text, ot, (int)(packet), x, y, color))
#else
extern u_long *drawMenuText(int, char *, u_long *, u_long *, int, int, int);
#define drawCreditsText drawMenuText
#endif

extern const char creditsCaptions[12];
extern const char creditsEndFirst[24];
extern const char creditsEndSecond[20];
extern const char creditsOpening[25];

/* Copy the disc string including its terminator, then clear the rest of the local array. */
#define COPY_CAPTION(buf, src) { \
    memcpy(buf, src, sizeof(src)); \
    memset(buf + sizeof(src), 0, sizeof(buf) - sizeof(src)); \
}

#define CREDIT_GREY(g) (((g) << 16) | ((g) << 8) | (g))
#define CREDIT_DRAW(text, x, y, color) \
    ovl3Display->cursor = drawCreditsText(CREDIT_FONT, text, ovl3Display->curOt, ovl3Display->cursor, x, y, color)
#define CREDIT_CAPTION(text, y, color) { \
    int width = measureCreditsText(CREDIT_FONT, text); \
    CREDIT_DRAW(text, 160 - width / 2, y, color); \
}

/* The PSX keeps the page pointer in t2 across the shared tag link. */
#define CREDIT_LOGO(color) { \
    u_long *p = ovl3Display->cursor; \
    SPRT *sprite = (SPRT *)p; \
    p[1] = 0x66000000 | (color); \
    *(u_long *)&sprite->x0 = (250 << 16) | 96; \
    *(u_long *)&sprite->u0 = 0xF34880; \
    *(u_long *)&sprite->w = (32 << 16) | 128; \
    sprite->tag = *ovl3Display->curOt | 0x04000000; \
    *ovl3Display->curOt = (u_long)sprite << 8 >> 8; \
    p += 5; \
    setlen(p, 1); \
    p[1] = 0xE100023E; \
    addPrim(ovl3Display->curOt, p); \
    p += 2; \
    ovl3Display->cursor = p; \
}

int drawMovieFrame(int unused)
{
    u_long *base;
    MovieStreamState *stream;

    if (movieStreamState->pendingTransition != 0) {
        if (movieStreamState->pendingTransition == 1) {
            movieStreamState->displayBank ^= 1;
            movieStreamState->pictureIndex++;
        } else {
            movieStreamState->displayBank = 0;
            movieStreamState->pictureIndex = 0;
            movieStreamState->entriesActive = 1;
            ovl3Display->start = gameDisplayState->presentationCount;
        }
        stream = movieStreamState;
        stream->pendingTransition = 0;
        stream->pictureTicks = 0;
        movieStreamState->entryIndex = 0;
        movieStreamState->effectKind = 0;
    }
    if (movieStreamState->entriesActive == 1) {
        int start, now;
        Ovl3State *movie;
        GameDisplayState *display;
        /* FAKE(asm): keep the start frame in a2 until the second clock read.
         * The PSX moves it to a3 before loading the ordering table into a2. */
        register int firstFrame __asm__("$6");

        movie = ovl3Display;
        display = gameDisplayState;
        now = display->presentationCount;
        firstFrame = movie->start;
        movie->marker.elapsed = now - firstFrame;
        now = display->presentationCount;
        __asm__("" : "=r"(firstFrame) : "0"(firstFrame), "r"(now));
        start = firstFrame;
        ovl3Display->records.elapsed = now - start;
        ovl3Display->cursor = drawCreditsStreamEntry(movieStreamState, ovl3Display->cursor, ovl3Display->curOt, start);
        base = drawCreditsMarkerTrail(&ovl3Display->marker, ovl3Display->curOt, ovl3Display->cursor);
        ovl3Display->cursor = base;
        if (ovl3Display->records.y[CREDIT_CENTER] >= 190) {
            ovl3Display->cursor = drawScrollingPictures(&ovl3Display->records, ovl3Display->curOt, base);
        } else {
            /* Four separate 256-byte slots. The opening caption reuses the
             * first slot after this block. */
            char heading[256], fade[256], first[256], second[256];

            if (movieStreamState->pictureIndex < CREDITS_LAST_FRAME) {
                int rgb;

                COPY_CAPTION(heading, creditsCaptions);
                rgb = 0x808080;
                CREDIT_CAPTION(heading, 190, rgb);
                CREDIT_LOGO(rgb);
            } else if (movieStreamState->pictureTicks < 128) {
                u8 g;
                int rgb;

                COPY_CAPTION(fade, creditsCaptions);
                g = 128 - movieStreamState->pictureTicks;
                rgb = CREDIT_GREY(g);

                CREDIT_CAPTION(fade, 190, rgb);
                CREDIT_LOGO(rgb);
            } else {
                int tick, rgb;
                u8 g;

                COPY_CAPTION(first, creditsEndFirst);
                COPY_CAPTION(second, creditsEndSecond);
                tick = movieStreamState->pictureTicks;
                if ((u32)(tick - 200) < 64)
                    g = (tick - 200) * 2;
                else if ((u32)(tick - 264) < 636)
                    g = 128;
                else if ((u32)(tick - 900) < 64)
                    g = 128 - (tick - 900) * 2;
                else
                    g = 0;
                rgb = CREDIT_GREY(g);
                /* Both strings are measured even though their positions are fixed. */
                measureCreditsText(CREDIT_FONT, first);
                CREDIT_DRAW(first, 80, CREDITS_PAGE_HEIGHT - 16, rgb);
                measureCreditsText(CREDIT_FONT, second);
                CREDIT_DRAW(second, 94, CREDITS_PAGE_HEIGHT + 20, rgb);
            }
        }
        if (movieStreamState->pictureIndex == 0 && movieStreamState->pictureTicks < 128) {
            char intro[256];
            u8 g;
            int rgb;

            COPY_CAPTION(intro, creditsOpening);
            g = 128 - movieStreamState->pictureTicks;
            rgb = CREDIT_GREY(g);
            CREDIT_CAPTION(intro, CREDITS_PAGE_HEIGHT, rgb);
        }
    } else {
        char intro[256];

        COPY_CAPTION(intro, creditsOpening);
        if ((u32)(movieStreamState->pictureTicks - 150) < 128) {
            u8 g = movieStreamState->pictureTicks - 150;
            int rgb = CREDIT_GREY(g);
            CREDIT_CAPTION(intro, CREDITS_PAGE_HEIGHT, rgb);
        } else if (movieStreamState->pictureTicks >= 278) {
            int rgb = 0x808080;
            CREDIT_CAPTION(intro, CREDITS_PAGE_HEIGHT, rgb);
        } else {
            /* The black opening caption uses y = 256 on both discs. */
            CREDIT_CAPTION(intro, 256, 0);
        }
    }
    consumeCreditsChunk(movieStreamState);
    movieStreamState->pictureTicks++;
    return movieStreamState->stopRequested == 1;
}

#undef CREDIT_LOGO
#undef CREDIT_CAPTION
#undef CREDIT_DRAW
#undef CREDIT_GREY
#undef COPY_CAPTION
