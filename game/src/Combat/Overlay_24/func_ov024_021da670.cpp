#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"
struct Struct_ov024_021da670;
struct Struct_ov024_021da670_3;
extern "C" void* GetNextActionResult_ov000_0215e958(void*);
extern "C" void SetActionResultFlag_ov000_02159eac(void*,void*,int);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void*,void*,GameObject*,int,unsigned long long,int);
extern "C" void RecordEnemyDefeat_ov000_021554f4(void*,int,int,Struct_ov024_021da670_3*,int,int);
struct Struct_02088f68;
extern "C" void func_02088f68(Struct_02088f68*);
extern "C" void SetInactive_02088474(void*,int,int);
struct Struct_ov024_021da670_6;
extern "C" int HasTension_ov024_021da998(Struct_ov024_021da670_6*);
extern "C" void SetParalysis_0208826c(unsigned char*);
extern "C" void SetConfusion_020883cc(unsigned char*);
struct Struct_ov024_021da670_7;
extern "C" int IsParalysed_ov024_021da9b0(Struct_ov024_021da670_7*);
extern "C" int IsAsleep_020882f8(unsigned char*);
struct Struct_ov024_021da670_8;
extern "C" int IsInactive_ov024_021da9c8(Struct_ov024_021da670_8*);
extern "C" unsigned short func_ov024_021e9018(Struct_ov024_021da670*,int,int,int);
extern "C" void AddTensionLostResult_ov024_021e8cfc(Struct_ov024_021da670*,GameObject*,int,int);
extern "C" void AddActionResultMessage_ov000_0215a88c(void*,void*,int);
struct Struct_ov024_021da670 {char unknown_0_[0x10];void* pBattle_10_;};
struct Struct_ov024_021da670_2 {unsigned int id_0_0_:12;unsigned int unknown_1_4_:20;};
struct Struct_ov024_021da670_3 {char unknown_0_[4];Struct_ov024_021da670_2 idWord_4_;};
struct Struct_ov024_021da670_4 {unsigned short unknown_0_0_:2;unsigned short inactiveCause_0_2_:4;unsigned short unknown_0_6_:6;unsigned short enthrallKind_1_4_:2;unsigned short unknown_1_6_:2;};
struct Struct_ov024_021da670_5 {char unknown_0_[0x22];Struct_ov024_021da670_4 statusFields_22_;};
static inline unsigned char inline_ov017_021c6d50_4(Struct_ov024_021da670_5* arg0){ return arg0->statusFields_22_.enthrallKind_1_4_; }
// USA: ApplyDefaultActionEffect_ov024_021da670
extern "C" ARM void* ApplyDefaultActionEffect_ov024_021da670(Struct_ov024_021da670* actionRunner,int actorIndex,int targetIndex,Struct_ov024_021da670_3* action){
    GameObject* target=GetCombatantByID((int)actionRunner->pBattle_10_,targetIndex);
    if(!target)return 0;
    unsigned short actionId=action->idWord_4_.id_0_0_;
    int messageId=0;
    union {struct{int unknown_0_;int unknown_4_;};unsigned long long unknown1_0_;} resultFlags;
    resultFlags.unknown_0_=0;resultFlags.unknown_4_=0;
    if(targetIndex!=actorIndex){
        void* targetResult=GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
        if(!targetResult)return 0;
        if(actionId==0x150)SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_,&resultFlags,4);
        SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_,targetResult,target,0,resultFlags.unknown1_0_,0);
        return targetResult;
    }
    if(actionId==0xe1 || actionId==0x395){
        GameObject* fleeingCombatant=GetCombatantByID((int)actionRunner->pBattle_10_,actorIndex);
        if(fleeingCombatant){
            RecordEnemyDefeat_ov000_021554f4(actionRunner->pBattle_10_,actorIndex,actorIndex,action,0,2);
            fleeingCombatant->currentStats_->primaryStats.currHP=0;
            func_02088f68((Struct_02088f68*)fleeingCombatant->currentStats_);
        }
    }else if(actionId==0x384){
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_,&resultFlags,0x1a);
    }else if(actionId==0x385){
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_,&resultFlags,0x10);
    }else if(actionId==0x3aa){
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_,&resultFlags,0x19);
    }else if(inline_ov017_021c6d50_4((Struct_ov024_021da670_5*)target->currentStats_)){
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_,&resultFlags,0xb);
        switch(inline_ov017_021c6d50_4((Struct_ov024_021da670_5*)target->currentStats_)){
        case 1:
            messageId=0x93;
            SetInactive_02088474(target->currentStats_,10,0);
            break;
        case 2:
            ((unsigned char*)actionRunner->pBattle_10_)[0x8e96]=HasTension_ov024_021da998((Struct_ov024_021da670_6*)target);
            messageId=0x94;
            SetParalysis_0208826c((unsigned char*)target->currentStats_);
            SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_,&resultFlags,0x18);
            break;
        case 3:
            messageId=0x95;
            SetConfusion_020883cc((unsigned char*)target->currentStats_);
            SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_,&resultFlags,0x17);
            break;
        }
        ((Struct_ov024_021da670_5*)target->currentStats_)->statusFields_22_.enthrallKind_1_4_=0;
    }else if(IsParalysed_ov024_021da9b0((Struct_ov024_021da670_7*)target)){
        messageId=0x70;
    }else if(IsAsleep_020882f8((unsigned char*)target->currentStats_)){
        messageId=0x44;
    }else if(IsInactive_ov024_021da9c8((Struct_ov024_021da670_8*)target)){
        messageId=func_ov024_021e9018(actionRunner,targetIndex,((Struct_ov024_021da670_5*)target->currentStats_)->statusFields_22_.inactiveCause_0_2_,1);
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_,&resultFlags,0x27);
    }
    if(((unsigned char*)actionRunner->pBattle_10_)[0x8e96])AddTensionLostResult_ov024_021e8cfc(actionRunner,target,0,0);
    void* result=GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
    if(!result)return 0;
    if(messageId)AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_,result,messageId);
    SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_,result,target,0,resultFlags.unknown1_0_,0);
    return result;
}
