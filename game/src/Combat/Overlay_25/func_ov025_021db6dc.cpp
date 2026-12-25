#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

struct Struct_02033b58;
extern "C" void SetMotionKeepingAnimation_02033b58(struct Struct_02033b58* object, unsigned char motion);
extern "C" void func_ov017_02195540(unsigned char* arg0);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void func_ov025_021ed124(unsigned char* arg0);
extern "C" void func_ov025_021e8a4c(char* arg0, int arg1);
extern "C" void func_ov025_021e8d14(void* arg0);
extern "C" void func_ov025_021df9b0(void* arg0);
extern "C" void InitCombatantMotionQueue_ov025_021eed58(char* queue);

extern "C" ARM void ResetBACTResources_ov025_021e88d8(void* bactResources);
extern "C" ARM void SetActionActorTargets_ov025_021dfbfc(void* battleScene);
extern "C" int CollectAllEnemyCombatantIndices_ov000_0215ec1c(void* battle, short* indices, int maxCount, int arg3);

#if defined(jpn)
enum { Enum_ov025_021db6dc_680 = 0x224, Enum_ov025_021db6dc_668 = 0x218, Enum_ov025_021db6dc_23216 = 0x5ca0, Enum_ov025_021db6dc_2864 = 0xaac, Enum_ov025_021db6dc_3760 = 0xe2c, Enum_ov025_021db6dc_6590 = 0x17ee, Enum_ov025_021db6dc_672 = 0x21c, Enum_ov025_021db6dc_2192 = 0x80c, Enum_ov025_021db6dc_3756 = 0xe28, Enum_ov025_021db6dc_28629 = 0x71c5 };
#else
enum { Enum_ov025_021db6dc_680 = 0x2a8, Enum_ov025_021db6dc_668 = 0x29c, Enum_ov025_021db6dc_23216 = 0x5ab0, Enum_ov025_021db6dc_2864 = 0xb30, Enum_ov025_021db6dc_3760 = 0xeb0, Enum_ov025_021db6dc_6590 = 0x19be, Enum_ov025_021db6dc_672 = 0x2a0, Enum_ov025_021db6dc_2192 = 0x890, Enum_ov025_021db6dc_3756 = 0xeac, Enum_ov025_021db6dc_28629 = 0x6fd5 };
#endif

// USA: ResetBattleActionPlayback_ov025_021db6dc
extern "C" ARM void ResetBattleActionPlayback_ov025_021db6dc(void* battleScene) {
    char* sceneBytes = (char*)battleScene;
    GameState* gameState = GameState::GetInstance();
    int messageWindow = GetMessageWindow_020421a0();
    int gameResources = ((int)GetGameResources());

    ResetBACTResources_ov025_021e88d8(sceneBytes + Enum_ov025_021db6dc_680);
    func_ov025_021e8a4c(sceneBytes + Enum_ov025_021db6dc_680, *(int*)(sceneBytes + Enum_ov025_021db6dc_668));
    func_ov025_021e8d14(sceneBytes + Enum_ov025_021db6dc_680);
    func_ov025_021df9b0(sceneBytes + Enum_ov025_021db6dc_23216);
    InitCombatantMotionQueue_ov025_021eed58(sceneBytes + Enum_ov025_021db6dc_2864);
    *(int*)(sceneBytes + Enum_ov025_021db6dc_3760) = 0;
    func_ov017_02195540((unsigned char*)gameResources);
    *(unsigned char*)((char*)messageWindow + Enum_ov025_021db6dc_6590) = 1;
    *(unsigned char*)(*(char**)(sceneBytes + Enum_ov025_021db6dc_668) + 0x8e49) = 0;
    *(unsigned char*)(*(char**)(sceneBytes + Enum_ov025_021db6dc_672) + 0x35) = 0;
    SetActionActorTargets_ov025_021dfbfc(sceneBytes);

    short enemyIndices[16];
    int enemyCount = 0;
    enemyCount = enemyCount + CollectAllEnemyCombatantIndices_ov000_0215ec1c(*(void**)(sceneBytes + Enum_ov025_021db6dc_668), enemyIndices, 0x10, enemyCount);
    for (int i = 0; i < enemyCount; i++) {
        GameObject* enemy = gameState->GetCombatantByIndex(enemyIndices[i]);
        if (enemy != 0) {
            int statusFlags = *(int*)((char*)enemy->currentStats_ + 0x14);
            if (!(statusFlags & 1)) {
                SetMotionKeepingAnimation_02033b58((struct Struct_02033b58*)enemy, 0);
            }
        }
    }

    func_ov025_021ed124((unsigned char*)(sceneBytes + Enum_ov025_021db6dc_2192));
    *(int*)(sceneBytes + Enum_ov025_021db6dc_3756) = 1;
    *(unsigned char*)(sceneBytes + Enum_ov025_021db6dc_28629) = 0;
}
