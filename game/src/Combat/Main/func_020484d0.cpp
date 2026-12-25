#include <globaldefs.h>
#include "World/Object3D.h"

// USA: InitEnemyModel_020484d0
extern "C" ARM void InitEnemyModel_020484d0(void* enemyModel) {
    ((Object3D*)enemyModel)->Initialize();
    *(unsigned short*)enemyModel |= 0x400;
    *(int*)((char*)enemyModel + 0xb0) = 0;
    *(int*)((char*)enemyModel + 0xac) = 0;
}
