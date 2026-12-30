#ifndef OVL2_VARIABLES_H
#define OVL2_VARIABLES_H

/* Globals of overlay 2 (ACE.BPB entry 2), by address. */

#include "structs.h"

extern DisplayControl *displayControl;
extern Ovl2Obj **extendedSceneObjects;
extern DisplayScene *displayScene;
extern Ovl2Obj **sceneObjectSlots;
extern char *gameDisplayState;
#define OVL2_CX ((Ovl2Ctx *)gameDisplayState)
extern char *menuEffects;
extern PictureMenuState *pictureMenuState;
extern volatile int *menuGridState;
/* Read the pointer with the grid's original volatile qualification.
 * The bytes of the selected record itself are ordinary memory. */
#define MENU_GRID_SELECTION (((volatile MenuGridPrefix *)menuGridState)->selection)
extern int *menuGraphics;
#define OVL2_GS ((Ovl2Gs *)menuGraphics)
typedef struct {
    s32 group;
    u8 count;
    u8 entries[7];
} StageEntryList;

extern StageEntryList stageEntryLists[60];
extern StageEntryOptions stageEntryOptions[37];
extern u8 stageDiscMask[60];
extern Track mapTracks[64];
typedef struct {
    s16 id, passBundle6;
} MapStageAudio;
extern MapStageAudio mapStageAudio[60];
extern DiscCheck *discCheck;
extern DiscCheck discCheckState;
extern int (*discCheckSteps[4])(void *);
extern unsigned char *panelMenuState;
extern u8 *menuLists;
extern Ovl2Snd *menuSoundState;

#endif /* OVL2_VARIABLES_H */
