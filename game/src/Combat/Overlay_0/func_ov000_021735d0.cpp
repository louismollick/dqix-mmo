#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/BGLayer.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
enum {Enum_ov000_021735d0_7520=0x1f98, Enum_ov000_021735d0_23756=0x5a6c};
#else
enum {Enum_ov000_021735d0_7520=0x1d60, Enum_ov000_021735d0_23756=0x5ccc};
#endif
struct Struct_ov000_021682ec_5 {
    char unknown_0_[0x118]; int cursorChange_118_;
    char unknown_11c_[0x188-0x11c]; char windowManager_188_[0x94];
    bool isTouchMenuCursorEnabled_21c_,isKeyMenuCursorEnabled_21d_;
    char unknown_21e_[0x8a4-0x21e]; char unknown_8a4_[0x20],unknown_8c4_[0x20],unknown_8e4_[0x20];
    char unknown_904_[8]; int loadTaskId_90c_;
    char unknown_910_[0x940-0x910]; int shakeOffsetX_940_,shakeOffsetY_944_; int unknown_948_,ticks_94c_;
    char unknown_950_[Enum_ov000_021735d0_7520-0x950]; signed char windowStack_1d60_[8]; signed char windowStackTop_1d68_;
    char unknown_1d69_[7]; bool messageStep_1d70_; char unknown_1d71_; unsigned short flags_1d72_;
    char unknown_1d74_[13]; unsigned char windowRebuildStep_1d81_;
};
struct Struct_ov000_021735d0 {char unknown_0_[Enum_ov000_021735d0_23756]; signed int unknown_5ccc_0_:1,isPartyColorReloadRequested_5ccc_1_:1,unknown_5ccc_2_:30;};
struct Struct_ov000_021735d0_2 {char unknown_0_[0x10];signed char windowStack_10_[8];signed char windowStackTop_18_;char unknown_19_[0x24-0x19];unsigned char flags_24_;};
struct Struct_ov000_021735d0_3;struct BGLayer_02020cb8_5;struct Struct_ov000_021735d0_4;struct Struct_ov000_021735d0_5;
extern "C" Struct_ov000_021735d0_2* GetSelectedMemberPanel_ov000_0217f8c0(Struct_ov000_021735d0_3*);
extern "C" void ClearBattleMenuTouchedIndex_ov000_02175440(void*);
extern "C" void func_ov000_02174fc0(void*);
extern "C" void func_ov000_021754fc(Struct_ov000_021735d0_4*,int);
extern "C" void func_ov000_02180b50(Struct_ov000_021735d0_5*);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" {
int* func_0202ae18(); void LoadPartyMemberColors_020dc7e8(int,int); int UpdateTextWindowManager_0205d0e0(void*,int);
void func_ov000_02175fc8(void*);void func_ov000_02174d08(void*);void func_ov000_02175024(void*,int);
void* FindPartyMemberPanel_ov000_02161318(void*,int);
void func_ov000_0217f304(void*,int,int,void*);void UpdateBattleMenu_ov000_0217c908(void*,int,int);
void RebuildBattleMenuWindowText_ov000_02176e3c(void*,void*,int,int,int,int);
int func_ov000_0217fd60(void*,int);void func_ov000_021751ac(void*);
void UpdateSelectedMemberPanelMenu_ov000_0217f00c(void*,int,int);void ExpandSelectedMemberPanel_ov000_02175258(void*);
void func_ov000_0218099c(void*,int);void func_ov000_02180a64(void*);
}
extern int data_ov000_02183ff0;extern int data_ov000_02184288[];

