#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#if defined(jpn)
enum { Enum_ov003_02154af4_400=0x18c, Enum_ov003_02154af4_336=0x144, Enum_ov003_02154af4_2384=0x8b8, Enum_ov003_02154af4_54=0x2a, Enum_ov003_02154af4_6574=0x17de };
#else
enum { Enum_ov003_02154af4_400=0x190, Enum_ov003_02154af4_336=0x150, Enum_ov003_02154af4_2384=0x950, Enum_ov003_02154af4_54=0x36, Enum_ov003_02154af4_6574=0x19ae };
#endif
struct Status { unsigned int statusFlags_0_; unsigned short currHP_4_; unsigned short currMP_6_; };
struct Struct_ov003_02154af4_4 { char unknown_0_[0x30]; unsigned short maxHP_30_; unsigned short maxMP_32_; };
struct Struct_ov003_02154af4_5 { char unknown_0_[Enum_ov003_02154af4_2384]; unsigned int vocation_950_; };
struct Struct_ov000_0217c638 { char unknown_0_[0x130]; Status* pStatus_130_; Struct_ov003_02154af4_4* pBaseStats_134_; char unknown_138_[Enum_ov003_02154af4_336-0x138]; Struct_ov003_02154af4_5* pPartyMemberData_150_;
 unsigned int inline_ov003_02154af4() const { return pStatus_130_->currHP_4_; }
 unsigned int inline_ov003_02154af4_2() const { return pBaseStats_134_->maxHP_30_; }
 unsigned int inline_ov003_02154af4_3() const { return pStatus_130_->currMP_6_; }
 unsigned int inline_ov003_02154af4_4() const { return pBaseStats_134_->maxMP_32_; }
 unsigned int inline_ov003_02154af4_5() const { return pPartyMemberData_150_->vocation_950_; }
 unsigned int inline_ov003_02154af4_6() const { return pStatus_130_->statusFlags_0_; }
};
struct Struct_ov003_02154af4 { unsigned int statusFlags_0_; unsigned short currHP_4_, maxHP_6_; unsigned short currMP_8_,maxMP_a_; unsigned char level_c_, vocation_d_; char unknown_e_[2]; };
struct Struct_ov003_02154af4_2 { char unknown_0_[Enum_ov003_02154af4_54]; short cursorTextId_36_; };
struct Struct_ov003_02154af4_3 {
 void* unknown_0_; void* pVocationDisplay_4_; short* unknown_8_; char unknown_c_[0x18-0xc]; Struct_ov003_02154af4_2* unknown_18_; void* unknown_1c_;
 char unknown_20_[0x80-0x20]; char keyRepeat_80_[0xc]; unsigned short key_8c_; unsigned char keyEvent_8e_;
 char unknown_8f_[Enum_ov003_02154af4_400-0x8f]; Struct_ov003_02154af4 lastMemberStats_190_[4]; int taskID_1d0_; int unknown_1d4_; int cursorMoveFlags_1d8_; unsigned int numTicks_1dc_;
 char unknown_1e0_[6]; short windowId_1e6_; short currentTextId_1e8_; short unknown_1ea_; short messageId_1ec_, nextMessageId_1ee_;
 char unknown_1f0_[8]; unsigned char state_1f8_, step_1f9_; char unknown_1fa_[2]; unsigned int menuFlags_1fc_; int unknown_200_; int pAccoladeDisplay_204_;
 char unknown_208_[0x334-0x204]; unsigned char isChangeInProgress_338_, isDisconnectPending_339_, isHostDisconnected_33a_;
};
struct Struct_ov000_02182a74 { char unknown_0_[0xf78]; unsigned char unknown_f78_[4]; unsigned char memberCount_f7c_; };
struct Struct_020e6d5c_13 { unsigned int handlerAddress_0_, thisAdjustment_4_; };
struct Struct_ov003_0217f340 { Struct_020e6d5c_13 stateHandlers_0_[8]; };
extern short gMemberListWindowIds_ov003_0217f2a8[3];
extern Struct_ov003_0217f340 gAbbeyMenuStateHandlers_ov003_0217f340;
extern Struct_020e6d5c_13 gNullMemberFunctionPointer_020e6d5c;
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4();
extern "C" char* GetMessageWindow_020421a0();
extern "C" void ResetMessageWindow_02043204(char*);
struct YesNoWindow_020e28dc;
extern "C" int IsYesNoWindowOpen_020e28dc(YesNoWindow_020e28dc*);
struct YesNoWindow_020e25e8;
extern "C" void CloseYesNoWindow_020e25e8(YesNoWindow_020e25e8*);
extern "C" void func_ov003_021537d4(void*,unsigned int);
extern "C" void UpdateAbbeyMessage_ov003_021552b8(Struct_ov003_02154af4_3*);
struct MenuLayout_0207fc6c;
extern "C" void UpdateMenuLayoutWindows_0207fc6c(MenuLayout_0207fc6c*, int);
extern "C" unsigned int GetLevel_0202053c(void*);
struct MenuLayout_0207fdcc_2;
extern "C" int IsMenuLayoutWindowOpen_020811d0(MenuLayout_0207fdcc_2*, int);
extern "C" void func_ov003_02158334(Struct_ov003_02154af4_3*);
extern "C" void UpdateKeyRepeat_02081f20(void*,unsigned int);
extern "C" int UpdateMenuLayoutCursor_020800fc(Struct_ov003_02154af4_2*,short*,int,unsigned short,unsigned char,int);
extern "C" void ClearMenuLayoutWindowHighlights_020804fc(void*, int);
extern "C" void OpenMenuLayoutWindow_020813ec(Struct_ov003_02154af4_2*,int);
struct YesNoWindow_020e263c_2;
extern "C" void UpdateYesNoWindow_020e263c(YesNoWindow_020e263c_2*, int);
// USA: UpdateAbbeyMenu_ov003_02154af4
extern "C" ARM int UpdateAbbeyMenu_ov003_02154af4(Struct_ov003_02154af4_3* abbey,unsigned int ticks) {
 abbey->numTicks_1dc_=ticks;
 if (!abbey->isHostDisconnected_33a_ && IsLocalWirelessHostDisconnected_ov017_021959b4()) { abbey->isHostDisconnected_33a_=1; abbey->isDisconnectPending_339_=1; }
 if (abbey->isDisconnectPending_339_ && !abbey->isChangeInProgress_338_) {
  if(abbey->unknown_8_) *abbey->unknown_8_=-1;
  abbey->unknown_8_=0;
  ResetMessageWindow_02043204(GetMessageWindow_020421a0());
  abbey->nextMessageId_1ee_=-1; abbey->messageId_1ec_=abbey->nextMessageId_1ee_;
  if(abbey->unknown_1c_ && IsYesNoWindowOpen_020e28dc((YesNoWindow_020e28dc*)abbey->unknown_1c_)) CloseYesNoWindow_020e25e8((YesNoWindow_020e25e8*)abbey->unknown_1c_);
  abbey->state_1f8_=6; abbey->step_1f9_=0; abbey->isDisconnectPending_339_=0;
 }
 if(!abbey->pAccoladeDisplay_204_) func_ov003_021537d4(abbey->pVocationDisplay_4_,ticks);
 if(abbey->messageId_1ec_>=0) { UpdateAbbeyMessage_ov003_021552b8(abbey); return 0; }
 if(abbey->state_1f8_) GetMessageWindow_020421a0()[Enum_ov003_02154af4_6574]=0;
 Struct_ov003_02154af4_2* menuLayout=abbey->unknown_18_;
 if(menuLayout) {
  if(!abbey->pAccoladeDisplay_204_) UpdateMenuLayoutWindows_0207fc6c((MenuLayout_0207fc6c*)menuLayout, ticks);
  int i; Struct_ov003_02154af4* lastStats; Struct_ov000_0217c638* partyMember; bool isMemberListRedrawNeeded; int memberIndex; Struct_ov000_02182a74* party; GameState* gameState;
  isMemberListRedrawNeeded=false;
  gameState=GameState::GetInstance();
  party=(Struct_ov000_02182a74*)GetParty_02010828(gameState);
  int memberCount=party->memberCount_f7c_;
  for(i=0;i<memberCount;i++) {
   memberIndex=party->unknown_f78_[i];
   partyMember=(Struct_ov000_0217c638*)gameState->GetPartyMemberByIndex(memberIndex);
   if(partyMember) {
    lastStats=&abbey->lastMemberStats_190_[memberIndex];
    unsigned int currHP=partyMember->inline_ov003_02154af4();
    unsigned int maxHP,currMP,maxMP,vocation,statusFlags;
    if(!(lastStats->currHP_4_==currHP && ((maxHP=partyMember->inline_ov003_02154af4_2()), lastStats->maxHP_6_==maxHP) && ((currMP=partyMember->inline_ov003_02154af4_3()), lastStats->currMP_8_==currMP) && ((maxMP=partyMember->inline_ov003_02154af4_4()), lastStats->maxMP_a_==maxMP) && ((vocation=partyMember->inline_ov003_02154af4_5()), lastStats->vocation_d_==vocation) && lastStats->level_c_==GetLevel_0202053c(partyMember) && ((statusFlags=partyMember->inline_ov003_02154af4_6()), lastStats->statusFlags_0_==statusFlags))) {
     lastStats->currHP_4_=partyMember->pStatus_130_->currHP_4_; lastStats->maxHP_6_=partyMember->pBaseStats_134_->maxHP_30_; lastStats->currMP_8_=partyMember->pStatus_130_->currMP_6_; lastStats->maxMP_a_=partyMember->pBaseStats_134_->maxMP_32_;
     lastStats->vocation_d_=partyMember->pPartyMemberData_150_->vocation_950_; lastStats->level_c_=GetLevel_0202053c(partyMember); isMemberListRedrawNeeded=true; lastStats->statusFlags_0_=partyMember->pStatus_130_->statusFlags_0_;
    }
   }
  }
  if(isMemberListRedrawNeeded) for(int j=0;j<3;j++) if(IsMenuLayoutWindowOpen_020811d0((MenuLayout_0207fdcc_2*)menuLayout, gMemberListWindowIds_ov003_0217f2a8[j])) { func_ov003_02158334(abbey);break; }
 }
 if(abbey->unknown_8_) {
  UpdateKeyRepeat_02081f20(abbey->keyRepeat_80_,ticks);
  abbey->currentTextId_1e8_=*abbey->unknown_8_;
  abbey->cursorMoveFlags_1d8_=UpdateMenuLayoutCursor_020800fc(menuLayout,abbey->unknown_8_,abbey->currentTextId_1e8_,abbey->key_8c_,abbey->keyEvent_8e_,(abbey->menuFlags_1fc_&4)!=0);
  menuLayout->cursorTextId_36_=*abbey->unknown_8_;
  if(abbey->cursorMoveFlags_1d8_) ClearMenuLayoutWindowHighlights_020804fc(menuLayout, abbey->windowId_1e6_);
  if(abbey->currentTextId_1e8_!=*abbey->unknown_8_) OpenMenuLayoutWindow_020813ec(menuLayout,abbey->windowId_1e6_);
 }
 if(abbey->unknown_1c_ && IsYesNoWindowOpen_020e28dc((YesNoWindow_020e28dc*)abbey->unknown_1c_)) UpdateYesNoWindow_020e263c((YesNoWindow_020e263c_2*)abbey->unknown_1c_, abbey->numTicks_1dc_);
 Struct_ov003_0217f340 stateHandlers; stateHandlers=gAbbeyMenuStateHandlers_ov003_0217f340;
 unsigned int nullThisAdjustment=gNullMemberFunctionPointer_020e6d5c.thisAdjustment_4_;
 unsigned int nullHandlerAddress=gNullMemberFunctionPointer_020e6d5c.handlerAddress_0_;
 stateHandlers.stateHandlers_0_[7].thisAdjustment_4_=nullThisAdjustment; stateHandlers.stateHandlers_0_[7].handlerAddress_0_=nullHandlerAddress;
 if(!stateHandlers.stateHandlers_0_[abbey->state_1f8_].handlerAddress_0_) {
  BackgroundLoader::GetInstance()->RemoveTask(abbey->taskID_1d0_);abbey->taskID_1d0_=-1;return 1;
 }
 Struct_020e6d5c_13* stateMethod=&stateHandlers.stateHandlers_0_[abbey->state_1f8_];
 void* adjustedThis=(char*)abbey+((int)stateMethod->thisAdjustment_4_>>1);
 void* handlerFunction;
 if(stateMethod->thisAdjustment_4_&1) handlerFunction=*(void**)((char*)*(void**)adjustedThis+stateMethod->handlerAddress_0_);else handlerFunction=(void*)stateMethod->handlerAddress_0_;
 ((void(*)(void*))handlerFunction)(adjustedThis);
 return 0;
}
