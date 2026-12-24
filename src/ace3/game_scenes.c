#include "common.h"
#include "ace3/scenes.h"

s32 selectStartupMenuScene(void);

SceneStep entrySteps[1] = {selectStartupMenuScene};

/* Overlay steps start at the writable data of the selected image.
 * The same load slot is reused. Only dereference a table after loading. */
GameScene gameScenes[9] = {
    {entrySteps,          -1, 0x80010000, 0x800CBFB8},
    {entrySteps,          -1, 0x80010000, 0x800CBFB8},
    {stageSceneHandlers,  -1, 0x80010000, 0x800CBFB8},
    {(SceneStep *)0x801097A8, 2, 0x800CBFE8, 0x80112E34},
    {(SceneStep *)0x800DCB00, 1, 0x800CBFE8, 0x800DDA80},
    {streamSceneHandlers, -1, 0x80010000, 0x800CBFB8},
    {menuStreamHandlers,  -1, 0x80010000, 0x800CBFB8},
    {(SceneStep *)0x8011E854, 3, 0x800CBFE8, 0x8011EAC8},
    {(SceneStep *)0x800CF2A8, 4, 0x800CBFE8, 0x800D1550}
};
