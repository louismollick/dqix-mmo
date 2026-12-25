#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" GameObject* GetGameObjectByIndex_0200ff94(GameState*, int);
struct Struct_0206f01c_2;
extern "C" void* FindMonsterData_0206f4f0(struct Struct_0206f01c_2* monsterTable, int monsterId);

// USA: GetEnemyMonsterData_ov000_02153758
extern "C" ARM void* GetEnemyMonsterData_ov000_02153758(void* battle, int combatantIndex) {
    int isPartyMember = (combatantIndex >= 0 && combatantIndex <= 3);
    if (isPartyMember) return 0;
    GameState* gameState = GameState::GetInstance();
    GameObject* enemy = GetGameObjectByIndex_0200ff94(gameState, combatantIndex);
    if (enemy == 0) return 0;
    int battleSetup = *(int*)((char*)battle + 0x8000 + 0xe18);
    short monsterId = enemy->obj3D_.unknown_2_;
    return FindMonsterData_0206f4f0((struct Struct_0206f01c_2*)((char*)battleSetup + 0x678), monsterId);
}
