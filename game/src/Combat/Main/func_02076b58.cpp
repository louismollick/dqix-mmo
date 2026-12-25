#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/FieldActorState.h"

typedef void (FieldMonster_02076a8c_2::*Type_02000c9c_10)();

extern Type_02000c9c_10 gFieldMonsterStateUpdateMethods_020e892c[];

extern "C" void UpdateGameObject_020332ac(void* object);
extern "C" void UpdateFieldMonsterSearch_020790ac(void* monster);

// USA: UpdateFieldMonster_02076b58
extern "C" ARM void UpdateFieldMonster_02076b58(FieldMonster_02076a8c_2* monster) {
    GameState* gameState = GameState::GetInstance();
    UpdateGameObject_020332ac(monster);
    monster->stateTime_14c_ += gameState->GetEffectiveDeltaTime();
    if (monster->state_130_ != 0) {
        monster->searchWaitTime_154_ += gameState->GetEffectiveDeltaTime();
    }
    monster->updateCount_150_ += 1;
    UpdateFieldMonsterSearch_020790ac(monster);
    (monster->*gFieldMonsterStateUpdateMethods_020e892c[monster->state_130_])();
}
