#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/OBJSpriteSet.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif
#if defined(jpn)
enum { Enum_ov003_02154720_76=0x48 };
#else
enum { Enum_ov003_02154720_76=0x4c };
#endif
struct Struct_02000c9c_81 { unsigned int unknown_0_; unsigned short unknown_4_,unknown_6_,unknown_8_,unknown_a_; unsigned char unknown_c_,unknown_d_,unknown_e_[2]; };
struct Struct_ov003_02154720 { char unknown_0_[0xf78]; unsigned char memberObjectIndices_f78_[4],memberCount_f7c_; };
struct Struct_ov003_02154720_2 {
 void* pAllocators_0_;void* pVocationDisplay_4_;void* pCursorTextId_8_;void* pCharacterData_c_;void* pBGLayers_10_;void* pWindows_14_;void* pMenuLayout_18_;void* unknown_1c_;void* pVocations_20_;void* pMetatiles_24_;void* pSpriteList_28_;
 char spriteSet_2c_[0x54];char keyRepeat_80_[0xc];char repeatedKey_8c_[4];char levelEntries_90_[0x54];char messages_e4_[0x18];char vocationTexts_fc_[0x18];char layout_114_[Enum_ov003_02154720_76];
 char bgControlSave_160_[0x10];unsigned char isMainSaved_170_,isSubSaved_171_;char unknown_172_[2];unsigned int savedMainScreenLayers_174_;
 char itemTable_178_[0x18];Struct_02000c9c_81 lastMemberStats_190_[4];int taskID_1d0_,elapsedTicks_1d4_,cursorMoveFlags_1d8_;unsigned int numTicks_1dc_;
 short menuCursorTextId_1e0_,memberCursorTextId_1e2_,vocationCursorTextId_1e4_,windowId_1e6_,currentTextId_1e8_,yesNoCursorTextId_1ea_,messageId_1ec_,nextMessageId_1ee_,itemId_1f0_;
 unsigned char partyOrder_1f2_[4],memberCount_1f6_,memberIndex_1f7_,state_1f8_,step_1f9_,messageStep_1fa_,hasCompanions_1fb_;unsigned int menuFlags_1fc_;int pAccoladeEntries_200_,pAccoladeDisplay_204_;
 char unknown_208_[0x330-0x208];int hpRatio_330_,mpRatio_334_;unsigned char isChangeInProgress_338_,isDisconnectPending_339_,isHostDisconnected_33a_;
};
extern "C" void SaveMainBGControl_02074af4(void*);
struct KeyRepeat_02081ee4;
struct RepeatedKey_02081ee4_2;
extern "C" void InitKeyRepeat_02081ee4(KeyRepeat_02081ee4*, RepeatedKey_02081ee4_2*);
extern "C" void ClearLevelEntries_0208247c(void*);
struct StringTable_0201099c_14;
extern "C" void ResetLayout_ov023_021e20c0(void*);
extern "C" void func_020de848(void*);
extern "C" unsigned int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" void* memset(void*,int,unsigned int);
extern "C" unsigned int GetPartyOrder_020114ec(char*, void*);
extern "C" void ResetAbbeyEffect_ov003_0215873c(void*);
// USA: InitAbbeyMenu_ov003_02154720
extern "C" ARM void InitAbbeyMenu_ov003_02154720(void* abbeyAddress,unsigned char isVoiceOfVocation) {
 unsigned char isVoiceOfVocationMenu=isVoiceOfVocation;
 Struct_ov003_02154720_2* abbey=(Struct_ov003_02154720_2*)abbeyAddress;
 Struct_ov003_02154720* party;
 unsigned char orderCount;
 int emptySlot;
 GameState* gameState;
 int slot;
 abbey->isMainSaved_170_=0;abbey->isSubSaved_171_=0;SaveMainBGControl_02074af4(abbey->bgControlSave_160_);
 abbey->savedMainScreenLayers_174_=(*(volatile unsigned int*)0x04000000&0x1f00)>>8;
 *(volatile unsigned int*)0x04000000=(*(volatile unsigned int*)0x04000000&~0x1f00)|0x100;
 gameState=GameState::GetInstance();
 party=(Struct_ov003_02154720*)GetParty_02010828(gameState);
 abbey->pAllocators_0_=0;abbey->pVocationDisplay_4_=0;abbey->pCharacterData_c_=0;abbey->pCursorTextId_8_=0;abbey->pBGLayers_10_=0;abbey->pWindows_14_=0;abbey->pMenuLayout_18_=0;abbey->pVocations_20_=0;abbey->pMetatiles_24_=0;abbey->pSpriteList_28_=0;
 ((OBJSpriteSet*)((char*)abbey->spriteSet_2c_))->Reset();
 InitKeyRepeat_02081ee4((KeyRepeat_02081ee4*)abbey->keyRepeat_80_, (RepeatedKey_02081ee4_2*)abbey->repeatedKey_8c_);
 ClearLevelEntries_0208247c(abbey->levelEntries_90_);
 ((StringList*)((StringTable_0201099c_14*)abbey->messages_e4_))->Reset();
 ((StringList*)((StringTable_0201099c_14*)abbey->vocationTexts_fc_))->Reset();
 ResetLayout_ov023_021e20c0(abbey->layout_114_);
 func_020de848(abbey->itemTable_178_);
 abbey->taskID_1d0_=-1;abbey->elapsedTicks_1d4_=0;abbey->cursorMoveFlags_1d8_=0;abbey->numTicks_1dc_=0;
 abbey->menuCursorTextId_1e0_=-1;abbey->memberCursorTextId_1e2_=-1;abbey->vocationCursorTextId_1e4_=-1;abbey->windowId_1e6_=-1;abbey->currentTextId_1e8_=-1;abbey->yesNoCursorTextId_1ea_=-1;abbey->nextMessageId_1ee_=-1;abbey->messageId_1ec_=abbey->nextMessageId_1ee_;abbey->itemId_1f0_=-1;
 abbey->memberIndex_1f7_=GetProtagonistObjectIndex_020100a8(gameState);
 abbey->state_1f8_=0;abbey->step_1f9_=0;abbey->messageStep_1fa_=0;abbey->hasCompanions_1fb_=0;abbey->menuFlags_1fc_=0;abbey->pAccoladeEntries_200_=0;abbey->pAccoladeDisplay_204_=0;
 abbey->hpRatio_330_=0;abbey->mpRatio_334_=0;abbey->isChangeInProgress_338_=0;abbey->isDisconnectPending_339_=0;abbey->isHostDisconnected_33a_=0;
 for(slot=0;slot<4;slot++) { abbey->partyOrder_1f2_[slot]=0;memset(&abbey->lastMemberStats_190_[slot],0,4); }
 abbey->memberCount_1f6_=GetPartyOrder_020114ec((char*)gameState, abbey->partyOrder_1f2_);
 Struct_ov003_02154720* currentParty=(Struct_ov003_02154720*)GetParty_02010828(gameState);
 orderCount=abbey->memberCount_1f6_;
 for(int i=0;i<orderCount;i++) {
  int memberIndex;
  bool isInParty=false;
  memberIndex=(signed char)abbey->partyOrder_1f2_[i];
  for(int j=0;j<currentParty->memberCount_f7c_;j++) if(memberIndex==currentParty->memberObjectIndices_f78_[j]) isInParty=true;
  if(!isInParty) { abbey->partyOrder_1f2_[i]=0xff;abbey->memberCount_1f6_--; }
 }
 for(emptySlot=0;emptySlot<orderCount-1;emptySlot++) {
  if(abbey->partyOrder_1f2_[emptySlot]==0xff) for(int laterSlot=emptySlot+1;laterSlot<orderCount;laterSlot++) if(abbey->partyOrder_1f2_[laterSlot]!=0xff) {abbey->partyOrder_1f2_[emptySlot]=abbey->partyOrder_1f2_[laterSlot];abbey->partyOrder_1f2_[laterSlot]=0xff;break;}
 }
 ResetAbbeyEffect_ov003_0215873c(abbey);
 if(isVoiceOfVocationMenu) abbey->menuFlags_1fc_|=1;
 abbey->hasCompanions_1fb_=party->memberCount_f7c_!=1;
}
