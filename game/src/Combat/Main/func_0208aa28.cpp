#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_02033fa0 func_02033ad8
#endif

extern "C" GameObject* GetGameObjectByIndex_0200ff94(GameState* gameState, int index);
extern "C" int func_020855d0(unsigned char* arg0);
extern "C" void* func_02033fa0(void* arg0);
extern "C" int func_0204bdc0(unsigned short* arg0);
extern "C" int func_0204bdd8(unsigned short* arg0);
extern "C" int func_0204bdf0(unsigned short* arg0);
extern "C" int func_0204be08(unsigned short* arg0);
extern "C" unsigned char IsOnLadder_02039d7c(char* object);

#if defined(jpn)
enum { Enum_0208aa28_336 = 0x144 };
#else
enum { Enum_0208aa28_336 = 0x150 };
#endif

// USA: CanTakeFloorDamage_0208aa28
extern "C" ARM int CanTakeFloorDamage_0208aa28(unsigned char* floorDamage, int objectIndex, int isFloorDamagePrevented) {
    ((unsigned int*)GetGameResources());
    GameState* gameState = GameState::GetInstance();
    GameObject* object = GetGameObjectByIndex_0200ff94(gameState, objectIndex);
    GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, objectIndex);
    if (object == NULL || (**(int**)((char*)object + 0x130) & 1)) {
        return 0;
    }
    if (func_020855d0(*(unsigned char**)((char*)partyMember + Enum_0208aa28_336)) != 0 || isFloorDamagePrevented != 0) {
        return 0;
    }
    unsigned short* groundAttributes = (unsigned short*)func_02033fa0(object);
    switch (floorDamage[4]) {
        case 0:
            if (!func_0204bdc0(groundAttributes)) return 0;
            break;
        case 1:
            if (!func_0204bdd8(groundAttributes)) return 0;
            break;
        case 2:
            if (!func_0204bdf0(groundAttributes)) return 0;
            break;
        case 3:
            if (!func_0204be08(groundAttributes)) return 0;
            break;
        default:
            break;
    }
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    if (*(short*)((char*)currentLeader + 0xb2) == 0) {
        return 0;
    }
    return IsOnLadder_02039d7c((char*)currentLeader) == 0 ? 1 : 0;
}
