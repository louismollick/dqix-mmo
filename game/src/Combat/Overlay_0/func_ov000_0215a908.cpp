#include <globaldefs.h>
#include <GameState/GameState.h>
#include <std_library_functions.h>

struct BattleAction_ov000_0215767c_7 { short unknown_0_; char unknown_2_[0x26]; };
struct BattleAction_ov000_0215767c_5;
struct ActionActor_ov000_0215767c_6 { char unknown_0_[0x1c]; short drainedCombatantIndex_1c_; char unknown_1e_[2]; short combatantIndex_20_; unsigned short currHP_22_; unsigned short currMP_24_; char unknown_26_[0xa]; ActionActor_ov000_0215767c_6* pNext_30_; };
struct ActionTarget_ov000_0215767c_4 { char unknown_0_[0xc]; short rageTargetIndex_c_; short combatantIndex_e_; char unknown_10_[7]; unsigned char indexCount_17_; char unknown_18_[8]; ActionTarget_ov000_0215767c_4* pNext_20_; };
struct ActionResult_ov000_021584e8 { char unknown_0_[0x20]; ActionResult_ov000_021584e8* unknown_20_; };
struct Struct_ov000_0215a908 {
    char unknown_0_[0x6060];
    BattleAction_ov000_0215767c_7 rageActions_6060_[20];
    ActionActor_ov000_0215767c_6 rageActors_6380_[20];
    ActionTarget_ov000_0215767c_4 rageTargets_6790_[20];
    ActionResult_ov000_021584e8 rageResults_6a60_[20];
    char unknown_6d30_[0x20db];
    unsigned char rageActionCount_8e0b_;
    unsigned char rageActorCount_8e0c_;
    unsigned char rageTargetCount_8e0d_;
    unsigned char rageResultCount_8e0e_;
};
struct Struct_ov000_0215a908_2 { char unknown_0_[0x2e]; short rageTargetIndex_2e_; };
struct Struct_ov000_0215a908_3 { char unknown_0_[8]; short monsterId_8_; };
struct Struct_ov000_0215a908_4 { char unknown_0_[0x144]; Struct_ov000_0215a908_3* pMonsterData_144_; char unknown_148_[0x39]; unsigned char isRageMessagePending_181_; unsigned char isEnragedByAction_182_; };
struct Struct_02010088;
struct Party_02048150;
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" int IsEnraged_ov000_02155154(GameObject*);
extern "C" int IsDead_02010088(Struct_02010088*);
extern "C" int HasLeftBattle_ov000_02153c0c(GameObject*);
extern "C" void ClearRage_02088e64(unsigned char*);
extern "C" void InitBattleAction_ov000_02160030(void*);
extern "C" void InitActionTarget_ov000_02157cdc(void*);
extern "C" void SetActionResult_ov000_0215ccbc(int, ActionResult_ov000_021584e8*, GameObject*, short, short, short, unsigned long long, unsigned char);
extern "C" void AddActionResultMessage_ov000_0215a88c(void*, void*, int);
extern "C" void AppendTargetResult_ov000_0215ffc4(void*, void*, int);
extern "C" void AppendActionActor_ov000_02160068(BattleAction_ov000_0215767c_7*, ActionActor_ov000_0215767c_6*);
extern "C" void AppendActionTarget_ov000_021600cc(BattleAction_ov000_0215767c_5*, ActionTarget_ov000_0215767c_4*);
extern "C" int IsInParty_02086ef0(Party_02048150*, int);
extern "C" void IncrementQuestBattleCounter_ov000_0215a8d4(unsigned char*, int);
static inline short inline_ov000_0215a908(GameObject* arg0) { return ((Struct_ov000_0215a908_2*)arg0->currentStats_)->rageTargetIndex_2e_; }
static inline short inline_ov000_0215a908_2(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return arg0->currentStats_->primaryStats.currHP; }
static inline short inline_ov000_0215a908_3(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return arg0->currentStats_->primaryStats.currMP; }
static inline BattleAction_ov000_0215767c_5* inline_ov000_0215a908_4(BattleAction_ov000_0215767c_7* arg0) { BattleAction_ov000_0215767c_5* var0 = (BattleAction_ov000_0215767c_5*)arg0; return var0; }

