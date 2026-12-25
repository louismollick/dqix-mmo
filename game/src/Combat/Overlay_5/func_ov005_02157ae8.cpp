#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" int* func_0202ae18(GameState* arg0);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void* GetCompanionByIndex_0200ff58(GameState* gameState, int index);
extern "C" int GetLeaderObjectIndex_020546a8(void* companion);

// USA: CanChangeMemberEquipment_ov005_02157ae8
extern "C" ARM int CanChangeMemberEquipment_ov005_02157ae8(void* equipMenuUI, int memberIndex) {
    GameState* gameState = GameState::GetInstance();
    if (IsLocalWirelessOn_0202b7d8(func_0202ae18(gameState))) {
        GameObject* member = gameState->GetGameObjectByIndex(memberIndex);
        if (member == NULL)
            return 0;
        unsigned short classFlags = member->obj3D_.unknown_0_;
        int protagonistIndex = GetProtagonistObjectIndex_020100a8(gameState);
        if (classFlags & 0x200) {
            if (memberIndex != protagonistIndex)
                return 0;
        } else if (classFlags & 0x1000) {
            if (protagonistIndex != GetLeaderObjectIndex_020546a8(GetCompanionByIndex_0200ff58(gameState, memberIndex)))
                return 0;
        }
    }
    return 1;
}
