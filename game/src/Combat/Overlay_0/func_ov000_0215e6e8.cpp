#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov000_0215d63c_2 {
    char unknown_0_[0x21];
    unsigned char stance_21_;
};

struct Struct_ov000_0215ab88 {
    char unknown_0_[0x138];
    Struct_ov000_0215d63c_2* pCurrentStats_138_;
    char unknown_13c_[0x184 - 0x13c];
    unsigned char isNextMonsterPending_184_;
};

struct Struct_ov000_0215767c_2 {
    char unknown_0_[0x81b1];
    unsigned char livingEnemyCount_81b1_0_ : 4;
    unsigned char unknown_81b1_4_ : 2;
    char unknown_81b2_[0x8e14 - 0x81b2];
    signed char battleOutcome_8e14_;
    char unknown_8e15_[0x8e20 - 0x8e15];
    int turnCount_8e20_;
};

struct Struct_ov000_02182c74 { short combatantIndices_0_[16]; };
struct Struct_ov000_02182b04 { short unknown_0_[8]; };

extern Struct_ov000_02182c74 data_ov000_02182cf4;
extern Struct_ov000_02182b04 data_ov000_02182bc4;

struct GameState;
extern "C" Struct_ov000_0215ab88* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" void SetEnemyHasNewRageTarget_020488ac(unsigned char*, int);
extern "C" void SetEnemyRageSubsided_020488cc(unsigned char*, int);
extern "C" void func_0208979c(unsigned char*);
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char*);
extern "C" int CollectCombatantIndices_ov000_02153e40(Struct_ov000_0215767c_2* battle, short* indices, int maxCount, int filterFlags);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(Struct_ov000_0215767c_2* battle, short* indices, int maxCount, int filterFlags);
extern "C" void ApplyRoundEndRecoveryAndPoison_ov000_0215a23c(Struct_ov000_0215767c_2* battle);
extern "C" void UpdateRoundEndEffectWearOff_ov000_02157e1c(Struct_ov000_0215767c_2* battle);
extern "C" void func_ov000_02155e94(Struct_ov000_0215767c_2* arg0);

// USA: EndBattleRound_ov000_0215e6e8
extern "C" ARM void EndBattleRound_ov000_0215e6e8(Struct_ov000_0215767c_2* battle) {
    int combatantCount;
    Struct_ov000_02182c74 combatantIndices = data_ov000_02182cf4;
    if (battle->battleOutcome_8e14_ == 0) {
        combatantCount = CollectCombatantIndices_ov000_02153e40(battle, combatantIndices.combatantIndices_0_, 0x10, 1);
        for (int i = 0; i < combatantCount; i++) {
            int combatantIndex = combatantIndices.combatantIndices_0_[i];
            void* gameState = GameState::GetInstance();
            Struct_ov000_0215ab88* combatant = (Struct_ov000_0215ab88*)((GameState*)gameState)->GetCombatantByIndex(combatantIndex);
            if (combatant != NULL) {
                int isPartyMember = 0;
                int checkedIndex = combatantIndices.combatantIndices_0_[i];
                if (checkedIndex >= 0) {
                    if (checkedIndex <= 3) {
                        isPartyMember = 1;
                    }
                }
                if (isPartyMember == 0) {
                    Struct_ov000_0215ab88* enemy = GetEnemyByIndex_0200fea4((GameState*)GameState::GetInstance(), checkedIndex);
                    if (enemy != NULL) {
                        enemy->isNextMonsterPending_184_ = 0;
                        SetEnemyHasNewRageTarget_020488ac((unsigned char*)enemy, 0);
                        SetEnemyRageSubsided_020488cc((unsigned char*)enemy, 0);
                    }
                }
                func_0208979c((unsigned char*)combatant->pCurrentStats_138_);
                combatant->pCurrentStats_138_->stance_21_ = 0;
            }
        }
        ApplyRoundEndRecoveryAndPoison_ov000_0215a23c(battle);
        if (battle->battleOutcome_8e14_ == 0) {
            UpdateRoundEndEffectWearOff_ov000_02157e1c(battle);
        }
        func_ov000_02155e94(battle);
        Struct_ov000_02182b04 partyIndices = data_ov000_02182bc4;
        if (CollectPartyCombatantIndices_ov000_0215e9fc(battle, partyIndices.unknown_0_, 8, 9) <= 0) {
            battle->battleOutcome_8e14_ = 2;
        } else if (battle->livingEnemyCount_81b1_0_ == 0) {
            battle->battleOutcome_8e14_ = 1;
        }
    }
    if (GetUnwinnableBattleKind_ov000_0215fc60((char*)battle) != 0) {
        battle->battleOutcome_8e14_ = 0;
    }
    battle->turnCount_8e20_++;
    if (battle->battleOutcome_8e14_ != 0) {
        combatantCount = CollectPartyCombatantIndices_ov000_0215e9fc(battle, combatantIndices.combatantIndices_0_, 0x10, 0);
        void* gameState = GameState::GetInstance();
        for (int i = 0; i < combatantCount; i++) {
            (Struct_ov000_0215ab88*)GetPartyMemberBaseByIndex_0200ff1c((GameState*)gameState, combatantIndices.combatantIndices_0_[i]);
        }
    }
}
