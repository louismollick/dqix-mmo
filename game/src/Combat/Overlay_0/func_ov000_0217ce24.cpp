#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"

enum {Enum_ov000_0217ce24_7520=0x1d60, Enum_ov000_0217ce24_6904=0x1af8, Enum_ov000_0217ce24_336=0x150};
struct Struct_ov000_021682ec_5 {
    char unknown_0_[0x68];int weaponTypeMask_68_;
    char unknown_6c_[0x79-0x6c];unsigned char unknown_79_;
    char unknown_7a_[2];SafeAllocator callToArms_7c_;char unknown_90_[0xb3-0x90];unsigned char callToArmsFlags_b3_;
    char unknown_b4_[0x17c-0xb4];int selectedMemberIndex_17c_;
    char unknown_180_[8];char windowManager_188_[0x956-0x188];unsigned char confirmDelayCount_956_;
    char unknown_957_[Enum_ov000_0217ce24_6904-0x957];SafeAllocator allocator_1af8_;
    char unknown_1b0c_[Enum_ov000_0217ce24_7520-Enum_ov000_0217ce24_6904-0x14];signed char windowStack_1d60_[8];signed char windowStackTop_1d68_;
    char unknown_1d69_;signed char miscMenuRow_1d6a_;unsigned char memberListRow_1d6b_;
    char unknown_1d6c_[2];unsigned char weaponTypeRow_1d6e_;char unknown_1d6f_[3];unsigned short flags_1d72_;
    char unknown_1d74_[4];bool isBattleUnwinnable_1d78_;
};
struct Struct_ov000_02182a74 {char unknown_0_[0xf78];signed char unknown_f78_[4];unsigned char memberCount_f7c_;};
struct Struct_ov000_0217ce24_2 {char unknown_0_[0x56b];unsigned char npcCompanionKind_56b_0_:4,unknown_56b_4_:4;};
struct Struct_ov000_0217ce24 {char unknown_0_[Enum_ov000_0217ce24_336];Struct_ov000_0217ce24_2* pPartyMemberData_150_;};
struct Struct_0205c570;struct SoundEffectManager_02108760;struct Struct_ov000_021735d0_3;struct Struct_ov000_021735d0_2;
struct TextWindowManager_0205d81c;struct TextWindowManager_0205d6a0;struct CallToArms_02092aa4;
extern "C" int GetCursorIndex_0205d794(Struct_0205c570*);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*,int,int);
extern "C" void* GetParty_02010828(GameState*);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState*,int);
extern "C" Struct_ov000_021735d0_2* GetSelectedMemberPanel_ov000_0217f8c0(Struct_ov000_021735d0_3*);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" int func_ov000_0218155c(void*);
extern "C" void UpdateTextWindowPageNumberShown_ov000_0217a9d0(int,int,int,TextWindowManager_0205d81c*);
extern "C" void ResetCallToArms_02092aa4(CallToArms_02092aa4*, int);
extern "C" void func_02092a74(SafeAllocator*,SafeAllocator*);
extern "C" int IsBattleMenuCancelPressed_ov000_0217c5f4(void*);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*,int);
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" {
void GetZone3D_02012fe4();int IsBattleMenuConfirmPressed_ov000_0217c594(void*,int);
void* FindPartyMemberPanel_ov000_02161318(void*,int);int IsPanelShown_ov000_0217f5dc(void*);
void UpdateBattleMenuWindowText_ov000_02177038(void*,int,int,int,int);
void OpenPanelMenu_ov000_02176634(void*,void*,int,int,int);
int func_020dd3cc(int);int AddEquippedWeaponTypeBit_ov000_0217c514(int,int);
void RebuildBattleMenuWindowText_ov000_02176e3c(void*,int,int,int,int,int);
void ConfigureBattleMenuCursors_ov000_0217c638(void*,int,int);
}

extern "C" bool BattleMemberMenus(Struct_ov000_021682ec_5* battleUI, signed char* count) {
    GameState* gameState=GameState::GetInstance();
    Struct_ov000_02182a74* party=(Struct_ov000_02182a74*)GetParty_02010828(gameState);
    signed char lineUpMemberCount=0;bool hasNPCCompanion=false;
    unsigned char i=0;unsigned char memberCount=party->memberCount_f7c_;
    for(;i<memberCount;i++){
        int memberIndex=party->unknown_f78_[i];
        Struct_ov000_0217ce24* partyMember=(Struct_ov000_0217ce24*)GetPartyMemberBaseByIndex_0200ff1c(gameState,memberIndex);
        if(partyMember){
            bool isNPCCompanion=partyMember->pPartyMemberData_150_?partyMember->pPartyMemberData_150_->npcCompanionKind_56b_0_!=0:false;
            if(isNPCCompanion)hasNPCCompanion=true;
            void* panel=FindPartyMemberPanel_ov000_02161318(battleUI,memberIndex);
            if(panel&&IsPanelShown_ov000_0217f5dc(panel))lineUpMemberCount++;
        }
    }
    if(battleUI->unknown_79_<lineUpMemberCount)lineUpMemberCount=battleUI->unknown_79_;
    *count = lineUpMemberCount;
    return party->memberCount_f7c_ == 1 || hasNPCCompanion || lineUpMemberCount == 1;
}

