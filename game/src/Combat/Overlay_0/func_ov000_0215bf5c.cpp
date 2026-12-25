#include <globaldefs.h>
#include "std_library_functions.h"

struct GameObject { char unknown_0_[0x138]; short* unknown_138_; int inline_ov000_0215bf5c() const { return unknown_138_[0]; } int inline_ov000_0215bf5c_2() const { return unknown_138_[1]; } };
class GameState { public: static GameState* GetInstance(); GameObject* GetCombatantByIndex(int); };
struct BattleAction_ov000_0215440c_2 { void* unknown_0_; void* unknown_4_; unsigned char actorCount_8_; };
struct Struct_ov000_0215bf5c_2 {
    void* unknown_0_; void* unknown_4_; void* pFirstSelfResult_8_; void* unknown_c_; void* pFirstReturnedDamage_10_;
    char unknown_14_[8]; short drainedCombatantIndex_1c_; char unknown_1e_[2]; unsigned short combatantIndex_20_; unsigned short unknown_22_,currMP_24_,unknown_26_;
    unsigned char selfResultCount_28_,recoveryResultCount_29_,returnedDamageCount_2a_; char unknown_2b_[5]; int pNext_30_;
};
struct Struct_ov000_0215bf5c_3 { unsigned long long flags_0_; };
struct Struct_ov000_0215bf5c_4 { unsigned short actionId_0_; char unknown_2_[9]; unsigned char flags_b_; };
struct Struct_ov000_0215bf5c_5 { char unknown_0_[0xe]; unsigned short combatantIndex_e_; char unknown_10_[7]; unsigned char indexCount_17_; };
struct Struct_ov000_0215bf5c_6 { char unknown_0_[0x20]; int pNext_20_; };
extern "C" Struct_ov000_0215bf5c_2* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2*,int);
extern "C" Struct_ov000_0215bf5c_3* GetActorResult_ov000_0215feb4(char*,int,int);
extern "C" void* GetNextBattleAction_ov000_0215e9d8(void*);
extern "C" void InitBattleAction_ov000_02160030(void*);
extern "C" void* GetNextActionActor_ov000_0215e918(void*);
extern "C" void* GetNextActionTarget_ov000_0215e938(void*);
extern "C" void InitActionTarget_ov000_02157cdc(void*);
extern "C" void AppendActorResult_ov000_0215fe84(void*,void*,int);
extern "C" void AppendTargetResult_ov000_0215ffc4(void*,void*,int);
struct BattleAction_ov000_0215767c_7; struct ActionActor_ov000_0215767c_6;
extern "C" void AppendActionActor_ov000_02160068(BattleAction_ov000_0215767c_7*,ActionActor_ov000_0215767c_6*);
struct BattleAction_ov000_0215767c_5; struct ActionTarget_ov000_0215767c_4;
extern "C" void AppendActionTarget_ov000_021600cc(BattleAction_ov000_0215767c_5*,ActionTarget_ov000_0215767c_4*);
extern "C" {
GameObject* _ZN9GameState19GetCombatantByIndexEi(GameState*,int);
int HasActionResultFlag_ov000_0215fd90(Struct_ov000_0215bf5c_3*,int);
Struct_ov000_0215bf5c_6* GetNextActionResult_ov000_0215e958(void*);
void SetActionResult_ov000_0215ccbc(void*,Struct_ov000_0215bf5c_6*,GameObject*,short,short,short,unsigned long long,unsigned char);
}

struct Struct_ov000_0215bf5c { char unknown_0_[0x8e00]; unsigned char actorCount_8e00_,targetCount_8e01_,resultCount_8e02_; char unknown_8e03_[0x21]; int actionCount_8e24_; };

static inline GameObject* inline_02000c9c_5(int arg0) { return GameState::GetInstance()->GetCombatantByIndex(arg0); }
static inline int inline_ov000_0215bf5c_3(Struct_ov000_0215bf5c_2* arg0) { return arg0->selfResultCount_28_; }

