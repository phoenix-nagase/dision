#include "common.h"
#include "ace3/scenes.h"

s32 selectStartupMenuScene(void);

SceneStep entrySteps[1] = {selectStartupMenuScene};

/* Overlay steps start at the writable data of the selected image.
 * The same load slot is reused. Only dereference a table after loading. */
#ifdef REGION_JPN
#define RESIDENT_END 0x800CBFE8
#define OVERLAY_BASE 0x800CC018
#define TITLE_SCENE   {(SceneStep *)0x800DCB1C, 1, OVERLAY_BASE, 0x800DDAA0}
#define MENU_SCENE    {(SceneStep *)0x8010984C, 2, OVERLAY_BASE, 0x80112ED8}
#define CREDITS_SCENE {(SceneStep *)0x8011E884, 3, OVERLAY_BASE, 0x8011EAF8}
#define CONSOLE_SCENE {(SceneStep *)0x800CF2F0, 4, OVERLAY_BASE, 0x800D1598}
#else
#define RESIDENT_END 0x800CBFB8
#define OVERLAY_BASE 0x800CBFE8
#define TITLE_SCENE   {(SceneStep *)0x800DCB00, 1, OVERLAY_BASE, 0x800DDA80}
#define MENU_SCENE    {(SceneStep *)0x801097A8, 2, OVERLAY_BASE, 0x80112E34}
#define CREDITS_SCENE {(SceneStep *)0x8011E854, 3, OVERLAY_BASE, 0x8011EAC8}
#define CONSOLE_SCENE {(SceneStep *)0x800CF2A8, 4, OVERLAY_BASE, 0x800D1550}
#endif

GameScene gameScenes[9] = {
    {entrySteps,          -1, 0x80010000, RESIDENT_END},
    {entrySteps,          -1, 0x80010000, RESIDENT_END},
    {stageSceneHandlers,  -1, 0x80010000, RESIDENT_END},
    MENU_SCENE,
    TITLE_SCENE,
    {streamSceneHandlers, -1, 0x80010000, RESIDENT_END},
    {menuStreamHandlers,  -1, 0x80010000, RESIDENT_END},
    CREDITS_SCENE,
    CONSOLE_SCENE
};
