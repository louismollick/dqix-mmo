#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

extern "C" int RemoveDepartedPlayer_ov017_02195658(void);
extern "C" void* GetBattleJoinTable_0207d78c(void);
extern "C" void RemovePartyMemberPanel_ov000_02174a50(void* battleUI, int memberIndex);
extern "C" void RemovePartyMemberFromBattle_020a367c(unsigned char* battleSetup, int partyMemberIndex);

struct Struct_0207da94;
extern "C" void RemoveMemberFromBattleJoinTable_0207da94(struct Struct_0207da94* record, int memberIndex);

extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);

extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4(void);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void* battleScene, int flags);

extern "C" void func_ov023_021f52c8(void* arg0);
extern "C" void CloseAndRedrawTextWindows_ov023_021d8b6c(void* panel);
extern "C" void CloseResultPanel_ov023_021d8af8(void* resultPanel);
extern "C" void func_ov023_021d8bb4(void* arg0);

struct Struct_020e6d5c_2 { unsigned int handlerAddress_0_; unsigned int thisAdjustment_4_; };
extern struct Struct_020e6d5c_2 gNullMemberFunctionPointer_020e6d5c;

struct Struct_ov023_021fe148 { unsigned int handlerAddress_0_; unsigned int thisAdjustment_4_; };
extern struct Struct_ov023_021fe148 gBattleEndPhaseHandlers_ov023_021fe148[];

struct Struct_ov023_021ed9f8 {
    void* pPhaseState_0_;
    char unknown_4_[4];
    unsigned int initGuard_8_;
};
extern "C" struct Struct_ov023_021ed9f8 _ZZ21inline_ov023_021f4c04vE1s;

struct Struct_ov023_021ed9f8_2 {
    char unknown_0_[4];
    int loadTaskId_4_;
    int loadTaskId_8_;
    int loadTaskId_c_;
};

