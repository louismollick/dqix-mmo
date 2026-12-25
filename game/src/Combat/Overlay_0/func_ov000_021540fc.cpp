#include <globaldefs.h>
#include "Resource/ActionDataTables.h"
#include "std_library_functions.h"
struct GameObject {char unknown_0_[0x138];void* unknown_138_;
#if defined(jpn)
char unknown_13c_[8];
#else
char unknown1_13c_[20];
#endif
unsigned char* unknown_150_;};
class GameState {public:static GameState* GetInstance();};
struct Struct_ov000_021537b8_4 {char unknown_0_[8];unsigned int mpCost_8_0_:8,unknown_9_0_:2,unknown_9_2_:22;char unknown_c_[8];unsigned int unknown_14_0_:28,targetScope_17_4_:4;unsigned int unknown_18_0_:5,effectType_18_5_:7,unknown_19_4_:20;unsigned int unknown_1c_0_:14,pickMode_1d_6_:5,unknown_1e_3_:13;};
extern "C" Struct_ov000_021537b8_4* FindActionData_02079e2c(char*,int);extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState*,int);extern "C" int IsConfused_ov000_021543f4(GameObject*);
struct Struct_ov000_021540fc {unsigned short unknown_0_;unsigned char targetIndex_2_,targetGroup_3_;};struct Struct_02053dc0;extern "C" Struct_ov000_021540fc* GetBattleCommand_02053dc0(Struct_02053dc0*);
extern "C" int HasLearnedSkillEntry_02083b00(unsigned char*,int);extern "C" void ReplaceUnavailableTargetIndex_ov000_02153cc0(int,int,int*);
struct Random;extern "C" int func_ov000_0215fbe0(Random*,int);int NextRandomMax(Random*,int);
struct Struct_ov000_021540fc_2 {unsigned int unknown_0_0_:1,hitsWholeSide_0_1_:1,unknown_0_2_:30;};struct Struct_ov000_02182ae4 {short combatantIndices_0_[8];};
extern "C" {extern const Struct_ov000_02182ae4 gInitialPickedTargetIndices_ov000_02182b74;int func_ov000_02153f98(void*,int,int,short*);void func_ov000_02153aa4(void*,int,int*);void func_ov000_02153c24(void*,int*);int CollectEnemyGroupCombatantIndices_ov000_02153e78(void*,short*,int,int,int);int CollectEnemyCombatantIndices_ov000_0215eb1c(void*,short*,int,int);int CollectPartyCombatantIndices_ov000_0215e9fc(void*,short*,int,int);}
// USA: CollectPartyMemberActionTargets_ov000_021540fc
extern "C" ARM int CollectPartyMemberActionTargets_ov000_021540fc(Random* battle,int actorIndex,int actionId,short* targetIndices){
 GameState* gameState=GameState::GetInstance();Struct_ov000_021537b8_4* actionData=FindActionData_02079e2c((char*)GetActionTables_020797dc(),(short)actionId);if(!actionData)return 0;
 GameObject* member=GetPartyMemberBaseByIndex_0200ff1c(gameState,actorIndex);if(!member)return 0;
 if(IsConfused_ov000_021543f4(member))return func_ov000_02153f98(battle,actorIndex,actionId,targetIndices);
 Struct_ov000_021540fc* battleCommand=GetBattleCommand_02053dc0((Struct_02053dc0*)member);if(!battleCommand)return 0;
 int targetCount=0;int targetSide=actionData->unknown_9_0_;int targetScope=actionData->targetScope_17_4_;
 if(targetScope==6){if(HasLearnedSkillEntry_02083b00(member->unknown_150_,0xe6))targetScope=3;else targetScope=2;}
 if(targetScope==5){Struct_ov000_021540fc_2* scopeChoice=(Struct_ov000_021540fc_2*)(member->unknown_150_+0x2f4);if(!scopeChoice)return 0;if(scopeChoice->hitsWholeSide_0_1_)targetScope=3;else if(scopeChoice->unknown_0_0_)targetScope=4;else targetScope=2;}
 if(targetScope==1){targetIndices[targetCount++]=actorIndex;}
 else if(targetSide==1){
  if(targetScope==2){int targetIndex=battleCommand->targetIndex_2_;func_ov000_02153aa4(battle,battleCommand->targetGroup_3_,&targetIndex);targetIndices[targetCount++]=targetIndex;}
  else if(targetScope==4){int targetGroup=battleCommand->targetGroup_3_;func_ov000_02153c24(battle,&targetGroup);targetCount=CollectEnemyGroupCombatantIndices_ov000_02153e78(battle,targetIndices,8,targetGroup,1);}
  else if(targetScope==3)targetCount=CollectEnemyCombatantIndices_ov000_0215eb1c(battle,targetIndices,8,1);
 }else if(targetSide==2){
  if(targetScope==2||targetScope==7||targetScope==8){int allyIndex=battleCommand->targetIndex_2_;if(actionData->effectType_18_5_!=0x12)ReplaceUnavailableTargetIndex_ov000_02153cc0((int)battle,actorIndex,&allyIndex);targetIndices[targetCount++]=allyIndex;}
  else if(targetScope==3||targetScope==4){if(actionData->effectType_18_5_!=0x21)targetCount=CollectPartyCombatantIndices_ov000_0215e9fc(battle,targetIndices,8,1);else targetCount=CollectPartyCombatantIndices_ov000_0215e9fc(battle,targetIndices,8,0);}
 }
 Struct_ov000_02182ae4 picks(gInitialPickedTargetIndices_ov000_02182b74);short* pickList=picks.combatantIndices_0_;int pickCount=func_ov000_0215fbe0(battle,(signed char)actionData->pickMode_1d_6_);
 if(pickCount>0){for(int i=0;i<pickCount;i++){pickList[i]=targetIndices[NextRandomMax(battle,targetCount)];}memset(targetIndices,0,targetCount*2);memcpy(targetIndices,picks.combatantIndices_0_,pickCount*2);targetCount=pickCount;}
 return targetCount;
}
