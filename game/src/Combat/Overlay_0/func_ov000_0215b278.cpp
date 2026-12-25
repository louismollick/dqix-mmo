#include <globaldefs.h>
#include "std_library_functions.h"
union Struct_ov000_021573a8_2 { struct { short unknown1_0_,unknown1_2_; }; struct { unsigned short currHP_0_,currMP_2_; }; };
struct GameObject { char unknown_0_[0x138]; Struct_ov000_021573a8_2* unknown_138_; int inline_ov000_0215b278() const { return unknown_138_->unknown1_0_; } int inline_ov000_0215b278_2() const { return unknown_138_->unknown1_2_; } };
class GameState { public: static GameState* GetInstance(); GameObject* GetCombatantByIndex(int); };
struct BattleAction_ov000_0215440c_2 { void* unknown_0_; void* unknown_4_; unsigned char actorCount_8_; };
struct Struct_ov000_0215b278 { void* unknown_0_[6]; char unknown_18_[4]; short drainedCombatantIndex_1c_,unknown_1e_; unsigned short combatantIndex_20_,unknown_22_,currMP_24_; unsigned char resultCounts_26_[6],unknown_2c_,unknown_2d_; char unknown_2e_[2]; int pNext_30_; };
struct Struct_ov000_021537b8 { unsigned short unknown_0_; char unknown_2_[9]; unsigned char flags_b_; };
struct Struct_ov000_0215b278_2 { char unknown_0_[0xe]; unsigned short combatantIndex_e_; char unknown_10_[7]; unsigned char indexCount_17_; };
struct Struct_ov000_0215b278_3 { char unknown_0_[0x20]; int pNext_20_; };
extern "C" Struct_ov000_0215b278* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2*,int);
extern "C" void* GetNextBattleAction_ov000_0215e9d8(void*);
extern "C" void InitBattleAction_ov000_02160030(void*);
extern "C" void* GetNextActionActor_ov000_0215e918(void*);
extern "C" void* GetNextActionTarget_ov000_0215e938(void*);
extern "C" void InitActionTarget_ov000_02157cdc(void*);
extern "C" void AppendTargetResult_ov000_0215ffc4(void*,void*,int);
extern "C" void AddActionResultMessage_ov000_0215a88c(void*,void*,int);
struct BattleAction_ov000_0215767c_7; struct ActionActor_ov000_0215767c_6; struct BattleAction_ov000_0215767c_5; struct ActionTarget_ov000_0215767c_4;
extern "C" void AppendActionActor_ov000_02160068(BattleAction_ov000_0215767c_7*,ActionActor_ov000_0215767c_6*);
extern "C" void AppendActionTarget_ov000_021600cc(BattleAction_ov000_0215767c_5*,ActionTarget_ov000_0215767c_4*);
extern "C" { Struct_ov000_0215b278_3* GetNextActionResult_ov000_0215e958(void*); void SetActionResult_ov000_0215ccbc(void*,Struct_ov000_0215b278_3*,GameObject*,short,short,short,unsigned long long,unsigned char); }
inline int inline_ov000_021537b8(unsigned short arg0) { int var0=0; if(arg0<=3) var0=1; return var0; }
struct BattleAction_ov000_0215440c { unsigned short unknown_0_; char unknown_2_[7]; unsigned char targetCount_9_; };
struct Entry { char unknown_0_[0xe]; short unknown_e_; char unknown_10_[0xd]; unsigned char unknown_1d_0_:1, unknown_1d_1_:1, unknown_1d_2_:6; };
extern "C" Entry* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c*,int);
// USA: SplitOmnipotenseTargets_ov000_0215b278
extern "C" ARM void SplitOmnipotenseTargets_ov000_0215b278(unsigned char* battle,BattleAction_ov000_0215440c* action) {
 if(action->unknown_0_!=0x20b) return;
 for(int i=0;i<action->targetCount_9_;i++) {
  Entry* target=GetActionTarget_ov000_021600f8(action,i);
  if(!target) continue;
  int combatantIndex=target->unknown_e_;
  GameState* gameState=GameState::GetInstance();
  GameObject* combatant=gameState->GetCombatantByIndex(combatantIndex);
  if(!combatant) continue;
  Struct_ov000_021537b8* targetAction=(Struct_ov000_021537b8*)GetNextBattleAction_ov000_0215e9d8(battle);
  if(!targetAction) continue; InitBattleAction_ov000_02160030(targetAction);
  Struct_ov000_0215b278* newActor=(Struct_ov000_0215b278*)GetNextActionActor_ov000_0215e918(battle);
  if(!newActor) continue; memset(newActor,0,0x30);newActor->drainedCombatantIndex_1c_=-1;newActor->pNext_30_=0;
  Struct_ov000_0215b278_2* copiedTarget=(Struct_ov000_0215b278_2*)GetNextActionTarget_ov000_0215e938(battle);
  if(!copiedTarget) continue;InitActionTarget_ov000_02157cdc(copiedTarget);
  targetAction->unknown_0_=0x3b1;
  newActor->combatantIndex_20_=target->unknown_e_;newActor->unknown_22_=combatant->unknown_138_->currHP_0_;newActor->currMP_24_=combatant->unknown_138_->currMP_2_;
  memcpy(copiedTarget,target,0x24);
  AppendActionActor_ov000_02160068((BattleAction_ov000_0215767c_7*)targetAction,(ActionActor_ov000_0215767c_6*)newActor);
  AppendActionTarget_ov000_021600cc((BattleAction_ov000_0215767c_5*)targetAction,(ActionTarget_ov000_0215767c_4*)copiedTarget);
  targetAction->flags_b_|=4;
  (*(int*)(battle+0x8e24))++; battle[0x8e00]++;battle[0x8e01]++;
  if(target->unknown_1d_1_) {
   Struct_ov000_021537b8* tensionAction=(Struct_ov000_021537b8*)GetNextBattleAction_ov000_0215e9d8(battle);
   if(!tensionAction) continue;InitBattleAction_ov000_02160030(tensionAction);
   newActor=(Struct_ov000_0215b278*)GetNextActionActor_ov000_0215e918(battle);
   if(!newActor) continue;memset(newActor,0,0x30);newActor->drainedCombatantIndex_1c_=-1;newActor->pNext_30_=0;
   Struct_ov000_0215b278_2* tensionTarget=(Struct_ov000_0215b278_2*)GetNextActionTarget_ov000_0215e938(battle);
   if(!tensionTarget) continue;InitActionTarget_ov000_02157cdc(tensionTarget);
   Struct_ov000_0215b278_3* tensionResult=GetNextActionResult_ov000_0215e958(battle);
   if(!tensionResult)continue;memset(tensionResult,0,0x20);tensionResult->pNext_20_=0;
   tensionAction->unknown_0_=0x39c;
   newActor->combatantIndex_20_=target->unknown_e_;newActor->unknown_22_=combatant->unknown_138_->currHP_0_;newActor->currMP_24_=combatant->unknown_138_->currMP_2_;
   tensionAction->flags_b_|=4;
   {int currMP=combatant->inline_ov000_0215b278_2();int currHP=combatant->inline_ov000_0215b278();
   SetActionResult_ov000_0215ccbc(battle,tensionResult,combatant,0,currHP,currMP,0,0);}
   AddActionResultMessage_ov000_0215a88c(battle,tensionResult,0x35);
   tensionTarget->combatantIndex_e_=target->unknown_e_;tensionTarget->indexCount_17_=1;
   AppendTargetResult_ov000_0215ffc4(tensionTarget,tensionResult,0);
   battle[0x8e02]++;
   AppendActionActor_ov000_02160068((BattleAction_ov000_0215767c_7*)tensionAction,(ActionActor_ov000_0215767c_6*)newActor);
   AppendActionTarget_ov000_021600cc((BattleAction_ov000_0215767c_5*)tensionAction,(ActionTarget_ov000_0215767c_4*)tensionTarget);
   (*(int*)(battle+0x8e24))++; battle[0x8e00]++;battle[0x8e01]++;battle[0x8e02]++;
  }
 }
}
