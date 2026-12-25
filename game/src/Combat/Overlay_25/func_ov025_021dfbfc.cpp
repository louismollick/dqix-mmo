#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_ov025_021dfbfc_4 {
#if defined(jpn)
    char unknown_0_[0x8b4];
#else
    char unknown1_0_[0x94c];
#endif
    int tactic_94c_;
};

extern "C" struct Struct_ov025_021dfbfc_4* func_02053c6c(unsigned char* arg0);
extern "C" void SetCombatantTarget_02049458(unsigned char* combatant, unsigned char targetIndex);

struct Struct_ov025_021dfbfc {
    char unknown_0_[0xe];
    short combatantIndex_e_;
};

struct Struct_ov025_021dfbfc_2 {
    char unknown_0_[0x20];
    unsigned short combatantIndex_20_;
    char unknown_22_[0xe];
    struct Struct_ov025_021dfbfc_2* pNext_30_;
};

struct Struct_ov025_021dfbfc_3 {
    char unknown_0_[0x10];
    struct Struct_ov025_021dfbfc_2* pFirstActor_10_;
    struct Struct_ov025_021dfbfc* pFirstTarget_14_;
    char unknown_18_[0x10];
};

struct Struct_ov025_021dfbfc_5 {
    char unknown_0_[0x821c];
    struct Struct_ov025_021dfbfc_3 actions_821c_[77];
    int actionCount_8e24_;
};

struct Struct_ov025_021dfbfc_6 {
#if defined(jpn)
    char unknown_0_[0x218];
#else
    char unknown1_0_[0x29c];
#endif
    struct Struct_ov025_021dfbfc_5* pBattle_29c_;
};

static inline int inline_ov025_021dfbfc(int arg0) {
    return arg0 >= 0xc0 && arg0 <= 0xc7;
}

// USA: SetActionActorTargets_ov025_021dfbfc
extern "C" ARM void SetActionActorTargets_ov025_021dfbfc(Struct_ov025_021dfbfc_6* battleScene) {
    GameState* gameState = GameState::GetInstance();
    struct Struct_ov025_021dfbfc_5* battle = battleScene->pBattle_29c_;
    for (int i = 0; i < battle->actionCount_8e24_; i++) {
        struct Struct_ov025_021dfbfc_3* action = &battle->actions_821c_[i];
        for (struct Struct_ov025_021dfbfc_2* actor = action->pFirstActor_10_; actor != 0; actor = actor->pNext_30_) {
            int combatantIndex = actor->combatantIndex_20_;
            int var6 = 0;
            if (inline_ov025_021dfbfc(combatantIndex)) {
                var6 = 1;
            } else {
                GameObject* partyMember = GetPartyMemberBaseByIndex_0200ff1c(gameState, combatantIndex);
                if (partyMember != 0) {
                    struct Struct_ov025_021dfbfc_4* memberData = func_02053c6c((unsigned char*)partyMember);
                    if (memberData != 0 && (signed char)memberData->tactic_94c_ != 5) {
                        var6 = 1;
                    }
                }
            }
            if (var6) {
                GameObject* combatant = gameState->GetCombatantByIndex(combatantIndex);
                if (combatant != 0 && action->pFirstTarget_14_ != 0) {
                    SetCombatantTarget_02049458((unsigned char*)combatant, action->pFirstTarget_14_->combatantIndex_e_);
                }
            }
        }
    }
}
