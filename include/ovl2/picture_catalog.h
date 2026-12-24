#ifndef OVL2_PICTURE_CATALOG_H
#define OVL2_PICTURE_CATALOG_H

#include "types.h"

typedef struct {
    short fileId, resourceId;
    u8 inputSpriteLayout, icon, category, layoutVariant;
} PictureRecord;

typedef struct {
    int pages;
    u8 arrows[16]; /* Left and right indicators for each page. */
} BriefingPages;

extern u8 pictureSelectionIds[20];
extern short briefingFileIds[6];
extern BriefingPages briefingPages[6];
extern PictureRecord pictureRecords[176];

#if defined(__clang__) && defined(__mips__)
_Static_assert(__builtin_offsetof(PictureRecord, icon) == 5, "menu icon index");
_Static_assert(sizeof(PictureRecord) == 8, "picture record stride");
_Static_assert(__builtin_offsetof(PictureRecord, category) == 6, "picture category");
_Static_assert(sizeof(BriefingPages) == 20, "briefing page set stride");
#endif

#endif
