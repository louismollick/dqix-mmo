#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct Struct_ov024_021e07b0 {
    int unknown_0_;
    unsigned int unknown_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
    char unknown_8_[0x1c];
    unsigned int unknown_24_0_ : 10;
    unsigned int unknown_25_2_ : 10;
    unsigned int unknown_26_4_ : 10;
    unsigned int unknown_27_6_ : 2;
};

struct Struct_ov024_021e07b0_2 { unsigned char unknown_0_0_ : 7; unsigned char unknown_0_7_ : 1; };
struct Struct_ov024_021e07b0_3 { char unknown_0_[0xc]; void* pTarget_c_; void* pBattle_10_; };

extern "C" unsigned long long ApplyActionAddedEffect_ov024_021e4b14(struct Struct_ov024_021e07b0_3* actionRunner, int attackerIndex, int targetIndex, struct Struct_ov024_021e07b0* action, int amount);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
struct Struct_ov024_021e04e0;
extern "C" int func_ov024_021e05e4(struct Struct_ov024_021e04e0* arg0);
extern "C" void SetEnemyRageSubsided_020488cc(unsigned char* enemy, int hasRageSubsided);
extern "C" void ClearRage_02088e64(unsigned char* stats);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
struct Party_02048150;
extern "C" int IsInParty_02086ef0(struct Party_02048150* party, int objectIndex);
extern "C" void IncrementQuestBattleCounter_ov000_0215a8d4(unsigned char* battle, int counterIndex);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, unsigned long long flags, int isCriticalHit);

// USA: func_ov024_021e07b0
extern "C" ARM void* func_ov024_021e07b0(struct Struct_ov024_021e07b0_3* arg0, unsigned char arg1, int arg2, struct Struct_ov024_021e07b0* arg3) {
    GameObject* var0 = GetCombatantByID((int)arg0->pBattle_10_, arg2);
    if (!var0) return 0;
    unsigned long long var1 = ApplyActionAddedEffect_ov024_021e4b14(arg0, arg1, arg2, arg3, 1);
    void* var2 = GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
    if (!var2) return 0;
    int var3 = 0;
    if (func_ov024_021e05e4((struct Struct_ov024_021e04e0*)var0)) {
        int var4 = (arg2 >= 0 && arg2 <= 3);
        if (!var4) {
            SetEnemyRageSubsided_020488cc((unsigned char*)var0, 1);
        }
        ClearRage_02088e64((unsigned char*)var0->currentStats_);
        AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_, var2, 0x164);
        var3 = 1;
        if (IsInParty_02086ef0((struct Party_02048150*)GetParty_02010828(GameState::GetInstance()), arg1) && arg3->unknown_4_0_ == 0xc6) {
            IncrementQuestBattleCounter_ov000_0215a8d4((unsigned char*)arg0->pBattle_10_, var3);
        }
    }
    if (var1 != 0) {
        if (!var3) {
            AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_, var2, 0);
        }
        var3 = 1;
    }
    if (!var3) {
        AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_, var2, (unsigned short)arg3->unknown_26_4_);
    }
    struct Struct_ov024_021e07b0_2* var5 = (struct Struct_ov024_021e07b0_2*)((char*)arg0->pTarget_c_ + 0x1c);
    SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_, var2, var0, 0, var1, var5->unknown_0_7_ != 0);
    return var2;
}
