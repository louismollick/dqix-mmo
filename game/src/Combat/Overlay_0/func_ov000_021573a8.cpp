#include <globaldefs.h>

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif
struct Struct_ov000_021573a8_2 { unsigned short currHP_0_,currMP_2_,unknown_4_,maxMP_6_; char unknown_8_[0x41];unsigned char mpAbsorptionSusceptibility_49_; };
struct Struct_ov000_021573a8 { char unknown_0_[0x10];unsigned int unknown_10_0_:19,hasMPAbsorbingAttack_12_3_:1,unknown_12_4_:12; };
struct GameObject { char unknown_0_[0x138];Struct_ov000_021573a8_2* unknown_138_;char unknown_13c_[0xc];Struct_ov000_021573a8* unknown_148_; unsigned int inline_ov000_021573a8()const{return unknown_138_->currMP_2_;} unsigned int inline_ov000_021573a8_2()const{return unknown_138_->maxMP_6_;} };
class GameState {public:static GameState* GetInstance();GameObject* GetCombatantByIndex(int);};
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState*,int);extern "C" GameObject* GetEnemyByIndex_0200fea4(GameState*,int);
struct Struct_02085c80 {char unknown_0_[0x29c];unsigned int unknown_29c_0_:4,weaponType_29c_4_:5,unknown_29d_1_:23;char unknown_2a0_[0xc];short weaponItemId_2ac_;};
extern "C" unsigned char* func_02053c6c(unsigned char*);
extern "C" float func_02084fc8(char*);extern "C" int func_02085c80(Struct_02085c80*);
struct Random;int NextRandomMax(Random*,int);float NextRandomFloatBetween(Random*,float,float);
#define IsParty(n) ((n)>=0&&(n)<=3?1:0)
// USA: RollMPAbsorption_ov000_021573a8
extern "C" ARM int RollMPAbsorption_ov000_021573a8(Random* random,int actorIndex,int targetIndex,int damage){
 if(damage<=0)return 0;
 GameState* gameState=GameState::GetInstance();
 GameObject* target=GameState::GetInstance()->GetCombatantByIndex(targetIndex);
 if(!target)return 0;
 float absorbedMP;
 if(IsParty(actorIndex)) {
  GameObject* partyMember=GetPartyMemberBaseByIndex_0200ff1c(gameState,actorIndex);if(!partyMember)return 0;
  Struct_02085c80* memberData=(Struct_02085c80*)func_02053c6c((unsigned char*)partyMember);if(!memberData)return 0;
  if(memberData->weaponItemId_2ac_<=0)return 0;if(memberData->weaponType_29c_4_!=3)return 0;
  {unsigned int maxMP=partyMember->inline_ov000_021573a8_2();unsigned int currMP=partyMember->inline_ov000_021573a8();if(currMP>=maxMP)return 0;}
  float susceptibility=(float)(int)target->unknown_138_->mpAbsorptionSusceptibility_49_;if(susceptibility<=0)return 0;
  susceptibility/=100.0f;
  float equipmentAbsorptionRate=func_02084fc8((char*)memberData);
  float skillAbsorptionBonus=(float)func_02085c80(memberData);
  float absorptionRate=(equipmentAbsorptionRate+skillAbsorptionBonus)/100.0f;
  float maxAbsorption=(float)damage*absorptionRate;
  int extraMP=NextRandomMax(random,2);
  float rolledAbsorption=NextRandomFloatBetween(random,0,maxAbsorption);
  absorbedMP=1.0f+(float)extraMP;
  absorbedMP+=susceptibility*rolledAbsorption;
  if(equipmentAbsorptionRate+skillAbsorptionBonus<absorbedMP)absorbedMP=equipmentAbsorptionRate+skillAbsorptionBonus;
  unsigned int targetCurrMP=target->unknown_138_->currMP_2_;if((float)targetCurrMP<absorbedMP)absorbedMP=(float)targetCurrMP;
 }else {
  GameObject* enemy=GetEnemyByIndex_0200fea4(GameState::GetInstance(),actorIndex);if(!enemy)return 0;
  if(!enemy->unknown_148_)return 0;if(!enemy->unknown_148_->hasMPAbsorbingAttack_12_3_)return 0;
  if(enemy->unknown_138_->currMP_2_<0xff&&enemy->unknown_138_->currMP_2_>=enemy->unknown_138_->maxMP_6_)return 0;
  int extraMP=NextRandomMax(random,2);
  absorbedMP=0.1f*(float)damage;
  absorbedMP+=1.0f+(float)extraMP;
  unsigned int targetCurrMP=target->unknown_138_->currMP_2_;if((float)targetCurrMP<absorbedMP)absorbedMP=(float)targetCurrMP;
 }
 return (int)absorbedMP;
}
