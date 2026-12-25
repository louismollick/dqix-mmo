#include <globaldefs.h>
#include "GameState/GameState.h"

struct ActionResult_ov000_021584e8;
struct BattleAction_ov000_0215440c;
struct ActionTarget_ov000_021600f8;
struct Struct_ov024_021e6104_5 { int unknown_0_; int unknown_4_; };

extern "C" int func_020850fc(unsigned char* arg0);
extern "C" struct ActionTarget_ov000_021600f8* GetActionTarget_ov000_021600f8(struct BattleAction_ov000_0215440c* action, int index);
extern "C" void* GetTargetResult_ov000_0215fff4(void* target, int index, int listIndex);
extern "C" short HealCombatant_ov000_0215a16c(void* battle, int combatantIndex, int amount, short* healedAmount);
extern "C" struct ActionResult_ov000_021584e8* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, struct Struct_ov024_021e6104_5* flags, int flagIndex);
extern "C" void SetActionResult_ov000_0215ccbc(
    int battle, struct ActionResult_ov000_021584e8* result, GameObject* combatant, short amount, short currHP, short currMP,
    struct Struct_ov024_021e6104_5 flags, unsigned char isCriticalHit);
extern "C" void AppendActorResult_ov000_0215fe84(void* actor, void* result, int listIndex);

struct BattleAction_ov000_0215440c { char unknown_0_[9]; unsigned char targetCount_9_; };
struct ActionTarget_ov000_021600f8 { char unknown_0_[0x18]; unsigned char unknown_18_; };
struct Struct_ov024_021e6104 { char unknown_0_[0xc]; short unknown_c_; };
struct Struct_ov024_021e6104_2 {
#if defined(jpn)
 char unknown_0_[0x144];
#else
 char unknown1_0_[0x150];
#endif
 unsigned char* unknown_150_; };
struct Struct_ov024_021e6104_3 { char unknown_0_[0x10]; int flags_10_; };
struct Struct_ov024_021e6104_4 {
    char unknown_0_[4];
    struct BattleAction_ov000_0215440c* pCurrentAction_4_;
    void* unknown_8_;
    char unknown_c_[4];
    void* pBattle_10_;
};

static inline short inline_ov000_021584e8_2(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return arg0->currentStats_->primaryStats.currMP; }

static inline unsigned short inline_ov000_021584e8(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return arg0->currentStats_->primaryStats.currHP; }

static inline unsigned short inline_ov024_021e6104(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return arg0->currentStats_->primaryStats.maxHP; }

static inline int inline_ov024_021ddf5c(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

// USA: func_ov024_021e6104
extern "C" ARM int func_ov024_021e6104(struct Struct_ov024_021e6104_4* arg0, int arg1, struct Struct_ov024_021e6104_3* arg2) {
    GameObject* var0 = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), arg1);
    if (!var0) return 0;
    if ((arg2->flags_10_ & 0x400000) && inline_ov024_021ddf5c(arg1) && func_020850fc(((struct Struct_ov024_021e6104_2*)var0)->unknown_150_)) {
        int var1 = 0;
        for (int var2 = 0; var2 < arg0->pCurrentAction_4_->targetCount_9_; var2++) {
            struct ActionTarget_ov000_021600f8* var3 = GetActionTarget_ov000_021600f8(arg0->pCurrentAction_4_, var2);
            if (!var3) continue;
            for (int var4 = 0; var4 < var3->unknown_18_; var4++) {
                struct Struct_ov024_021e6104* var5 = (struct Struct_ov024_021e6104*)GetTargetResult_ov000_0215fff4(var3, var4, 0);
                if (var5) var1 += var5->unknown_c_;
            }
        }
        int var6 = var1 >> 2;
        if (var6 > 0 && inline_ov000_021584e8(var0) < inline_ov024_021e6104(var0)) {
            short var7 = 0;
            short var8 = HealCombatant_ov000_0215a16c(arg0->pBattle_10_, arg1, var6, &var7);
            struct ActionResult_ov000_021584e8* var9 = GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
            if (!var9) return 0;
            AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_, var9, 0x215);
            struct Struct_ov024_021e6104_5 var10;
            var10.unknown_0_ = 0;
            var10.unknown_4_ = 0;
            SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_, &var10, 0x25);
            SetActionResult_ov000_0215ccbc((int)arg0->pBattle_10_, var9, var0, -var7, var8,
                inline_ov000_021584e8_2(var0), var10, 0);
            AppendActorResult_ov000_0215fe84(arg0->unknown_8_, var9, 3);
            ((unsigned char*)arg0->pBattle_10_)[0x8e02]++;
        }
    }
    return 0;
}
