#ifndef INTERNATIONAL_TITLE_H
#define INTERNATIONAL_TITLE_H

#include "common.h"
#include "ovl2/variables.h"
#include "ace3/resident.h"
#include "ace3/offset_list.h"
#include "ovl2/international_menu.h"

typedef struct {
    short page, step, previous, selection, choice, fA;
    u_long tables[2][16];
    u_long *ot;
    u8 buffers[2][0x4000];
    int packet;
    s32 *text, *rows;
} TitleFrame;

typedef struct {
    int flags, port0, port1;
    s32 **assets;
    int list;
} TitleLoad;

typedef struct {
    int step, card, load, language, ticks;
} TitleStart;

typedef struct {
    int step, phase, load;
} TitlePrompt;

typedef struct {
    int step, frame, ticks;
} TitleScreen;

typedef struct {
    int selection, count;
} TitleChoices;

typedef struct {
    int flags;
    short phase, step;
    int status[2];
    int port, slot, count;
} TitleCard;

typedef struct {
    int step, frame, row;
} TitleLanguage;

typedef struct {
    int step, value;
} TitleDifficulty;

#if defined(__clang__) && defined(__mips__)
_Static_assert(sizeof(TitleFrame) == 0x809C, "title frame");
_Static_assert(__builtin_offsetof(TitleFrame, packet) == 0x8090, "packet cursor");
#endif

typedef int (*TitleStep)(void);

extern TitleFrame *titleFrame;
extern TitleLoad *titleLoad;

void setSmallMenuEntryValue(int, int);
void setMenuDrawValue(int, int);
void resetMenuTrack(void);
void clearMenuLabels(void);
void initMenuSaveState(s32 *, s32 *);
void closeMenuCardEventHandles(void);
void updateMenuCardPortPolling(void);
int getMenuCardPortStatus(s32);
void enableMenuCardEvents(void);
void disableMenuCardEvents(void);
int resetMenuCardPorts(void);
int stepMenuCardRead(int, int);
void unpackMenuSaveAccount(void);
void bindMenuLabels(s32 *, s32 *);
void loadSampleBank(void *);
void setTitleList(int);
void bindTitleList(void);

extern TitleStep titleStartPage[], titleLanguagePage[], titleScreenPage[];
extern TitleStep titleChoicePage[], titleDifficultyPage[], titleCardPage[];
extern TitleStep titlePromptPage[], titleLoadSteps[];

#define DISPLAY ((GameDisplayState *)gameDisplayState)

#endif
