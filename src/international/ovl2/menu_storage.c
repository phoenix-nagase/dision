#include "common.h"
#include "ovl2/international_menu.h"
#include "ovl2/international_draw.h"
#include "ovl2/international_card.h"
#include "ovl2/international_storage.h"
#include "ovl2/international_menu_page1.h"
#include "ovl2/international_controls.h"
#include "ovl2/international_card_page.h"
#include "ovl2/international_pages.h"
#include "ovl2/international_equipment.h"

/* The linker places each page's workspace on an eight-byte boundary. */
#define PAGE_START __attribute__((aligned(8)))

InternationalMenuAudio menuAudioStorage = {0};
MenuLabels menuLabelStorage = {0};
MenuPanel menuPanelStorage = {0};
MenuResultPage menuResultStorage PAGE_START = {0};
ReplayData *menuResultReplay = 0;
MenuLoadPage menuPage14State = {0};
MenuLoadPage menuPage15State = {0};
MenuLoadPage menuPage13State = {0};
MenuPage0 menuPage0State = {0};
MenuCardPage menuCardPageState = {0};
MenuPage2 menuEquipmentState PAGE_START = {0};
MenuPage3 menuPage3State = {0};
MenuPage7 menuPage7State PAGE_START = {0};
MenuPage12 menuRewardState PAGE_START = {0};
MenuPage10 menuChoiceGridState PAGE_START = {0};
MenuDifficultyPage menuDifficultyState PAGE_START = {0};
MenuPage5 menuMissionListState PAGE_START = {0};
MenuControls menuControlsState = {0};

int menuOptionPhase = 0;
int menuOptionOffset = 0;
int menuOptionStep = 0;
int menuOptionBrowsing = 0;
int menuOptionIndex = 0;
int menuScreenPhase PAGE_START = 0;
int menuPreviousX = 0;
int menuPreviousY = 0;
int menuBarsPhase PAGE_START = 0;
int menuLanguageFlash PAGE_START = 0;
int menuLanguageOriginal = 0;
int menuLanguageRow = 0;
int menuLanguagePhase = 0;
int menuGameFlash = 0;
u8 menuOldFirst = 0;
u8 menuOldRadar = 0;
int menuOptionSlides[6] = {0};
u8 menuGameFirst = 0;
int menuGameRow = 0;
u8 menuOldInput = 0;
u8 menuGameRadar = 0;
int menuGamePhase = 0;
u8 menuGameInput = 0;
int menuCdMeter PAGE_START = 0;
u8 *menuAudioFlags = 0;
u8 *menuVoiceVolume = 0;
int menuSoundPhase = 0;
u8 *menuCdVolume = 0;
int menuSoundMono = 0;
int menuSoundRow = 0;
u8 menuOldVoice = 0;
u8 menuOldCd = 0;
u8 menuOldMono = 0;
char *menuEffects PAGE_START = 0;
MenuPage1 menuPage1State PAGE_START = {0};
MenuDrawScript *menuDrawScript PAGE_START = 0;
MenuDrawState *menuDrawState = 0;