// USA: UpdateBattleEndSequence_ov023_021ed9f8
extern "C" ARM void UpdateBattleEndSequence_ov023_021ed9f8(char* battleScene) {
#if defined(jpn)
 enum {Enum_ov023_021ed9f8_672=0x21c, Enum_ov023_021ed9f8_14176=0x371c, Enum_ov023_021ed9f8_3756=0xe28, Enum_ov023_021ed9f8_30673=0x79c1, Enum_ov023_021ed9f8_21896=0x5778};
#else
 enum {Enum_ov023_021ed9f8_672=0x2a0, Enum_ov023_021ed9f8_14176=0x3760, Enum_ov023_021ed9f8_3756=0xeac, Enum_ov023_021ed9f8_30673=0x77d1, Enum_ov023_021ed9f8_21896=0x5588};
#endif
    GameState::GetInstance();
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    ((int)GetGameResources());
    unsigned char* battleSetup = *(unsigned char**)(battleScene + Enum_ov023_021ed9f8_672);
    int departedPlayerIndex = RemoveDepartedPlayer_ov017_02195658();
    if (departedPlayerIndex > 0) {
        void* battleJoinTable = GetBattleJoinTable_0207d78c();
        RemovePartyMemberPanel_ov000_02174a50(battleScene + Enum_ov023_021ed9f8_14176, departedPlayerIndex);
        RemovePartyMemberFromBattle_020a367c(battleSetup, departedPlayerIndex & 0xff);
        RemoveMemberFromBattleJoinTable_0207da94((struct Struct_0207da94*)battleJoinTable, (int)(unsigned char)departedPlayerIndex);
        if (departedPlayerIndex == (signed char)battleSetup[0x2a]) {
            for (int i = 0; i < 4; i++) {
                if (IsPartyMemberInBattle_020a35e0(battleSetup, i & 0xff)) {
                    battleSetup[0x2a] = i;
                    break;
                }
            }
        }
    }

    unsigned int initGuard = _ZZ21inline_ov023_021f4c04vE1s.initGuard_8_;
    if (!(initGuard & 1)) {
        unsigned int nullHandlerAddress = *(volatile unsigned int*)&gNullMemberFunctionPointer_020e6d5c.handlerAddress_0_;
        unsigned int nullThisAdjustment = *(volatile unsigned int*)&gNullMemberFunctionPointer_020e6d5c.thisAdjustment_4_;
        *(unsigned int*)((char*)gBattleEndPhaseHandlers_ov023_021fe148 + 0x88) = nullHandlerAddress;
        *(unsigned int*)((char*)gBattleEndPhaseHandlers_ov023_021fe148 + 0x8c) = nullThisAdjustment;
        _ZZ21inline_ov023_021f4c04vE1s.initGuard_8_ = initGuard | 1;
    }

    int phase = *(int*)(battleScene + Enum_ov023_021ed9f8_3756);
    struct Struct_ov023_021fe148* phaseHandler = &gBattleEndPhaseHandlers_ov023_021fe148[phase];
    void* adjustedScene = battleScene + ((int)phaseHandler->thisAdjustment_4_ >> 1);
    void* handlerFunction;
    if (phaseHandler->thisAdjustment_4_ & 1) {
        handlerFunction = *(void**)((char*)*(void**)adjustedScene + phaseHandler->handlerAddress_0_);
    } else {
        handlerFunction = (void*)phaseHandler->handlerAddress_0_;
    }
    int nextPhase = ((int(*)(void*))handlerFunction)(adjustedScene);
    *(int*)(battleScene + Enum_ov023_021ed9f8_3756) = nextPhase;

    int isHostDisconnectHandled = 0;
    if (IsLocalWirelessHostDisconnected_ov017_021959b4()) {
        if (*(unsigned char*)(battleScene + Enum_ov023_021ed9f8_30673) == 0) {
            SetBattleSceneFlags_ov000_02160fa8(battleScene, 0x2000000);
            isHostDisconnectHandled = 1;
        }
    }

    if (isHostDisconnectHandled) {
        func_ov023_021f52c8((char*)_ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_ + 0xf4);
        if (*(void**)(battleScene + Enum_ov023_021ed9f8_21896) != NULL) {
            CloseAndRedrawTextWindows_ov023_021d8b6c(*(void**)(battleScene + Enum_ov023_021ed9f8_21896));
            CloseResultPanel_ov023_021d8af8(*(void**)(battleScene + Enum_ov023_021ed9f8_21896));
            *(void**)(battleScene + Enum_ov023_021ed9f8_21896) = NULL;
        }

        if (((Struct_ov023_021ed9f8_2*)_ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_)->loadTaskId_4_ > -1) {
            ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(((Struct_ov023_021ed9f8_2*)_ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_)->loadTaskId_4_));
        }
        if (((Struct_ov023_021ed9f8_2*)_ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_)->loadTaskId_8_ > -1) {
            ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(((Struct_ov023_021ed9f8_2*)_ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_)->loadTaskId_8_));
        }
        if (((Struct_ov023_021ed9f8_2*)_ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_)->loadTaskId_c_ > -1) {
            ((BackgroundLoader*)(backgroundLoader))->RemoveTask((int)(((Struct_ov023_021ed9f8_2*)_ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_)->loadTaskId_c_));
        }

        ((Struct_ov023_021ed9f8_2*)_ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_)->loadTaskId_4_ = -1;
        ((Struct_ov023_021ed9f8_2*)_ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_)->loadTaskId_8_ = -1;
        ((Struct_ov023_021ed9f8_2*)_ZZ21inline_ov023_021f4c04vE1s.pPhaseState_0_)->loadTaskId_c_ = -1;
        return;
    }

    void* resultPanel = *(void**)(battleScene + Enum_ov023_021ed9f8_21896);
    if (resultPanel == NULL) return;
    func_ov023_021d8bb4(resultPanel);
}