// USA: UpdateBattleMiscMenu_ov000_0217ce24
extern "C" ARM void UpdateBattleMiscMenu_ov000_0217ce24(Struct_ov000_021682ec_5* battleUI,int panelCount,int enemyTargetCount)
{
    GetZone3D_02012fe4();
    battleUI->flags_1d72_|=0x100;
    int row=GetCursorIndex_0205d794((Struct_0205c570*)battleUI->windowManager_188_);
    if(row<0)row=0;
    battleUI->miscMenuRow_1d6a_=row;
    if(IsBattleMenuConfirmPressed_ov000_0217c594(battleUI,5)){
        battleUI->confirmDelayCount_956_=0;
        PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760,1,0);
        signed char lineUpMemberCount;
        bool individual = BattleMemberMenus(battleUI, &lineUpMemberCount);
        GameState* gameState=GameState::GetInstance();
        switch(battleUI->miscMenuRow_1d6a_){
        case 0:
            UpdateBattleMenuWindowText_ov000_02177038(battleUI,0,battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_],panelCount,enemyTargetCount);
            if(individual||battleUI->isBattleUnwinnable_1d78_){
                battleUI->memberListRow_1d6b_=0;battleUI->windowStackTop_1d68_++;battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_]=12;
                OpenPanelMenu_ov000_02176634(battleUI,GetSelectedMemberPanel_ov000_0217f8c0((Struct_ov000_021735d0_3*)battleUI),12,panelCount,enemyTargetCount);
            }else{
                battleUI->memberListRow_1d6b_=0;battleUI->windowStackTop_1d68_++;battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_]=3;
                OpenPanelMenu_ov000_02176634(battleUI,GetSelectedMemberPanel_ov000_0217f8c0((Struct_ov000_021735d0_3*)battleUI),3,panelCount,enemyTargetCount);
            }
            break;
        case 1:
            UpdateBattleMenuWindowText_ov000_02177038(battleUI,0,battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_],panelCount,enemyTargetCount);
            battleUI->weaponTypeRow_1d6e_=0;battleUI->memberListRow_1d6b_=0;battleUI->windowStackTop_1d68_++;battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_]=5;
            if(individual){
                int protagonistIndex=(signed char)GetProtagonistObjectIndex_020100a8(gameState);
                battleUI->weaponTypeMask_68_=func_020dd3cc(protagonistIndex);
                battleUI->weaponTypeMask_68_=AddEquippedWeaponTypeBit_ov000_0217c514(protagonistIndex,battleUI->weaponTypeMask_68_);
                battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_]=6;
                if(battleUI->weaponTypeMask_68_==0){
                    battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_]=43;
                    OpenPanelMenu_ov000_02176634(battleUI,FindPartyMemberPanel_ov000_02161318(battleUI,protagonistIndex),43,panelCount,enemyTargetCount);
                    break;
                }
            }
            {Struct_ov000_021735d0_2* selectedPanel=GetSelectedMemberPanel_ov000_0217f8c0((Struct_ov000_021735d0_3*)battleUI);
            OpenPanelMenu_ov000_02176634(battleUI,selectedPanel,battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_],panelCount,enemyTargetCount);}
            UpdateTextWindowPageNumberShown_ov000_0217a9d0(6,func_ov000_0218155c(battleUI),4,(TextWindowManager_0205d81c*)battleUI->windowManager_188_);
            break;
        case 2:
            battleUI->unknown_79_=lineUpMemberCount;
            UpdateBattleMenuWindowText_ov000_02177038(battleUI,0,battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_],panelCount,enemyTargetCount);
            battleUI->memberListRow_1d6b_=0;battleUI->windowStackTop_1d68_++;battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_]=8;
            OpenPanelMenu_ov000_02176634(battleUI,GetSelectedMemberPanel_ov000_0217f8c0((Struct_ov000_021735d0_3*)battleUI),8,panelCount,enemyTargetCount);
            break;
        case 3:
            RebuildBattleMenuWindowText_ov000_02176e3c(battleUI,0,battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_],panelCount,enemyTargetCount,1);
            battleUI->windowStackTop_1d68_++;battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_]=9;
            battleUI->allocator_1af8_.Reset();
            ResetCallToArms_02092aa4((CallToArms_02092aa4*)&battleUI->callToArms_7c_, (signed char)battleUI->selectedMemberIndex_17c_);
            func_02092a74(&battleUI->callToArms_7c_,&battleUI->allocator_1af8_);
            battleUI->callToArmsFlags_b3_|=8;
            break;
        }
    }else if(IsBattleMenuCancelPressed_ov000_0217c5f4(battleUI)){
        battleUI->confirmDelayCount_956_=0;
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)battleUI->windowManager_188_,0);
        battleUI->windowStack_1d60_[battleUI->windowStackTop_1d68_]=0;battleUI->windowStackTop_1d68_--;
        ConfigureBattleMenuCursors_ov000_0217c638(battleUI,panelCount,enemyTargetCount);
    }
}
