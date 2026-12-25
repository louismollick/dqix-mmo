#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct Struct_ov024_021de274 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int unknown_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};

struct Struct_ov024_021de274_2 {
    char unknown_0_[0x20];
    struct Struct_ov024_021de274 unknown_20_;
    struct Struct_ov024_021de274 unknown_24_;
};

struct Struct_ov024_021de274_3 { unsigned char unknown_0_0_ : 7; unsigned char unknown_0_7_ : 1; };

struct Struct_ov024_021de274_4 {char unknown_0_[0x20]; short unknown_20_;};
struct Struct_ov024_021de274_5 {char unknown_0_[0x10];Struct_ov024_021de274_4* unknown_10_;};
struct Struct_ov024_021de274_6 {char unknown_0_[4];Struct_ov024_021de274_5* unknown_4_;void* unknown_8_;void* pTarget_c_;void* pBattle_10_;char unknown_14_[0x61];unsigned char isEffectApplied_75_;};

struct ActionResult_ov000_021584e8;

extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" struct ActionResult_ov000_021584e8* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" short RestoreCombatantMP_ov000_0215a1d4(void* battle, int combatantIndex, int amount, short* restoredAmount);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, unsigned long long* flags, int flagIndex);
extern "C" short ReduceCombatantMP_ov000_0215a124(void* battle, int combatantIndex, int amount);
extern "C" void SetActionResult_ov000_0215ccbc(void* battle, struct ActionResult_ov000_021584e8* result, GameObject* combatant,
                            short amount, short currHP, short currMP, unsigned long long flags, unsigned char isCriticalHit);

static inline int inline_ov024_021dc540(GameObject* arg0) { SDK_NULL_ASSERT(arg0); return arg0->currentStats_->primaryStats.currHP; }

extern "C" void AppendActorResult_ov000_0215fe84(void*,void*,int);
extern "C" void ClearMessageOfAvoidedEffect_ov024_021e8bf0(Struct_ov024_021de274_6*,void*,unsigned short*);
static inline int inline_ov000_021537b8(int arg0){return arg0>=0 && arg0<=3;}
// USA: func_ov024_021de274
extern "C" ARM ActionResult_ov000_021584e8* func_ov024_021de274(Struct_ov024_021de274_6* arg0,short arg1,int arg2,Struct_ov024_021de274_2* arg3,int arg4,int arg5,unsigned char arg6){
 GameObject* var0;
 GameObject* var1;
 int var2;
 int var3=arg4;
 var0=GetCombatantByID((int)arg0->pBattle_10_,arg0->unknown_4_->unknown_10_->unknown_20_);
 if(!var0)return 0;
 var1=GetCombatantByID((int)arg0->pBattle_10_,arg2);
 if(!var1)return 0;
 var2=arg6;
 int var4=var1->currentStats_->primaryStats.currMP;
 if(var4<arg4)arg4=var4;
 unsigned long long var5=0;
 unsigned long long var6=0;
 unsigned short var7=0;
 if(var2 && arg4>0){
  var7=SelectPartyOrEnemyMessage_ov024_021da644(arg2,arg3->unknown_20_.unknown_2_4_,arg3->unknown_24_.unknown_0_0_);
  SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_,&var5,1);
  SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_,&var5,0x2a);
 }else{
#if defined(jpn)
  if(var3<=0)var7=0x1b;
  else var7=0x1f;
#else
  if(var3>0)var7=0x1f;
  else var7=SelectPartyOrEnemyMessage_ov024_021da644(arg2,0x26d,0x1b);
#endif
  arg4=0;
  arg0->isEffectApplied_75_=0;
 }
 short var8=var1->currentStats_->primaryStats.currMP;
 int var9=1;
 if(!inline_ov000_021537b8(arg2) && var1->currentStats_->primaryStats.currMP>=0xff)var9=0;
 if(var9)var8=ReduceCombatantMP_ov000_0215a124(arg0->pBattle_10_,arg2,arg4);
 if((unsigned short)arg0->unknown_4_->unknown_10_->unknown_20_!=arg2){
  short var10=0;
  short var11=RestoreCombatantMP_ov000_0215a1d4(arg0->pBattle_10_,arg1,arg4,&var10);
  if(var2 && arg4>0){
   SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_,&var6,0x22);
   ActionResult_ov000_021584e8* var12=GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
   if(!var12)return 0;
   AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_,var12,0x26c);
   SetActionResult_ov000_0215ccbc(arg0->pBattle_10_,var12,var0,-arg4,var0->currentStats_->primaryStats.currHP,var11,var6,0);
   AppendActorResult_ov000_0215fe84(arg0->unknown_8_,var12,0);
   ++*((unsigned char*)arg0->pBattle_10_+0x8e02);
  }
 }
 ActionResult_ov000_021584e8* var13=GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
 if(!var13)return 0;
 ClearMessageOfAvoidedEffect_ov024_021e8bf0(arg0,arg0->pTarget_c_,&var7);
 AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_,var13,var7);
 Struct_ov024_021de274_3* var14=(Struct_ov024_021de274_3*)((char*)arg0->pTarget_c_+0x1c);
 SetActionResult_ov000_0215ccbc(arg0->pBattle_10_,var13,var1,arg4,inline_ov024_021dc540(var1),var8,var5,var14->unknown_0_7_!=0);
 return var13;
}
