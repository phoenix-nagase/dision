#ifndef INTERNATIONAL_CARD_PAGE_H
#define INTERNATIONAL_CARD_PAGE_H

#include "types.h"

typedef struct {
    int result, flags;
    short phase, step;
    int status[2], port, slot;
    int fade, slide, delay, choice;
} MenuCardPage;

typedef int (*MenuPageStep)(void);

#if defined(__clang__)
_Static_assert(sizeof(MenuCardPage) == 0x2C, "card page state");
_Static_assert(__builtin_offsetof(MenuCardPage, slot) == 0x18, "selected slot");

#endif

extern MenuPageStep *menuCardHandlers[];
extern MenuCardPage *menuCardPage;

#endif
