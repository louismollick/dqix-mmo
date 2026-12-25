#include <globaldefs.h>
#include "Util/Random.h"

struct Struct_02082828;
extern "C" void CopyAttributeSusceptibilities_02082d38(struct Struct_02082828* destination, struct Struct_02082828* source);

extern "C" void InitModifiableCombatStats_020891cc(void* stats, void* arg1, int arg2);

struct Struct_02089630 {
    unsigned int charm_0_0_ : 10;
    unsigned int magicalMight_1_2_ : 10;
    unsigned int magicalMending_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};

// USA: InitEnemyCombatStats_02089630
extern "C" ARM void InitEnemyCombatStats_02089630(char* currentStats, char* baseStats, int isMaxHPFixed) {
    InitModifiableCombatStats_020891cc(currentStats, baseStats, isMaxHPFixed);
    struct Random* random = GetBTRandom();

    if (isMaxHPFixed != 0) {
        unsigned short fixedMaxHP = *(unsigned short*)(baseStats + 0x30);
        *(unsigned short*)(currentStats + 0x4) = fixedMaxHP;
        *(unsigned short*)(currentStats + 0x0) = fixedMaxHP;
    } else {
        unsigned int baseMaxHP = *(unsigned short*)(baseStats + 0x30);
        *(unsigned short*)(currentStats + 0x4) = (unsigned short)(unsigned int)(0.5f +
            (float)baseMaxHP * NextRandomFloatBetween(random, 0.8f, 1.0f));
        *(unsigned short*)(currentStats + 0x0) = *(unsigned short*)(currentStats + 0x4);
    }
    unsigned short maxMP = *(unsigned short*)(baseStats + 0x32);
    *(unsigned short*)(currentStats + 0x6) = maxMP;
    *(unsigned short*)(currentStats + 0x2) = maxMP;
    *(unsigned short*)(currentStats + 0xc) = *(unsigned short*)(baseStats + 0x38);
    *(unsigned short*)(currentStats + 0x8) = *(unsigned short*)(baseStats + 0x34);
    *(unsigned short*)(currentStats + 0xa) = *(unsigned short*)(baseStats + 0x36);
    ((Struct_02089630*)(currentStats + 0x10))->charm_0_0_ = (unsigned short)((Struct_02089630*)(baseStats + 0x3c))->charm_0_0_;
    ((Struct_02089630*)(currentStats + 0x10))->magicalMight_1_2_ = (unsigned short)((Struct_02089630*)(baseStats + 0x3c))->magicalMight_1_2_;
    ((Struct_02089630*)(currentStats + 0x10))->magicalMending_2_4_ = (unsigned short)((Struct_02089630*)(baseStats + 0x3c))->magicalMending_2_4_;
    CopyAttributeSusceptibilities_02082d38((struct Struct_02082828*)(currentStats + 0x3e), (struct Struct_02082828*)(baseStats + 0x40));
}
