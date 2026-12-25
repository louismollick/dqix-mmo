#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
enum {Enum_ov000_0217ae90_130=0xc2,Enum_ov000_0217ae90_1085=0x47d,Enum_ov000_0217ae90_7538=0x1faa};
#else
enum {Enum_ov000_0217ae90_130=0x82,Enum_ov000_0217ae90_1085=0x43d,Enum_ov000_0217ae90_7538=0x1d72};
#endif
struct Struct_ov000_0217ae90_2 {
    char unknown_0_[8];signed char windowStack_8_[8];signed char windowStackTop_10_;char unknown_11_[3];
    signed char commandType_14_;unsigned char enemyTargetSlot_15_;short abilityIndex_16_;
    signed char spellIndex_18_,allyTargetRow_19_,itemIndex_1a_,coupDeGraceRow_1b_;char unknown_1c_[2];short actionId_1e_;
    char unknown_20_[6];signed char targetMemberIndex_26_;char unknown_27_[9];
};
struct Struct_0201099c_3;struct Struct_0205c570;struct TextWindowManager_0205da38;struct TextWindowManager_0205d6a0;
struct Struct_0203c108_3;struct SoundEffectManager_02108760;
struct Struct_ov000_021682ec_5 {
    int unknown_0_;Struct_0201099c_3* pStringList_4_;Struct_ov000_0217ae90_2 commandState_8_;
    Struct_0205c570* pWindowManager_38_;char unknown_3c_[0x4c-0x3c];int memberIndex_4c_;
    char unknown_50_[Enum_ov000_0217ae90_130-0x50];short spellCount_82_,abilityCount_84_;signed char itemCount_86_;
    char unknown_87_[Enum_ov000_0217ae90_1085-Enum_ov000_0217ae90_130-5];signed char cursorMarkRebuildWindowId_43d_;
    char unknown_43e_[6];unsigned char isTargetListReopening_444_;
};
struct Struct_ov000_0217ab8c_2 {char unknown_0_[Enum_ov000_0217ae90_7538];unsigned short flags_1d72_;};
#if defined(jpn)
struct Struct_ov000_02184294 {Struct_ov000_0217ab8c_2* pBattleUI_8_;void* unknown_0_;int unknown_8_;};
#else
struct Struct_ov000_02184294 {void* unknown_0_;int unknown_4_;Struct_ov000_0217ab8c_2* pBattleUI_8_;};
#endif
struct Struct_ov000_0217ae90 {char unknown_0_[0x3b];unsigned char unknown_3b_0_:3,isCoupDeGraceReady_3b_3_:1,unknown_3b_4_:4;};
struct Struct_ov000_0215ed8c_4 {char unknown_0_[0x138];Struct_ov000_0217ae90* pCurrentStats_138_;};
extern Struct_ov000_02184294 data_ov000_02184294;
extern SoundEffectManager_02108760 gSoundEffectManager_02108760;
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState*,int);
extern "C" int func_02053c6c(unsigned char*);
extern "C" int GetCursorIndex_0205d794(Struct_0205c570*);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*,int,int);
extern "C" void SetSpriteText_0203c108(Struct_0203c108_3*,char*);
extern "C" int IsPanelMenuCancelPressed_ov000_0217ab48(void*);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*,int);
extern "C" int IsEntryTouchedAgain_0205da38(struct TextWindowManager_0205da38* windowManager, int arg1);
extern "C" {
void GetZone3D_02012fe4();
void* GetListedEnemyCount_ov000_02174504(Struct_ov000_0217ab8c_2*);
int func_ov000_0217c2a0(void*);int FindSavedActionIndex_ov000_0217aa78(void*,int,int);
void UpdatePanelUsableAbilities_ov000_0217c32c(void*);void func_ov000_02171c04(void*);
}