// USA: QueueRageAction_ov000_0215a908
extern "C" ARM void QueueRageAction_ov000_0215a908(Struct_ov000_0215a908* battle, int enemyIndex) {
    if (battle->rageActionCount_8e0b_ >= 20 || battle->rageActorCount_8e0c_ >= 20 || battle->rageTargetCount_8e0d_ >= 20 || battle->rageResultCount_8e0e_ >= 20) return;
    ActionActor_ov000_0215767c_6* actor;
    ActionTarget_ov000_0215767c_4* target;
    GameObject* enemy = GetEnemyByIndex_0200fea4(GameState::GetInstance(), enemyIndex);
    if (!enemy || !IsEnraged_ov000_02155154(enemy)) return;
    short rageTargetIndex = inline_ov000_0215a908(enemy);
    GameObject* rageTarget = GameState::GetInstance()->GetCombatantByIndex(rageTargetIndex);
    if (!rageTarget || IsDead_02010088((Struct_02010088*)rageTarget) || HasLeftBattle_ov000_02153c0c(rageTarget)) {
        ClearRage_02088e64((unsigned char*)enemy->currentStats_);
        ((Struct_ov000_0215a908_4*)enemy)->isEnragedByAction_182_ = 0;
        return;
    }
    ((Struct_ov000_0215a908_4*)enemy)->isRageMessagePending_181_ = 1;
    ((Struct_ov000_0215a908_4*)enemy)->isEnragedByAction_182_ = 0;
    BattleAction_ov000_0215767c_7* action = &battle->rageActions_6060_[battle->rageActionCount_8e0b_];
    InitBattleAction_ov000_02160030(action);
    actor = &battle->rageActors_6380_[battle->rageActorCount_8e0c_];
    memset(actor, 0, 0x30);
    actor->drainedCombatantIndex_1c_ = -1;
    actor->pNext_30_ = 0;
    target = &battle->rageTargets_6790_[battle->rageTargetCount_8e0d_];
    InitActionTarget_ov000_02157cdc(target);
    ActionResult_ov000_021584e8* result = &battle->rageResults_6a60_[battle->rageResultCount_8e0e_];
    memset(result, 0, 0x20);
    result->unknown_20_ = 0;
    action->unknown_0_ = 0x399;
    actor->combatantIndex_20_ = enemyIndex;
    actor->currHP_22_ = enemy->currentStats_->primaryStats.currHP;
    actor->currMP_24_ = enemy->currentStats_->primaryStats.currMP;
    SetActionResult_ov000_0215ccbc((int)battle, result, enemy, 0, inline_ov000_0215a908_2(enemy), inline_ov000_0215a908_3(enemy), 0, 0);
    AddActionResultMessage_ov000_0215a88c(battle, result, 0x212);
    target->combatantIndex_e_ = enemyIndex;
    target->indexCount_17_ = 1;
    target->rageTargetIndex_c_ = ((Struct_ov000_0215a908_2*)enemy->currentStats_)->rageTargetIndex_2e_;
    AppendTargetResult_ov000_0215ffc4(target, result, 0);
    AppendActionActor_ov000_02160068(action, actor);
    AppendActionTarget_ov000_021600cc(inline_ov000_0215a908_4(action), target);
    Struct_ov000_0215a908_3* monsterData = ((Struct_ov000_0215a908_4*)enemy)->pMonsterData_144_;
    if (IsInParty_02086ef0((Party_02048150*)GetParty_02010828(GameState::GetInstance()), target->rageTargetIndex_c_) && monsterData && monsterData->monsterId_8_ == 0x143) IncrementQuestBattleCounter_ov000_0215a8d4((unsigned char*)battle, 9);
    battle->rageActionCount_8e0b_++;
    battle->rageActorCount_8e0c_++;
    battle->rageTargetCount_8e0d_++;
    battle->rageResultCount_8e0e_++;
}
