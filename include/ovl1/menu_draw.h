#ifndef OVL1_MENU_DRAW_H
#define OVL1_MENU_DRAW_H

#include "ovl1/structs.h"

extern u8 menuGlyphWidths3[96];
extern u8 menuGlyphWidths4[96];
extern MenuDiscCheck *menuDiscCheck;
extern s32 (*menuDrawFilters[4])(void);

/* The dispatcher consumes the opcode. Each writer returns the next opcode. */
typedef void *(*MenuCommandHandler)(void *, u_long *, TitlePageSlot *);
extern MenuCommandHandler menuCommandHandlers[7];
extern Ovl1Handler menuPageCallbacks[32];

void *appendMenuTile(void *command, u_long *ot, TitlePageSlot *o);
void *appendMenuSprite(void *command, u_long *ot, TitlePageSlot *o);
void *appendMenuTexturePageMode(void *command, u_long *ot, TitlePageSlot *o);
void *appendMenuTexturedQuad(void *command, u_long *ot, TitlePageSlot *o);
void *appendMenuDrawArea(void *command, u_long *ot, TitlePageSlot *o);
void *setMenuDrawState(void *command, u_long *ot, TitlePageSlot *o);
void *appendMenuLine(void *command, u_long *ot, TitlePageSlot *o);

#endif