// USA: UpdateBattleUI_ov000_021735d0
extern "C" ARM void UpdateBattleUI_ov000_021735d0(Struct_ov000_021682ec_5* battleUI,int ticks)
{
    battleUI->ticks_94c_=ticks;
    ((BGLayer*)((BGLayer_02020cb8_5*)battleUI->unknown_8a4_))->SetOffset(-battleUI->shakeOffsetX_940_, -battleUI->shakeOffsetY_944_);
    ((BGLayer*)((BGLayer_02020cb8_5*)battleUI->unknown_8c4_))->SetOffset(0, 0);
    ((BGLayer*)((BGLayer_02020cb8_5*)battleUI->unknown_8e4_))->SetOffset(0, 0);
    GameState* gameState=GameState::GetInstance();func_0202ae18();
    if(((Struct_ov000_021735d0*)gameState)->isPartyColorReloadRequested_5ccc_1_)LoadPartyMemberColors_020dc7e8(0,-1);
    if(!ticks)ticks=1;
    int isWindowUpdateNeeded=1;
    Struct_ov000_021735d0_2* selectedPanel=GetSelectedMemberPanel_ov000_0217f8c0((Struct_ov000_021735d0_3*)battleUI);
    if(selectedPanel&&selectedPanel->windowStack_10_[selectedPanel->windowStackTop_18_]==100)isWindowUpdateNeeded=0;
    if(isWindowUpdateNeeded){
        ClearBattleMenuTouchedIndex_ov000_02175440(battleUI);
        selectedPanel=GetSelectedMemberPanel_ov000_0217f8c0((Struct_ov000_021735d0_3*)battleUI);
        int isCursorSuspended;bool isTouchMenuCursorEnabled=battleUI->isTouchMenuCursorEnabled_21c_,isKeyMenuCursorEnabled=battleUI->isKeyMenuCursorEnabled_21d_;isCursorSuspended=0;
        if(selectedPanel&&!(battleUI->flags_1d72_&0x200)&&battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_]!=6&&battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_]!=7&&!(selectedPanel->flags_24_&1))isCursorSuspended=1;
        if(isCursorSuspended){battleUI->isTouchMenuCursorEnabled_21c_=false;battleUI->isKeyMenuCursorEnabled_21d_=false;}
        battleUI->cursorChange_118_=UpdateTextWindowManager_0205d0e0(battleUI->windowManager_188_,ticks);
        if(isCursorSuspended){if(isTouchMenuCursorEnabled)battleUI->isTouchMenuCursorEnabled_21c_=true;if(isKeyMenuCursorEnabled)battleUI->isKeyMenuCursorEnabled_21d_=true;}
    }
    func_ov000_02175fc8(battleUI);func_ov000_02174d08(battleUI);func_ov000_02174fc0(battleUI);
    func_ov000_02175024(battleUI,ticks);func_ov000_021754fc((Struct_ov000_021735d0_4*)battleUI,ticks);
    if(battleUI->flags_1d72_&0x200){
        void* protagonistPanel=FindPartyMemberPanel_ov000_02161318(battleUI,(signed char)GetProtagonistObjectIndex_020100a8(GameState::GetInstance()));
        func_ov000_0217f304(battleUI,data_ov000_02183ff0,data_ov000_02184288[1],protagonistPanel);
        UpdateBattleMenu_ov000_0217c908(battleUI,data_ov000_02183ff0,data_ov000_02184288[1]);
        func_ov000_02180b50((Struct_ov000_021735d0_5*)battleUI);
        int var7=battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_]==100;
        if(var7 & IsLocalWirelessOn_0202b7d8(func_0202ae18())){
            if(battleUI->windowRebuildStep_1d81_==1){
                for(int i=0;i<2;i++)RebuildBattleMenuWindowText_ov000_02176e3c(battleUI,protagonistPanel,23,data_ov000_02183ff0,data_ov000_02184288[1],0);
                battleUI->windowRebuildStep_1d81_=2;
            }else if(battleUI->windowRebuildStep_1d81_==0)battleUI->windowRebuildStep_1d81_=1;
        }
    }
    if(battleUI->flags_1d72_&0x400)func_ov000_02180b50((Struct_ov000_021735d0_5*)battleUI);
    if(!func_ov000_0217fd60(battleUI,-1)){
        if(battleUI->messageStep_1d70_&&battleUI->loadTaskId_90c_>=0){BackgroundLoader* loader=BackgroundLoader::GetInstance();loader->RemoveTask(battleUI->loadTaskId_90c_);battleUI->loadTaskId_90c_=-1;}
    }else{
        func_ov000_021751ac(battleUI);
        if(!(battleUI->flags_1d72_&0x200)){
            if(battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_]==13){if(!(battleUI->flags_1d72_&4))UpdateSelectedMemberPanelMenu_ov000_0217f00c(battleUI,data_ov000_02183ff0,data_ov000_02184288[1]);}
            else UpdateBattleMenu_ov000_0217c908(battleUI,data_ov000_02183ff0,data_ov000_02184288[1]);
            ExpandSelectedMemberPanel_ov000_02175258(battleUI);func_ov000_0218099c(battleUI,ticks);func_ov000_02180a64(battleUI);
        }
    }
}
