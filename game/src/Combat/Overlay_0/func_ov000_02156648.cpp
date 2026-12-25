#include <globaldefs.h>
struct Struct_ov000_021537b8_5 {char unknown_0_[0x10];unsigned int unknown_10_0_:10,magicalMight_11_2_:10,magicalMending_12_4_:10,unknown_13_6_:2;unsigned int statusFlags_14_;};
struct GameObject {char unknown_0_[0x138];Struct_ov000_021537b8_5* unknown_138_;
#if defined(jpn)
char unknown_13c_[8];
#else
char unknown1_13c_[20];
#endif
unsigned char* unknown_150_;
};
class GameState {public:static GameState* GetInstance();GameObject* GetCombatantByIndex(int);};
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState*,int);
extern "C" int func_ov000_02156af0(GameObject*);extern "C" int func_ov000_02156b08(GameObject*);extern "C" int IsDazzled_ov000_02156b20(GameObject*);
extern "C" void ClearSchizofanic_02088aa8(unsigned char*);extern "C" void ClearMistMe_02088af0(unsigned char*);
extern "C" int func_020851d8(unsigned char*);extern "C" int func_02085204(unsigned char*);
struct Random {char unknown_0_[0x8e95];unsigned char unknown_8e95_;};int NextRandomMax(Random*,int);float NextRandomFloatBetween(Random*,float,float);
struct Struct_ov000_02156648 {char unknown_0_[0x1c];unsigned char flags_1c_;};
struct Struct_ov000_021537b8 {char unknown_0_[0xa];unsigned char flags_a_;};
struct Struct_ov000_0215440c_3 {unsigned int unknown_0_;unsigned int id_4_0_:12,minChanceStat_5_4_:10,maxChanceStat_6_6_:10;unsigned int unknown_8_0_:8,targetSide_9_0_:2,unknown_9_2_:22;unsigned int unknown_c_;unsigned int unknown_10_;unsigned int unknown_14_0_:7,minHitChance_14_7_:7,maxHitChance_15_6_:7,unknown_16_5_:11;unsigned int unknown_18_0_:16,hitRollKind_1a_0_:2,unknown_1a_2_:9,attribute_1b_3_:5;};
extern "C" {int HasEnemyTrait_ov000_02156068(void*,int,int,int);float GetAttributeSusceptibility_ov000_02156b38(void*,int,int);}
#define IsParty(n) ((n)>=0&&(n)<=3?1:0)
struct Struct_02000c9c_27 {char unknown_0_[0xe95];unsigned char unknown_e95_;};
inline void inline_ov000_02156648(Random* arg0,int arg1){((Struct_02000c9c_27*)((char*)arg0+0x8000))->unknown_e95_=arg1;}
// USA: RollActionHit_ov000_02156648
extern "C" ARM int RollActionHit_ov000_02156648(Random* battle,int attackerIndex,int targetIndex,Struct_ov000_02156648* target,Struct_ov000_0215440c_3* actionData,Struct_ov000_021537b8* action,unsigned char isHitGuaranteed){
 GameState* gameState=GameState::GetInstance();GameObject* targetCombatant=GameState::GetInstance()->GetCombatantByIndex(targetIndex);
 battle->unknown_8e95_=0;
 if(actionData->id_4_0_!=0x150){
  if(targetCombatant&&func_ov000_02156af0(targetCombatant)&&actionData->targetSide_9_0_==1){target->flags_1c_|=0x40;return 0;}
  if(targetCombatant&&func_ov000_02156b08(targetCombatant)&&actionData->targetSide_9_0_==1){target->flags_1c_|=0x20;return 0;}
 }
 if((actionData->unknown_10_&0x40)&&targetCombatant){
  if(targetCombatant->unknown_138_->statusFlags_14_&0x100000){action->flags_a_|=8;target->flags_1c_|=8;ClearSchizofanic_02088aa8((unsigned char*)targetCombatant->unknown_138_);return 0;}
  if(targetCombatant->unknown_138_->statusFlags_14_&0x200000){action->flags_a_|=0x10;target->flags_1c_|=0x10;ClearMistMe_02088af0((unsigned char*)targetCombatant->unknown_138_);return 0;}
 }
 if(isHitGuaranteed)return 1;
 if(HasEnemyTrait_ov000_02156068(battle,targetIndex,0,1)&&!(actionData->unknown_10_&0x1000000))return 0;
 float hitChance=100.0f;int roll=NextRandomMax(battle,100);
 if(IsParty(attackerIndex)){
  GameObject* attacker=GetPartyMemberBaseByIndex_0200ff1c(gameState,attackerIndex);if(!attacker)return 0;
  if((actionData->unknown_10_&0x40000)&&func_020851d8(attacker->unknown_150_))return 1;
  if((actionData->unknown_10_&0x10000)&&func_02085204(attacker->unknown_150_)){if(NextRandomMax(battle,4)==0)return 0;}
 }
 if(actionData->hitRollKind_1a_0_==1){
  if(IsParty(attackerIndex)){
   GameObject* attacker=GetPartyMemberBaseByIndex_0200ff1c(gameState,attackerIndex);if(!attacker)return 0;
   unsigned int magicalMight=(unsigned short)attacker->unknown_138_->magicalMight_11_2_;unsigned int magicalMending=(unsigned short)attacker->unknown_138_->magicalMending_12_4_;
   unsigned int scalingStat=0;int isChanceScaled=0;
   if(actionData->unknown_10_&0x4000){scalingStat=magicalMight;isChanceScaled=1;}else if(actionData->unknown_10_&0x8000){scalingStat=magicalMending;isChanceScaled=1;}
   if(isChanceScaled){
    if(scalingStat<=actionData->minChanceStat_5_4_)hitChance=(float)actionData->minHitChance_14_7_;
    else if(scalingStat>=actionData->maxChanceStat_6_6_)hitChance=(float)actionData->maxHitChance_15_6_;
    else {unsigned int minHitChance=actionData->minHitChance_14_7_;float statAboveMin=(float)(scalingStat-actionData->minChanceStat_5_4_);float hitChanceRange=(float)(actionData->maxHitChance_15_6_-minHitChance);float statRange=(float)(actionData->maxChanceStat_6_6_-actionData->minChanceStat_5_4_);hitChance=(float)(minHitChance+(int)(statAboveMin*(hitChanceRange/statRange)));}
   }else{float minHitChance=(float)actionData->minHitChance_14_7_;float maxHitChance=(float)actionData->maxHitChance_15_6_;hitChance=(float)(int)NextRandomFloatBetween(battle,minHitChance,maxHitChance);}
  }else hitChance=(float)actionData->unknown_14_0_;
  float susceptibility=GetAttributeSusceptibility_ov000_02156b38(battle,targetIndex,actionData->attribute_1b_3_);
  if(susceptibility>0.0f){if(action->flags_a_&1)return 1;if(susceptibility<1.0f)inline_ov000_02156648(battle,1);if(hitChance<100.0f)inline_ov000_02156648(battle,1);}
  hitChance=0.5f+hitChance*susceptibility;
 }
 if(actionData->unknown_10_&8){GameObject* attacker=GameState::GetInstance()->GetCombatantByIndex(attackerIndex);if(IsDazzled_ov000_02156b20(attacker)){if(NextRandomMax(battle,8)<5)return 0;}}
 return roll<(int)hitChance;
}
