#include "common.h"
#include "ace3/resident.h"
#include "ace3/offset_list.h"

#define ULZ_MAGIC 0x1A7A6C55

extern s32 func_800AFD08(s32, s32 *);
extern void uploadTimAt(u_long *, short, short, short, short);

typedef struct {
    s32 **images;
    int count;
    s32 *buffer;
    int fC;
#ifdef REGION_USA
    int f10;
#endif
    int perFrame, next;
#ifdef REGION_USA
    int parity;
#endif
} MenuTimBatch;

#if defined(__clang__) && defined(__mips__)
#ifdef REGION_USA
_Static_assert(sizeof(MenuTimBatch) == 0x20, "US TIM batch");
#else
_Static_assert(sizeof(MenuTimBatch) == 0x18, "European TIM batch");
#endif
#endif

extern MenuTimBatch *menuTimBatch;

void initMenuTimBatch(s32 *list, int unused, int perFrame)
{
    menuTimBatch->count = *list;
    menuTimBatch->images = relocateOffsetList(list);
    /* Mark the arena here. Each compressed image returns the next free address. */
    menuTimBatch->buffer = allocResidentBytes(4);
    menuTimBatch->perFrame = perFrame;
    menuTimBatch->next = 0;
#ifdef REGION_USA
    menuTimBatch->parity = 0;
#endif
}

static inline int finishMenuTimBatch(void)
{
    setResidentArenaCursor((u32)menuTimBatch->buffer);
#ifdef REGION_USA
    DrawSync(0);
#endif
    return 1;
}

int stepMenuTimBatch(void)
{
    s32 *p = menuTimBatch->buffer;
    int i;

    for (i = menuTimBatch->next; i < menuTimBatch->next + menuTimBatch->perFrame; i++) {
        s32 *src;

        if (i >= menuTimBatch->count)
            return finishMenuTimBatch();
        src = menuTimBatch->images[i];
        if (*src == ULZ_MAGIC) {
            s32 *end = (s32 *)func_800AFD08((s32)src, p);

            uploadTim(p);
            p = end;
        } else if (*src == 0x10) {
            uploadTim(src);
            DrawSync(0);
        }
    }
    if (i < menuTimBatch->count) {
        menuTimBatch->next += menuTimBatch->perFrame;
#ifdef REGION_USA
        menuTimBatch->parity ^= 1;
#endif
        return 0;
    }
    return finishMenuTimBatch();
}

void uploadMenuTim(s32 **list, int index, int bytes, RECT *clear, int sync)
{
    s32 *tim = list[index];

    if (clear)
        ClearImage2(clear, 0, 0, 0);
    if (*tim == ULZ_MAGIC) {
        menuTimBatch->buffer = allocResidentBytes(bytes);
        func_800AFD08((s32)tim, menuTimBatch->buffer);
        uploadTim(menuTimBatch->buffer);
    } else {
        uploadTim(tim);
    }
    if (sync == 1)
        DrawSync(0);
    setResidentArenaCursor((u32)menuTimBatch->buffer);
}

void uploadMenuTimAt(s32 **list, int index, int bytes, RECT *clear,
                     short x, short y, short clutX, short clutY, int sync)
{
    s32 *tim = list[index];

    if (clear)
        ClearImage2(clear, 0, 0, 0);
    if (*tim == ULZ_MAGIC) {
        menuTimBatch->buffer = allocResidentBytes(bytes);
        func_800AFD08((s32)tim, menuTimBatch->buffer);
        uploadTimAt((u_long *)menuTimBatch->buffer, x, y, clutX, clutY);
    } else {
        uploadTimAt((u_long *)tim, x, y, clutX, clutY);
    }
    if (sync == 1)
        DrawSync(0);
    setResidentArenaCursor((u32)menuTimBatch->buffer);
}
