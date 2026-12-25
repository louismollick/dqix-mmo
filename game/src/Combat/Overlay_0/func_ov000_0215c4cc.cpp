#include <globaldefs.h>
#include <GameState/GameState.h>
#include <std_library_functions.h>

struct BattleAction_ov000_0215767c_7 { short unknown_0_; char unknown_2_[0x26]; };
struct BattleAction_ov000_0215767c_5;
struct ActionActor_ov000_0215767c_6 { char unknown_0_[0x1c]; short drainedCombatantIndex_1c_; char unknown_1e_[2]; short combatantIndex_20_; unsigned short currHP_22_; unsigned short currMP_24_; char unknown_26_[0xa]; ActionActor_ov000_0215767c_6* pNext_30_; };
struct ActionTarget_ov000_0215767c_4 { char unknown_0_[0xe]; short combatantIndex_e_; char unknown_10_[7]; unsigned char indexCount_17_; char unknown_18_[8]; ActionTarget_ov000_0215767c_4* pNext_20_; };
struct ActionResult_ov000_021584e8 { char unknown_0_[0x20]; ActionResult_ov000_021584e8* unknown_20_; };
struct Struct_ov000_0215a908 { char unknown_0_[0x8e00]; unsigned char actorCount_8e00_; unsigned char targetCount_8e01_; unsigned char resultCount_8e02_; char unknown_8e03_[0x21]; int actionCount_8e24_; };
struct Struct_ov000_0215a908_2 { char unknown_0_[0x2e]; short rageTargetIndex_2e_; };
struct Struct_02010088;
extern "C" int CollectEnemyCombatantIndices_ov000_0215eb1c(Struct_ov000_0215a908*, short*, int, int);
extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState*, int);
extern "C" int IsEnraged_ov000_02155154(GameObject*);
extern "C" int IsDead_02010088(Struct_02010088*);
extern "C" int HasLeftBattle_ov000_02153c0c(GameObject*);
extern "C" void SetEnemyRageSubsided_020488cc(unsigned char*, int);
extern "C" void ClearRage_02088e64(unsigned char*);
extern "C" void* GetNextBattleAction_ov000_0215e9d8(void*);
extern "C" void InitBattleAction_ov000_02160030(void*);
extern "C" void* GetNextActionActor_ov000_0215e918(void*);
extern "C" void* GetNextActionTarget_ov000_0215e938(void*);
extern "C" void InitActionTarget_ov000_02157cdc(void*);
extern "C" ActionResult_ov000_021584e8* GetNextActionResult_ov000_0215e958(Struct_ov000_0215a908*);
extern "C" void SetActionResult_ov000_0215ccbc(int, ActionResult_ov000_021584e8*, GameObject*, short, short, short, unsigned long long, unsigned char);
extern "C" void AddActionResultMessage_ov000_0215a88c(void*, void*, int);
extern "C" void AppendTargetResult_ov000_0215ffc4(void*, void*, int);
extern "C" void AppendActionActor_ov000_02160068(BattleAction_ov000_0215767c_7*, ActionActor_ov000_0215767c_6*);
extern "C" void AppendActionTarget_ov000_021600cc(BattleAction_ov000_0215767c_5*, ActionTarget_ov000_0215767c_4*);
extern short gInitialEnemyCombatantIndices_ov000_02182c24[8];
static inline short inline_ov000_0215a908(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return ((Struct_ov000_0215a908_2*)arg0->currentStats_)->rageTargetIndex_2e_; }
static inline short inline_ov000_0215a908_2(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return arg0->currentStats_->primaryStats.currHP; }
static inline short inline_ov000_0215a908_3(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return arg0->currentStats_->primaryStats.currMP; }
static inline short inline_ov000_0215c4cc(short* arg0, int arg1) { SDK_NULL_ASSERT(arg0); return arg0[arg1]; }

// USA: EndRageAtGoneTargets_ov000_0215c4cc
extern "C" ARM void EndRageAtGoneTargets_ov000_0215c4cc(Struct_ov000_0215a908* battle) {
    short enemyIndices[8];
    unsigned short* source = (unsigned short*)gInitialEnemyCombatantIndices_ov000_02182c24;
    int remaining = 8;
    unsigned short* destination = (unsigned short*)enemyIndices;
    do { *destination = *source++; destination++; } while (--remaining);
    int enemyCount = CollectEnemyCombatantIndices_ov000_0215eb1c(battle, enemyIndices, 8, 1);
    for (int i = 0; i < enemyCount; i++) {
        short enemyIndex = inline_ov000_0215c4cc(enemyIndices, i);
        GameObject* enemy = GetEnemyByIndex_0200fea4(GameState::GetInstance(), enemyIndex);
        if (!enemy || !IsEnraged_ov000_02155154(enemy)) continue;
        short rageTargetIndex = inline_ov000_0215a908(enemy);
        GameObject* rageTarget = GameState::GetInstance()->GetCombatantByIndex(rageTargetIndex);
        if (rageTarget && !IsDead_02010088((Struct_02010088*)rageTarget) && !HasLeftBattle_ov000_02153c0c(rageTarget)) continue;
        SetEnemyRageSubsided_020488cc((unsigned char*)enemy, 1);
        ClearRage_02088e64((unsigned char*)enemy->currentStats_);
        BattleAction_ov000_0215767c_7* action = (BattleAction_ov000_0215767c_7*)GetNextBattleAction_ov000_0215e9d8(battle);
        if (!action) continue;
        InitBattleAction_ov000_02160030(action);
        ActionActor_ov000_0215767c_6* actor = (ActionActor_ov000_0215767c_6*)GetNextActionActor_ov000_0215e918(battle);
        if (!actor) continue;
        memset(actor, 0, 0x30);
        actor->drainedCombatantIndex_1c_ = -1;
        actor->pNext_30_ = 0;
        ActionTarget_ov000_0215767c_4* target = (ActionTarget_ov000_0215767c_4*)GetNextActionTarget_ov000_0215e938(battle);
        if (!target) continue;
        InitActionTarget_ov000_02157cdc(target);
        ActionResult_ov000_021584e8* result = GetNextActionResult_ov000_0215e958(battle);
        if (!result) continue;
        memset(result, 0, 0x20);
        result->unknown_20_ = 0;
        action->unknown_0_ = 0x3ab;
        actor->combatantIndex_20_ = enemyIndices[i];
        actor->currHP_22_ = enemy->currentStats_->primaryStats.currHP;
        actor->currMP_24_ = enemy->currentStats_->primaryStats.currMP;
        SetActionResult_ov000_0215ccbc((int)battle, result, enemy, 0, inline_ov000_0215a908_2(enemy), inline_ov000_0215a908_3(enemy), 0, 0);
        AddActionResultMessage_ov000_0215a88c(battle, result, 0x164);
        target->combatantIndex_e_ = enemyIndices[i];
        target->indexCount_17_ = 1;
        AppendTargetResult_ov000_0215ffc4(target, result, 0);
        battle->resultCount_8e02_++;
        AppendActionActor_ov000_02160068(action, actor);
        AppendActionTarget_ov000_021600cc((BattleAction_ov000_0215767c_5*)action, target);
        battle->actionCount_8e24_++;
        battle->actorCount_8e00_++;
        battle->targetCount_8e01_++;
        battle->resultCount_8e02_++;
    }
}