// USA: UpdatePanelCommandMenu_ov000_0217ae90
extern "C" ARM int UpdatePanelCommandMenu_ov000_0217ae90(Struct_ov000_021682ec_5* panel)
{
    Struct_ov000_0215ed8c_4* partyMember=(Struct_ov000_0215ed8c_4*)GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(),panel->memberIndex_4c_);
    int memberData=0;
    if(partyMember)memberData=func_02053c6c((unsigned char*)partyMember);
    GetZone3D_02012fe4();
    Struct_ov000_0217ae90_2* commandState=&panel->commandState_8_;
    commandState->commandType_14_=GetCursorIndex_0205d794(panel->pWindowManager_38_);
    commandState->actionId_1e_=0;
    data_ov000_02184294.pBattleUI_8_->flags_1d72_|=0x100;
    bool isConfirmKeyPressed=g_keyManager.TestKeysPressed(0x601);
    bool isConfirmed=isConfirmKeyPressed | IsEntryTouchedAgain_0205da38((TextWindowManager_0205da38*)panel->pWindowManager_38_,20);
    if(isConfirmed){
        panel->isTargetListReopening_444_=0;
        data_ov000_02184294.unknown_0_=GetListedEnemyCount_ov000_02174504(data_ov000_02184294.pBattleUI_8_);
        switch(commandState->commandType_14_){
        case 0:
            panel->cursorMarkRebuildWindowId_43d_=panel->commandState_8_.windowStack_8_[panel->commandState_8_.windowStackTop_10_];
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760,1,0);
            commandState->windowStackTop_10_++;commandState->windowStack_8_[commandState->windowStackTop_10_]=14;
            commandState->enemyTargetSlot_15_=0;commandState->allyTargetRow_19_=-1;commandState->targetMemberIndex_26_=-1;commandState->actionId_1e_=1;
            if(func_ov000_0217c2a0(panel)){
                commandState->windowStack_8_[commandState->windowStackTop_10_]=100;
                SetSpriteText_0203c108((Struct_0203c108_3*)panel->unknown_50_,(char*)((int)((StringList*)(panel->pStringList_4_))->GetString(0x7534)));
            }
            return commandState->windowStack_8_[commandState->windowStackTop_10_];
        case 1:
            panel->cursorMarkRebuildWindowId_43d_=panel->commandState_8_.windowStack_8_[panel->commandState_8_.windowStackTop_10_];
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760,1,0);
            if(panel->spellCount_82_){
                commandState->windowStackTop_10_++;commandState->windowStack_8_[commandState->windowStackTop_10_]=15;commandState->spellIndex_18_=0;
                if(memberData)commandState->spellIndex_18_=FindSavedActionIndex_ov000_0217aa78(panel,panel->spellCount_82_,0);
                return commandState->windowStack_8_[commandState->windowStackTop_10_];
            }else{
                data_ov000_02184294.pBattleUI_8_->flags_1d72_&=~0x100;
                commandState->windowStackTop_10_++;commandState->windowStack_8_[commandState->windowStackTop_10_]=27;commandState->spellIndex_18_=-1;
                return commandState->windowStack_8_[commandState->windowStackTop_10_];
            }
        case 2:
            panel->cursorMarkRebuildWindowId_43d_=panel->commandState_8_.windowStack_8_[panel->commandState_8_.windowStackTop_10_];commandState->actionId_1e_=3;
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760,1,0);
            SetSpriteText_0203c108((Struct_0203c108_3*)panel->unknown_50_,(char*)((int)((StringList*)(panel->pStringList_4_))->GetString(0x7536)));
            commandState->windowStackTop_10_++;commandState->windowStack_8_[commandState->windowStackTop_10_]=100;
            return commandState->windowStack_8_[commandState->windowStackTop_10_];
        case 3:
            panel->cursorMarkRebuildWindowId_43d_=panel->commandState_8_.windowStack_8_[panel->commandState_8_.windowStackTop_10_];
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760,1,0);
            if(panel->abilityCount_84_){
                commandState->windowStackTop_10_++;commandState->windowStack_8_[commandState->windowStackTop_10_]=16;commandState->abilityIndex_16_=0;
                if(memberData)commandState->abilityIndex_16_=FindSavedActionIndex_ov000_0217aa78(panel,panel->abilityCount_84_,1);
                UpdatePanelUsableAbilities_ov000_0217c32c(panel);
                return commandState->windowStack_8_[commandState->windowStackTop_10_];
            }else{
                data_ov000_02184294.pBattleUI_8_->flags_1d72_&=~0x100;
                commandState->windowStackTop_10_++;commandState->windowStack_8_[commandState->windowStackTop_10_]=28;commandState->abilityIndex_16_=-1;
                return commandState->windowStack_8_[commandState->windowStackTop_10_];
            }
        case 4:
            panel->cursorMarkRebuildWindowId_43d_=panel->commandState_8_.windowStack_8_[panel->commandState_8_.windowStackTop_10_];
            PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760,1,0);
            func_ov000_02171c04(panel);
            if(panel->itemCount_86_){
                commandState->windowStackTop_10_++;commandState->windowStack_8_[commandState->windowStackTop_10_]=17;commandState->itemIndex_1a_=0;
                return commandState->windowStack_8_[commandState->windowStackTop_10_];
            }else{
                data_ov000_02184294.pBattleUI_8_->flags_1d72_&=~0x100;
                commandState->windowStackTop_10_++;commandState->windowStack_8_[commandState->windowStackTop_10_]=29;commandState->itemIndex_1a_=-1;
                return commandState->windowStack_8_[commandState->windowStackTop_10_];
            }
        case 5:
            if(partyMember->pCurrentStats_138_->isCoupDeGraceReady_3b_3_){
                panel->cursorMarkRebuildWindowId_43d_=panel->commandState_8_.windowStack_8_[panel->commandState_8_.windowStackTop_10_];
                PlaySoundEffect_0205eaa0(&gSoundEffectManager_02108760,1,0);
                commandState->windowStackTop_10_++;commandState->windowStack_8_[commandState->windowStackTop_10_]=21;commandState->coupDeGraceRow_1b_=0;
                return commandState->windowStack_8_[commandState->windowStackTop_10_];
            }
            break;
        }
    }else if(IsPanelMenuCancelPressed_ov000_0217ab48(panel)){
        commandState->actionId_1e_=0;data_ov000_02184294.pBattleUI_8_->flags_1d72_&=~0x100;
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)panel->pWindowManager_38_,1);
        return -2;
    }
    return -1;
}