// USA: MoveActorDamageToNewAction_ov000_0215bf5c
extern "C" ARM void MoveActorDamageToNewAction_ov000_0215bf5c(Struct_ov000_0215bf5c* battle,BattleAction_ov000_0215440c_2* action) {
    for (int i=0;i<action->actorCount_8_;i++) {
        Struct_ov000_0215bf5c_2* actor=GetActionActor_ov000_02160094(action,i);
        if (!actor) continue;
        Struct_ov000_0215bf5c_3* selfResult;
        bool isReplenishing;bool isReturnedDamageMoved;
        Struct_ov000_0215bf5c_4* newAction;
        Struct_ov000_0215bf5c_5* newTarget;
        Struct_ov000_0215bf5c_6* newResult;
        int combatantIndex=(short)actor->combatantIndex_20_;
        GameState* gameState=GameState::GetInstance();
        GameObject* combatant=gameState->GetCombatantByIndex(combatantIndex);
        if (!combatant) continue;
        int movableResultCount=inline_ov000_0215bf5c_3(actor);
        selfResult=GetActorResult_ov000_0215feb4((char*)actor,i,2);
        isReplenishing=false; isReturnedDamageMoved=0;
        if (selfResult && (HasActionResultFlag_ov000_0215fd90(selfResult,0x22) || HasActionResultFlag_ov000_0215fd90(selfResult,0x25))) isReplenishing=true;
        if (!isReplenishing && !actor->recoveryResultCount_29_) { isReturnedDamageMoved=1;movableResultCount+=actor->returnedDamageCount_2a_; }
        if (movableResultCount<=0) continue;
        newAction=(Struct_ov000_0215bf5c_4*)GetNextBattleAction_ov000_0215e9d8(battle);
        if (!newAction) continue;
        InitBattleAction_ov000_02160030(newAction);
        Struct_ov000_0215bf5c_2* newActor=(Struct_ov000_0215bf5c_2*)GetNextActionActor_ov000_0215e918(battle);
        if (!newActor) continue;
        memset(newActor,0,0x30);newActor->drainedCombatantIndex_1c_=-1;newActor->pNext_30_=0;
        newTarget=(Struct_ov000_0215bf5c_5*)GetNextActionTarget_ov000_0215e938(battle);
        if (!newTarget) continue;
        InitActionTarget_ov000_02157cdc(newTarget);
        newResult=GetNextActionResult_ov000_0215e958(battle);
        if (!newResult) continue;
        memset(newResult,0,0x20);newResult->pNext_20_=0;
        newAction->actionId_0_=0x3ae;
        int isSelfResultMoved=0;
        if (selfResult && ((selfResult->flags_0_&2ULL) || (selfResult->flags_0_&4ULL) || (selfResult->flags_0_&0x10ULL) || (selfResult->flags_0_&0x2000ULL))) {
            AppendActorResult_ov000_0215fe84(newActor,selfResult,2);
            actor->pFirstSelfResult_8_=0;actor->selfResultCount_28_=0;isSelfResultMoved=1;
        }
        if (!isSelfResultMoved && !isReturnedDamageMoved) continue;
        if (isReturnedDamageMoved) {
            newActor->pFirstReturnedDamage_10_=actor->pFirstReturnedDamage_10_;newActor->returnedDamageCount_2a_=actor->returnedDamageCount_2a_;
            actor->pFirstReturnedDamage_10_=0;actor->returnedDamageCount_2a_=0;
        }
        newActor->combatantIndex_20_=actor->combatantIndex_20_;newActor->currMP_24_=actor->currMP_24_;
        int currMP=combatant->inline_ov000_0215bf5c_2();
        int currHP=combatant->inline_ov000_0215bf5c();
        SetActionResult_ov000_0215ccbc(battle,newResult,combatant,0,currHP,currMP,0,0);
        newTarget->combatantIndex_e_=actor->combatantIndex_20_;newTarget->indexCount_17_=1;
        AppendTargetResult_ov000_0215ffc4(newTarget,newResult,0);
        newAction->flags_b_|=4;
        AppendActionActor_ov000_02160068((BattleAction_ov000_0215767c_7*)newAction,(ActionActor_ov000_0215767c_6*)newActor);
        AppendActionTarget_ov000_021600cc((BattleAction_ov000_0215767c_5*)newAction,(ActionTarget_ov000_0215767c_4*)newTarget);
        battle->actionCount_8e24_++;battle->actorCount_8e00_++;battle->targetCount_8e01_++;battle->resultCount_8e02_++;
    }
}
