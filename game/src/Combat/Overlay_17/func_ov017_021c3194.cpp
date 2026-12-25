#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
enum { Enum_ov017_021c3194_92 = 0x28, Enum_ov017_021c3194_6578 = 0x17e2, Enum_ov017_021c3194_2456 = 0x868 };
#else
enum { Enum_ov017_021c3194_92 = 0x5c, Enum_ov017_021c3194_6578 = 0x19b2, Enum_ov017_021c3194_2456 = 0x998 };
#endif

struct Struct_ov017_021c3194_2 {
    char unknown_0_[0x10];
    void* pTargetNoun_10_;
    char unknown_14_[Enum_ov017_021c3194_92 - 0x14];
    char* pTextBuffer_5c_;
    char unknown_60_[Enum_ov017_021c3194_2456 - Enum_ov017_021c3194_92 - sizeof(char*)];
    int isOpen_998_;
    char unknown_99c_[Enum_ov017_021c3194_6578 - Enum_ov017_021c3194_2456 - sizeof(int)];
    unsigned char hasTextSound_19b2_;
};

extern "C" Struct_ov017_021c3194_2* GetMessageWindow_020421a0(void);
extern "C" void StopGesture_020531f0(void* gameObject);
struct Struct_02018300_3;
extern "C" void DisablePlayerControl_020397cc(struct Struct_02018300_3* object, int standStill);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" void InitPartyMemberNoun_020e4bf4(void* noun, int partyMemberIndex);
#if !defined(jpn)
extern "C" void StartMessage_0204500c(void*, const char*, int, int);
#endif
#if defined(jpn)
extern "C" void StartMessage_0204500c(void*, const char*, int);
extern char data_ov017_021d882c[];
#endif
extern "C" void EnablePlayerControl_020397c0(void* object);

struct Struct_ov017_021c3194 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    unsigned char unknown_2_[6];
    unsigned char step_8_;
    unsigned char partyMemberIndex_9_;
};

// USA: UpdatePartyMemberMessageTask_ov017_021c3194
extern "C" ARM void UpdatePartyMemberMessageTask_ov017_021c3194(Struct_ov017_021c3194* task) {
    GameState* gameState = GameState::GetInstance();
    GetGameResources();
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    GameObject* member = gameState->GetPartyMemberByIndex(task->partyMemberIndex_9_);
    Struct_ov017_021c3194_2* messageWindow = GetMessageWindow_020421a0();

    if (member == NULL) {
        task->step_8_ = 2;
    }

    unsigned char step = task->step_8_;
    if (step == 0) {
        if (currentLeader != NULL) {
            StopGesture_020531f0(currentLeader);
            DisablePlayerControl_020397cc((struct Struct_02018300_3*)currentLeader, 1);
        }
        ClearMessageParams_02046380(messageWindow);
        char* textBuffer = messageWindow->pTextBuffer_5c_;
#if defined(jpn)
        sprintf(textBuffer, data_ov017_021d882c, (char*)member->baseStats_);
        StartMessage_0204500c(messageWindow, textBuffer, 0);

#else
        sprintf(textBuffer, (const char*)((int)GetGameString((eGameString)(0x25))));
        char memberNoun[0xc];
        InitPartyMemberNoun_020e4bf4(memberNoun, task->partyMemberIndex_9_);
        messageWindow->pTargetNoun_10_ = memberNoun;
        StartMessage_0204500c(messageWindow, textBuffer, 0, 0xe3);

#endif
        messageWindow->hasTextSound_19b2_ = 0;
        messageWindow->isOpen_998_ = 1;
        task->step_8_ = 1;
        return;
    }
    if (step == 1) {
        if (messageWindow->isOpen_998_ == 0) {
            task->step_8_ = 2;
        }
        return;
    }
    if (step == 2) {
        EnablePlayerControl_020397c0(currentLeader);
        task->isFinished_1_ = 1;
    }
}
