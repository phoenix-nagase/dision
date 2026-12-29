#include "common.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_draw.h"
#include "ovl2/international_card.h"
#include "ovl2/international_storage.h"
#include "ovl1/international_title.h"

/* The linker places each page's workspace on an eight-byte boundary. */
#define PAGE_START __attribute__((aligned(8)))

TitleLoad titleLoadState = {0};
/* These zeroed records occupy space in the overlay image. The card header
 * and TIM transfer state have different sizes on the two releases. */
MenuSaveState menuCardStorage PAGE_START = {0};
MenuTimBatch menuTimStorage = {0};
InternationalMenuAudio menuAudioStorage = {0};
MenuLabels menuLabelStorage = {0};

TitleStart titleStartState = {0};
TitlePrompt titlePromptState PAGE_START = {0};
TitleLanguage titleLanguageState PAGE_START = {0};
TitleScreen titleScreenState PAGE_START = {0};
TitleChoices titleChoiceState PAGE_START = {0};
TitleDifficulty titleDifficultyState = {0};
TitleCard titleCardState = {0};
MenuDrawScript *menuDrawScript PAGE_START = 0;
MenuDrawState *menuDrawState = 0;
