#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: FindFieldMonsterById_0200ffe0
extern "C" ARM GameObject* FindFieldMonsterById_0200ffe0(GameState* gameState, int fieldMonsterId) {
    GameObject* fieldMonster;
    int i;
    if (fieldMonsterId < 0) {
        return 0;
    }
    for (i = 0x70; i <= 0x9f; i++) {
        fieldMonster = gameState->objects_[i];
        if (fieldMonster != 0 && (fieldMonster->obj3D_.unknown_0_ & 0x20) && fieldMonsterId == *(unsigned short*)((char*)fieldMonster + 0x16a)) {
            return fieldMonster;
        }
    }
    return 0;
}
