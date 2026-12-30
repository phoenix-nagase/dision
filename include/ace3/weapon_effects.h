#ifndef ACE3_WEAPON_EFFECTS_H
#define ACE3_WEAPON_EFFECTS_H

#include "common.h"
#include "ace3/structs.h"
#include "psyq/libgte.h"
#include "psyq/libgpu.h"
#include "psyq/inline_c.h"
#include "ace3/functions.h"
#include "ace3/variables.h"

typedef void (*EffectHandler)(WeaponProjectile *);

extern s32 hitSurface;
ParticlePools *particlePools;
extern EffectHandler effectPhase0[5], effectPhase1[5], effectPhase2[5];
int castSegmentAgainstObject(VECTOR *, VECTOR *, CastObjectView *, VECTOR *, u_long *);

void updateNearMissileLaunch(WeaponProjectile *projectile);
void updateFarMissileLaunch(WeaponProjectile *r);
void updateMissileLeadSlot1(WeaponProjectile *p);
void updateTerrainMissileGuidance(WeaponProjectile *p);
void updateSplittingMissileGuidance(WeaponProjectile *entry);
void updateSplitMissileChildGuidance(WeaponProjectile *p);
void handleWeaponProjectileImpact(WeaponProjectile *entry);
void updateBallisticProjectileLaunch(WeaponProjectile *entry);
void advanceTargetStrikeSubstate(WeaponProjectile *entry);
void handleFanExplosionImpact(WeaponProjectile *entry);
void emitProjectileImpactAtTarget(WeaponProjectile *entry);
void handleRingExplosionImpact(WeaponProjectile *entry);
void updateUnguidedProjectileLaunch(WeaponProjectile *entry);
void ignoreEffectPhase(WeaponProjectile *entry);

#endif
