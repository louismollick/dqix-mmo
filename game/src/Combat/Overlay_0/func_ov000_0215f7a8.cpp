#include <globaldefs.h>
struct Struct_02000c9c_32 {char unknown_0_[0x34];unsigned short unknown_34_,unknown_36_;int inline_ov000_0215f7a8_3(){ return unknown_34_; }int inline_ov000_0215f7a8_2(){ return unknown_36_; }};
struct Struct_ov000_0215f7a8 {unsigned int unknown_0_;unsigned int deftness_4_0_:10,unknown_5_2_:22;};
struct GameObject {char unknown_0_[0x134];Struct_02000c9c_32* unknown_134_;void* unknown_138_;
char unknown1_13c_[20];
Struct_ov000_0215f7a8* unknown_150_;};
class GameState {public:static GameState* GetInstance();GameObject* GetCombatantByIndex(int);};
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState*,int);
struct Random;Random* GetBTRandom();int NextRandomMax(Random*,int);
struct Struct_ov000_021540fc {char unknown_0_[0xc];int scriptedBattleId_c_;};
struct Struct_ov000_0215767c_2 {char unknown_0_[0x8e18];Struct_ov000_021540fc* unknown_8e18_;int unknown_8e1c_;int turnCount_8e20_;char unknown_8e24_[0x25];unsigned char surpriseSide_8e49_;};
struct Struct_ov000_02182ae4 {short combatantIndices_0_[8];};
extern "C" {extern const Struct_ov000_02182ae4 gInitialSideCombatantIndices_ov000_02182b94;extern const int gFleeChanceTable_ov000_02182c04[];int func_ov000_0215ed34(void*,short*,int);int CollectEnemyCombatantIndices_ov000_0215eb1c(void*,short*,int,int);int CollectPartyCombatantIndices_ov000_0215e9fc(void*,short*,int,int);int IsCombatantIncapacitated_ov000_02155f9c(void*,int,int);}
inline GameObject* inline_ov000_021537b8_2(int arg0){GameState* var0=GameState::GetInstance();return var0->GetCombatantByIndex(arg0);}
extern "C" bool BattleAllowsEscape(Struct_ov000_0215767c_2* battle) {
    if (battle->unknown_8e18_->scriptedBattleId_c_ >= 0) return false;
    short ids[3];
    int count = func_ov000_0215ed34(battle, ids, 3);
    for (int i = 0; i < count; ++i) if ((unsigned)(ids[i] - 0x26) <= 2) return false;
    return true;
}

// USA: RollFleeSuccess_ov000_0215f7a8
extern "C" ARM int RollFleeSuccess_ov000_0215f7a8(Struct_ov000_0215767c_2* battle,short* memberIndices,int memberCount){
 Random* random=GetBTRandom();if(!BattleAllowsEscape(battle))return 0;
 if(battle->turnCount_8e20_==0&&battle->surpriseSide_8e49_==1)return 1;
 int partyPower=0;int enemyPower=0;Struct_ov000_02182ae4 sideIndices(gInitialSideCombatantIndices_ov000_02182b94);short* combatantIndices=sideIndices.combatantIndices_0_;short combatantCount=CollectEnemyCombatantIndices_ov000_0215eb1c(battle,combatantIndices,8,1);short i=0;
 for(;i<combatantCount;i++,combatantIndices++){if(!IsCombatantIncapacitated_ov000_02155f9c(battle,*combatantIndices,0))break;}
 if(i==combatantCount)return 1;
 combatantIndices=sideIndices.combatantIndices_0_;for(i=0;i<combatantCount;i++,combatantIndices++){GameObject* enemy=inline_ov000_021537b8_2(*combatantIndices);if(enemy)enemyPower+=enemy->unknown_134_->inline_ov000_0215f7a8_3()+enemy->unknown_134_->inline_ov000_0215f7a8_2();}
 enemyPower/=combatantCount;
 combatantIndices=sideIndices.combatantIndices_0_;combatantCount=CollectPartyCombatantIndices_ov000_0215e9fc(battle,combatantIndices,8,1);
 for(i=0;i<combatantCount;i++,combatantIndices++){GameObject* partyMember=inline_ov000_021537b8_2(*combatantIndices);if(partyMember)partyPower+=partyMember->unknown_134_->inline_ov000_0215f7a8_3()+partyMember->unknown_134_->inline_ov000_0215f7a8_2();}
 partyPower/=combatantCount;if(enemyPower*3<=partyPower)return 1;
 GameState* gameState=GameState::GetInstance();const int* fleeChances=gFleeChanceTable_ov000_02182c04;int fleeChance=0;
 for(int j=0;j<memberCount;j++,memberIndices++){GameObject* fleeingMember=GetPartyMemberBaseByIndex_0200ff1c(gameState,*memberIndices);if(fleeingMember){int memberFleeChance=10+(int)(0.05f*(float)(unsigned short)fleeingMember->unknown_150_->deftness_4_0_);if(fleeChance<memberFleeChance)fleeChance=memberFleeChance;}}
 if(fleeChance<fleeChances[battle->unknown_8e1c_])fleeChance=fleeChances[battle->unknown_8e1c_];
 battle->unknown_8e1c_++;return NextRandomMax(random,100)<fleeChance;
}
