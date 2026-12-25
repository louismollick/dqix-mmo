#include <globaldefs.h>
#include "Resource/ActionDataTables.h"
struct Struct_ov000_021537b8_5 {unsigned short unknown_0_,currMP_2_;char unknown_4_[0x1d];unsigned char stance_21_;char unknown_22_[0x1a];unsigned char unknown_3c_;};
struct GameObject {char unknown_0_[0xc1];unsigned char unknown_c1_0_:4,unknown_c1_4_:4;char unknown_c2_[0x76];Struct_ov000_021537b8_5* unknown_138_;
#if defined(jpn)
char unknown_13c_[8];
#else
char unknown1_13c_[20];
#endif
unsigned char* unknown_150_;};
class GameState {public:static GameState* GetInstance();GameObject* GetCombatantByIndex(int);};
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState*,int);extern "C" int HasZeroMPCost_ov000_02153a8c(GameObject*);extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char*);
struct Struct_ov000_021537b8_4 {char unknown_0_[8];unsigned int mpCost_8_0_:8,unknown_9_0_:24;unsigned int unknown_c_,flags_10_;char unknown_14_[4];unsigned int unknown_18_0_:12,unknown_19_4_:4,unknown_1a_0_:16;};
extern "C" Struct_ov000_021537b8_4* FindActionData_02079e2c(char*,int);extern "C" int HasLearnedSkillEntry_02083b00(unsigned char*,int);extern "C" unsigned int GetSkillAdjustedMPCost_020dd290(void*,unsigned int);extern "C" void ReduceCombatantMP_ov000_0215a124(void*,int,int);extern "C" void* GetBattleScene_ov000_02160130();extern "C" void* GetBattleUI_ov000_02160f08(void*);
struct Struct_ov000_021537b8_6;extern "C" void SetPartyMemberPanelMP_ov000_02176150(Struct_ov000_021537b8_6*,unsigned short);extern "C" void func_02088db8(unsigned char*);struct Struct_02010604;extern "C" void SetMotion_02033b88(Struct_02010604*,int);
struct Struct_ov000_021537b8 {unsigned short unknown_0_,unknown_2_;char unknown_4_[5];unsigned char targetCount_9_;};
struct Struct_ov000_021537b8_2 {char unknown_0_[0xe];short currMP_e_;char unknown_10_[0x3c];int memberIndex_4c_;
#if defined(jpn)
char unknown_50_[0x438];
#else
char unknown1_50_[0x3f8];
#endif
};
struct Struct_ov000_021537b8_3 {char unknown_0_[0x958];Struct_ov000_021537b8_2 panels_958_[4];};
struct Struct_ov000_02182e24 {short actionId_0_,stance_2_,idlePose_4_;};extern "C" const Struct_ov000_02182e24 gStanceActionTable_ov000_02182e24[];
inline int inline_ov000_021537b8(int arg0){return (arg0>=0&&arg0<=3)?1:0;}
inline GameObject* inline_ov000_021537b8_2(int arg0){GameState* var0=GameState::GetInstance();return var0->GetCombatantByIndex(arg0);}
// USA: ApplyStanceAction_ov000_021537b8
extern "C" ARM void ApplyStanceAction_ov000_021537b8(void* battle,int combatantIndex,Struct_ov000_021537b8* action){
 GameState* gameState=GameState::GetInstance();GameObject* combatant=inline_ov000_021537b8_2(combatantIndex);if(!combatant)return;if(GetUnwinnableBattleKind_ov000_0215fc60((char*)battle))return;
 Struct_ov000_021537b8_4* actionData=FindActionData_02079e2c((char*)GetActionTables_020797dc(),(short)action->unknown_0_);if(!actionData)return;
 int hasMPCost=1;if(!inline_ov000_021537b8(combatantIndex)&&combatant->unknown_138_->currMP_2_>=255)hasMPCost=0;if(HasZeroMPCost_ov000_02153a8c(combatant))hasMPCost=0;
 if(hasMPCost){
  int mpCost=actionData->mpCost_8_0_;if(inline_ov000_021537b8(combatantIndex)){GameObject* partyMember=GetPartyMemberBaseByIndex_0200ff1c(gameState,combatantIndex);if(partyMember&&HasLearnedSkillEntry_02083b00(partyMember->unknown_150_,0x106))mpCost=GetSkillAdjustedMPCost_020dd290(partyMember,mpCost);}
  int isMPInsufficient=0;if(actionData->mpCost_8_0_<255){if(combatant->unknown_138_->currMP_2_<mpCost)isMPInsufficient=1;}else if(combatant->unknown_138_->currMP_2_==0)isMPInsufficient=1;
  if(!isMPInsufficient){
   ReduceCombatantMP_ov000_0215a124(battle,combatantIndex,mpCost);Struct_ov000_021537b8_3* battleUI=(Struct_ov000_021537b8_3*)GetBattleUI_ov000_02160f08(GetBattleScene_ov000_02160130());Struct_ov000_021537b8_2* memberPanel;
   if(inline_ov000_021537b8(combatantIndex)){for(int i=0;i<4;i++){if(battleUI->panels_958_[i].memberIndex_4c_==combatantIndex){memberPanel=&battleUI->panels_958_[i];goto found;}}}
   memberPanel=0;
found:
   if(memberPanel){int currMP=combatant->unknown_138_->currMP_2_;SetPartyMemberPanelMP_ov000_02176150((Struct_ov000_021537b8_6*)memberPanel,currMP);memberPanel->currMP_e_=currMP;}
  }else{
   unsigned short failureActionId=0x1f8;if(actionData->unknown_19_4_==1)failureActionId=0x3a9;action->unknown_2_=action->unknown_0_;action->targetCount_9_=0;action->unknown_0_=failureActionId;
   if(actionData->flags_10_&1)combatant->unknown_138_->unknown_3c_|=8;else combatant->unknown_138_->unknown_3c_|=0x20;return;
  }
 }
 if(action->unknown_0_==0x1dc){func_02088db8((unsigned char*)combatant->unknown_138_);combatant->unknown_c1_4_=1;SetMotion_02033b88((Struct_02010604*)combatant,0);return;}
 unsigned char stance=0;int idlePose=0;const Struct_ov000_02182e24* stanceEntry=gStanceActionTable_ov000_02182e24;
 while(stanceEntry->actionId_0_!=-1){if(stanceEntry->actionId_0_==action->unknown_0_){stance=(unsigned char)stanceEntry->stance_2_;idlePose=(unsigned char)stanceEntry->idlePose_4_;break;}stanceEntry++;}
 combatant->unknown_138_->stance_21_=stance;combatant->unknown_c1_4_=(unsigned char)idlePose;SetMotion_02033b88((Struct_02010604*)combatant,0);
}
