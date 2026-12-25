#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov025_021eb8e8_3 {
    unsigned long long flags_0_;
    char unknown_8_[0x10];
    unsigned int statusFlags_18_;
    unsigned char unknown_1c_;
    unsigned char inactiveCause_1d_;
    unsigned char poisonType_1e_;
};

struct Struct_ov025_021eb8e8 {
    char unknown_0_[0x28];
    unsigned int statusFlags_28_;
    char unknown_2c_[3];
    unsigned char poisonType_2f_;
};

struct Struct_ov025_021eb8e8_2 {
    char unknown_0_[0xc];
    int pBattle_c_;
};

extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" char* GetBattleUI_ov000_02160f08(void* battleScene);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(int battle, short* indices, int maxCount, int filterFlags);
extern "C" int CollectAllEnemyCombatantIndices_ov000_0215ec1c(int battle, short* indices, int maxCount, int arg3);
extern "C" Struct_ov025_021eb8e8_3* func_0204a01c(unsigned char* arg0);
extern "C" void UpdateCombatantStatusDisplay_ov000_02162dc4(void* battleScene, GameObject* actor, GameObject* combatant, unsigned int statusFlags,
                                    int inactiveCause, int poisonType, unsigned long long resultFlags, int isStoredResult);
extern "C" Struct_ov025_021eb8e8* FindPartyMemberPanel_ov025_021dafd0(char* battleUI, int memberIndex);
extern "C" void SendPartyMemberPanelStats_ov000_0217616c(Struct_ov025_021eb8e8* panel);
extern "C" void SetPartyMemberPanelInactiveCause_ov000_0216ff20(char*, unsigned char);
extern "C" void func_0204a00c(unsigned char* arg0, int arg1);
extern "C" int func_0204a0f8(unsigned char* arg0);
extern "C" void func_0204a0e0(unsigned char* arg0);
extern "C" int func_0204a040(unsigned char* arg0);
extern "C" void func_0204a030(unsigned char* arg0, int arg1);
extern "C" void FaceGameObject_02033920(GameObject* object, int targetObjectIndex, int isTurnAnimated);

// USA: ApplyPendingCombatantUpdates_ov025_021eb8e8
extern "C" ARM void ApplyPendingCombatantUpdates_ov025_021eb8e8(Struct_ov025_021eb8e8_2* state) {
    GameState* gameState = GameState::GetInstance();
    void* battleScene = GetBattleScene_ov000_02160130();
    char* battleUI = GetBattleUI_ov000_02160f08(battleScene);
    short combatantIndices[16];
    int combatantCount = 0;
    combatantCount = combatantCount + CollectPartyCombatantIndices_ov000_0215e9fc(state->pBattle_c_, combatantIndices, 0x10, combatantCount);
    combatantCount = combatantCount + CollectAllEnemyCombatantIndices_ov000_0215ec1c(state->pBattle_c_, combatantIndices + combatantCount, 0x10 - combatantCount, 0);
    short* combatantIndex = combatantIndices;
    for (int i = 0; i < combatantCount; combatantIndex++, i++) {
        GameObject* combatant = gameState->GetCombatantByIndex(*combatantIndex);
        if (combatant == 0) {
            continue;
        }
        Struct_ov025_021eb8e8_3* result = func_0204a01c((unsigned char*)combatant);
        if (result != 0) {
            unsigned int statusFlags = result->statusFlags_18_ & ~0x80000;
            UpdateCombatantStatusDisplay_ov000_02162dc4(battleScene, 0, combatant, statusFlags, result->inactiveCause_1d_, result->poisonType_1e_, result->flags_0_, 1);
            Struct_ov025_021eb8e8* panel = FindPartyMemberPanel_ov025_021dafd0(battleUI, *combatantIndex);
            if (panel != 0) {
                panel->statusFlags_28_ = statusFlags;
                SendPartyMemberPanelStats_ov000_0217616c(panel);
                SetPartyMemberPanelInactiveCause_ov000_0216ff20((char*)panel, result->inactiveCause_1d_);
                panel->poisonType_2f_ = result->poisonType_1e_;
            }
            func_0204a00c((unsigned char*)combatant, 0);
        }
        if (func_0204a0f8((unsigned char*)combatant)) {
            combatant->obj3D_.SetInheritedAlpha(0x1f);
            func_0204a0e0((unsigned char*)combatant);
        }
        if (func_0204a040((unsigned char*)combatant) != 0xff) {
            FaceGameObject_02033920(combatant, func_0204a040((unsigned char*)combatant), 1);
            func_0204a030((unsigned char*)combatant, 0xff);
        }
    }
}
