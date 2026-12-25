#include <globaldefs.h>
#include "World/Object3D.h"

struct Struct_02048850_2 {
    char unknown_0_[0xc];
    short radius_c_;
    short height_e_;
};

struct Struct_02048850 {
    char unknown_0_[0x144];
    struct Struct_02048850_2* pMonsterData_144_;
};

// USA: SetEnemyMonsterData_02048850
extern "C" ARM void SetEnemyMonsterData_02048850(struct Struct_02048850* enemy, struct Struct_02048850_2* monsterData) {
    enemy->pMonsterData_144_ = monsterData;
    ((Object3D*)((struct Struct_020484f8_3*)(enemy)))->SetRadius((int)(monsterData->radius_c_ << 2));
    ((Object3D*)((struct Struct_020484f8_4*)(enemy)))->SetHeight((int)(enemy->pMonsterData_144_->height_e_));
}
