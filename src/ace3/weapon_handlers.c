#include "common.h"

void fireGun1(void);
void fireGun2(void);
void fireGun3(void);
void fireGun4(void);
void fireGun5(void);
void fireGun6(void);

void fireStandardPlayerMissile(char *);
void func_80071AB0(char *);
void func_80071B54(char *);
void func_80071BF8(char *);
void func_80071C9C(char *);
void func_80071D40(char *);
void func_80071DE4(char *);
void func_80071EBC(char *);
void func_80071F60(char *);
void func_80071A00(char *);
void func_80072004(char *);

s16 weaponCapacities[14] = {0, 4, 6, 2, 2, 2, 1, 1, 4, 4, 4, 1, 12, 0};

void (*gunHandlers[7])(void) = {
    0, fireGun1, fireGun2, fireGun3, fireGun4, fireGun5, fireGun6
};

void (*weaponHandlers[13])(char *) = {
    0, fireStandardPlayerMissile, func_80071AB0, func_80071B54, func_80071BF8,
    func_80071C9C, func_80071D40, func_80071DE4, func_80071EBC,
    func_80071F60, func_80071A00, func_80072004, fireStandardPlayerMissile
};
