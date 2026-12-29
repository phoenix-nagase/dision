#ifndef ACE3_HUD_RENDER_H
#define ACE3_HUD_RENDER_H

#include "common.h"
#include "ace3/structs.h"
#include "ace3/chase_view.h"
#include "ace3/hud_tables.h"
#include "ace3/variables.h"
#include "ace3/functions.h"
#include "psyq/libgpu.h"

#define setRGB0(p, _r0, _g0, _b0) ((p)->r0 = (_r0), (p)->g0 = (_g0), (p)->b0 = (_b0))

extern ParticlePools *particlePools;

s32 getPlayerWeaponOverride(void);
void resetPanelTransition(void);
void resetPanelPortrait(void);
void resetPanelSelection(void);
void clearHudCueMessage(void);

#endif
