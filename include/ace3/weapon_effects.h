#ifndef ACE3_WEAPON_EFFECTS_H
#define ACE3_WEAPON_EFFECTS_H

#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef void (*EffectHandler)(Unk800BD080_C8 *);

extern s32 hitSurface;
ParticlePools *particlePools;
extern EffectHandler effectPhase0[5], effectPhase1[5], effectPhase2[5];
int castSegmentAgainstObject(VECTOR *, VECTOR *, Unk8009B4EC *, VECTOR *, u_long *);

void updateNearMissileLaunch(Unk800BD080_C8 *arg0);
void updateFarMissileLaunch(Unk800BD080_C8 *r);
void updateMissileLeadSlot1(Unk800BD080_C8 *p);
void updateTerrainMissileGuidance(Unk800BD080_C8 *p);
void updateSplittingMissileGuidance(Unk800BD080_C8 *entry);
void updateSplitMissileChildGuidance(Unk800BD080_C8 *p);
void handleWeaponProjectileImpact(Unk800BD080_C8 *entry);
void updateBallisticProjectileLaunch(Unk800BD080_C8 *entry);
void advanceTargetStrikeSubstate(Unk800BD080_C8 *entry);
void handleFanExplosionImpact(Unk800BD080_C8 *entry);
void emitProjectileImpactAtTarget(Unk800BD080_C8 *entry);
void handleRingExplosionImpact(Unk800BD080_C8 *entry);
void updateUnguidedProjectileLaunch(Unk800BD080_C8 *entry);
void ignoreEffectPhase(Unk800BD080_C8 *entry);

#endif
