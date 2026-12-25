#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"
extern "C" void* GetParty_02010828(GameState*);
struct Party_02048150;
extern "C" int IsInParty_02086ef0(Party_02048150*, int);
extern "C" void IncrementQuestBattleCounter_ov000_0215a8d4(unsigned char*, int);
extern "C" int CanRaiseTension_020881c4(unsigned char*);
extern "C" int func_0208810c(unsigned char*);
extern "C" void SetTension_02088220(void*, int);
extern "C" int RaiseTension_02088208(void*, int);
extern "C" void SetSuperHighTension_02088150(void*);
extern "C" int func_ov024_021e8c48(void*, signed char);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int,int,int);
extern "C" void* GetNextActionResult_ov000_0215e958(void*);
extern "C" void AddActionResultMessage_ov000_0215a88c(void*,void*,int);
extern "C" void AppendTargetResult_ov000_0215ffc4(void*,void*,int);
extern "C" void SetActionResultFlag_ov000_02159eac(void*,unsigned long long*,int);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void*,void*,GameObject*,short,unsigned long long,unsigned char);
extern "C" void QueueSuperHighTensionOrCoupDeGraceAction_ov000_0215af54(void*,int,int);
struct Struct_ov024_021dc93c {char unknown_0_[0x1c];unsigned char unknown_1c_0_:7;unsigned char unknown_1c_7_:1;};
struct Struct_ov024_021dc93c_2 {char unknown_0_[0xc];Struct_ov024_021dc93c* pTarget_c_;void* pBattle_10_;char unknown_14_[0x71-0x14];unsigned char unknown_71_;char unknown_72_[2];unsigned char unknown_74_;};
struct Struct_ov024_021dc93c_3 {unsigned int unknown_0_0_:12;unsigned int unknown_1_4_:20;};
struct Struct_ov024_021dc93c_4 {unsigned int unknown_0_0_:10;unsigned int unknown_1_2_:10;unsigned int unknown_2_4_:10;unsigned int unknown_3_6_:2;};
struct Struct_ov024_021dc93c_5 {char unknown_0_[4];Struct_ov024_021dc93c_3 idWord_4_;char unknown_8_[0x1c];Struct_ov024_021dc93c_4 resultMessageIds_24_;char unknown_28_[8];short stages_30_;};
struct Struct_ov024_021dc93c_6 {char unknown_0_[0x24];unsigned char unknown_24_;};
static inline void* inline_ov024_021dc93c(Struct_ov024_021dc93c_2* arg0){ SDK_NULL_ASSERT(arg0); return arg0->pBattle_10_; }
static inline int inline_ov000_02156cc4_2(int arg0){ return arg0>=0 && arg0<=3; }
// USA: ApplyTensionEffect_ov024_021dc93c
extern "C" ARM void* ApplyTensionEffect_ov024_021dc93c(Struct_ov024_021dc93c_2* arg0,short arg1,int arg2,Struct_ov024_021dc93c_5* arg3,int arg4,int arg5,unsigned char arg6){
 GameObject* var0=GetCombatantByID((int)arg0->pBattle_10_,arg2);
 if(!var0)return 0;
 int var1=0;
 int var2=0;
 int var3;
 unsigned long long var4=0;
 unsigned short var5=arg3->idWord_4_.unknown_0_0_;
 if(arg6){
  if(var5==0x151 || var5==0x152){
   if(var5==0x151){
    if(CanRaiseTension_020881c4((unsigned char*)var0->currentStats_))var2=1;
   }else if(var5==0x152){
    if(func_0208810c((unsigned char*)var0->currentStats_))var2=1;
   }
   int var6;
   int var7=arg3->stages_30_;
   var6=((Struct_ov024_021dc93c_6*)var0->currentStats_)->unknown_24_;
   if(var6>=var7)var2=0;
   if(var2){
    void* var8=GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
    if(!var8)return 0;
    SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_,var8,var0,var6,var4,arg0->pTarget_c_->unknown_1c_7_!=0);
    AppendTargetResult_ov000_0215ffc4(arg0->pTarget_c_,var8,0);
    ++*((unsigned char*)arg0->pBattle_10_+0x8e02);
    AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_,var8,0x152);
    if(var6<var7){
     var3=0;
     while(var6<3){
      ++var6;
      switch(var6){case 1:var3=0x31;break;case 2:var3=0x32;break;case 3:var3=0x33;break;}
      var4=0;
      SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_,&var4,0x23);
      void* var9=GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
      if(!var9)return 0;
      SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_,var9,var0,var6,var4,arg0->pTarget_c_->unknown_1c_7_!=0);
      AppendTargetResult_ov000_0215ffc4(arg0->pTarget_c_,var9,0);
      ++*((unsigned char*)arg0->pBattle_10_+0x8e02);
      arg0->unknown_74_=1;
      AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_,var9,var3);
     }
     if(var7>=4){
      var8=GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
      if(!var8)return 0;
      SetSuperHighTension_02088150(var0->currentStats_);
      AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_,var8,0x34);
      SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_,&var4,7);
      SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_,var8,var0,var6,var4,arg0->pTarget_c_->unknown_1c_7_!=0);
      AppendTargetResult_ov000_0215ffc4(arg0->pTarget_c_,var8,0);
      ++*((unsigned char*)arg0->pBattle_10_+0x8e02);
      arg0->unknown_74_=1;
      AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_,var8,var3);
      QueueSuperHighTensionOrCoupDeGraceAction_ov000_0215af54(arg0->pBattle_10_,arg2,0);
     }else{
      SetTension_02088220(var0->currentStats_, var7);
     }
    }
   }
  }else if(CanRaiseTension_020881c4((unsigned char*)var0->currentStats_)){
   int var10=arg3->stages_30_;
   int var11=((Struct_ov024_021dc93c_6*)var0->currentStats_)->unknown_24_+var10;
   if(var11>4)var10-=var11-4;
   for(;var10>0;var10--){
    int var12=RaiseTension_02088208(var0->currentStats_, (int)inline_ov024_021dc93c(arg0));
    var4=0;
    var3=func_ov024_021e8c48(arg0, var12);
    void* var13=GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
    if(!var13)return 0;
    if(var12>0){
     SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_,&var4,0x23);
     if(var12==4){
      SetActionResultFlag_ov000_02159eac(arg0->pBattle_10_,&var4,7);
      QueueSuperHighTensionOrCoupDeGraceAction_ov000_0215af54(arg0->pBattle_10_,arg2,0);
      void* var14=GetParty_02010828(GameState::GetInstance());
      if(IsInParty_02086ef0((Party_02048150*)var14, arg1) && var5==0xa8)
       IncrementQuestBattleCounter_ov000_0215a8d4((unsigned char*)arg0->pBattle_10_, 3);
     }
    }else{
     var4=0;
     var12=0;
    }
    SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_,var13,var0,var12,var4,arg0->pTarget_c_->unknown_1c_7_!=0);
    AppendTargetResult_ov000_0215ffc4(arg0->pTarget_c_,var13,0);
    ++*((unsigned char*)arg0->pBattle_10_+0x8e02);
    arg0->unknown_74_=1;
    AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_,var13,var3);
   }
   var1=1;
  }else{
   void* var15=GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
   if(!var15)return 0;
   SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_,var15,var0,0,0,arg0->pTarget_c_->unknown_1c_7_!=0);
   AppendTargetResult_ov000_0215ffc4(arg0->pTarget_c_,var15,0);
   ++*((unsigned char*)arg0->pBattle_10_+0x8e02);
   arg0->unknown_74_=1;
   AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_,var15,SelectPartyOrEnemyMessage_ov024_021da644(arg2,arg3->resultMessageIds_24_.unknown_1_2_,arg3->resultMessageIds_24_.unknown_2_4_));
  }
 }
 if(inline_ov000_02156cc4_2(arg2) && var1)arg0->unknown_71_=1;
 return 0;
}
