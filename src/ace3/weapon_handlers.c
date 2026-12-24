#include "common.h"

void fireGun1(void);
void fireGun2(void);
void fireGun3(void);
void fireGun4(void);
void fireGun5(void);
void fireGun6(void);

void fireStandardPlayerMissile(char *);
void firePlayerQuickLaunchMissile(char *);
void firePlayerTerrainGuidedMissile(char *);
void firePlayerSplittingMissile(char *);
void firePlayerBoostedAreaProjectile(char *);
void firePlayerWideAreaProjectileWithTrail(char *);
void firePlayerDelayedTargetStrike(char *);
void firePlayerUnguidedProjectile(char *);
void firePlayerBallisticAreaProjectile(char *);
void firePlayerMissileWithParticleTrail(char *);
void firePlayerQuickTargetStrike(char *);

s16 weaponCapacities[14] = {0, 4, 6, 2, 2, 2, 1, 1, 4, 4, 4, 1, 12, 0};

void (*gunHandlers[7])(void) = {
    0, fireGun1, fireGun2, fireGun3, fireGun4, fireGun5, fireGun6
};

void (*weaponHandlers[13])(char *) = {
    0, fireStandardPlayerMissile, firePlayerQuickLaunchMissile, firePlayerTerrainGuidedMissile, firePlayerSplittingMissile,
    firePlayerBoostedAreaProjectile, firePlayerWideAreaProjectileWithTrail, firePlayerDelayedTargetStrike, firePlayerUnguidedProjectile,
    firePlayerBallisticAreaProjectile, firePlayerMissileWithParticleTrail, firePlayerQuickTargetStrike, fireStandardPlayerMissile
};
