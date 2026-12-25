#include <globaldefs.h>
#include "GameState/Field3b0.h"
#if defined(jpn)
enum { Enum_ov000_02160b54_22004 = 0x57e4, Enum_ov000_02160b54_3784 = 0xe44, Enum_ov000_02160b54_28630 = 0x71c6, Enum_ov000_02160b54_3752 = 0xe24, Enum_ov000_02160b54_23216 = 0x5ca0 };
#else
enum { Enum_ov000_02160b54_22004 = 0x55f4, Enum_ov000_02160b54_3784 = 0xec8, Enum_ov000_02160b54_28630 = 0x6fd6, Enum_ov000_02160b54_3752 = 0xea8, Enum_ov000_02160b54_23216 = 0x5ab0 };
#endif
#include "GameState/GameState.h"
#include "NitroSDK/Graphics3D/RenderConfig.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

extern "C" void DrawZone_02016874(void* zone);
extern "C" void DrawBattleEnemies_ov000_02161020(void* battleScene);
struct Vector3i;
extern "C" int GetCurrentSubOverlay_020a1fa8(void);
extern "C" void DrawTargetArrows_ov025_021df864(void* targetArrows);

// USA: DrawBattleScene3D_ov000_02160b54
extern "C" ARM void DrawBattleScene3D_ov000_02160b54(unsigned char* battleScene) {
    GameState* gameState = GameState::GetInstance();
    unsigned int* gameResources = ((unsigned int*)GetGameResources());
    func_020100bc(gameState);
    if (!(*(int*)(battleScene + Enum_ov000_02160b54_22004) & 0x200)) {
        return;
    }
    if (TestFlags04((GameResources*)gameResources, 0x100000) == 0) {
        DrawZone_02016874(battleScene + Enum_ov000_02160b54_3784);
    }
    DrawBattleEnemies_ov000_02161020(battleScene);
    if (TestFlags04((GameResources*)gameResources, 4) == 0) {
        GameObject* weaponHolder = gameState->GetGameObjectByIndex(*(short*)(battleScene + Enum_ov000_02160b54_28630));
        GameObject* weaponObject = gameState->GetGameObjectByIndex(0xc8);
        if (weaponObject != 0) {
            if (weaponHolder != 0) {
                *(Vector3i*)(&weaponObject->obj3D_.position_.x) = *(Vector3i const*)(&weaponHolder->obj3D_.position_.x);
                *(Vector3i*)(&weaponObject->obj3D_.rotation_.x) = *(Vector3i const*)(&weaponHolder->obj3D_.rotation_.x);
                const Vector3fix& scale = weaponHolder->obj3D_.GetScale();
                ((Object3D*)((unsigned char*)weaponObject))->SetScale(&scale);
            }
            weaponObject->obj3D_.Draw(0);
        }
    }
    Nitro3DRenderConfig::SubmitToFifo();
    if (*(int*)(battleScene + Enum_ov000_02160b54_3752) != 8) {
        return;
    }
    if (GetCurrentSubOverlay_020a1fa8() != 4) {
        return;
    }
    DrawTargetArrows_ov025_021df864(battleScene + Enum_ov000_02160b54_23216);
}
