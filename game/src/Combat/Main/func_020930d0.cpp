#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

struct Queue_02038598_5;
struct Struct_02092cd0;

extern "C" void func_02092d60(void* arg0, int arg1);
extern "C" int GetMessageChoice_020457e0(char* window);
extern "C" unsigned char* func_ov017_021b8478(void* arg0);
extern "C" void QueueNotice_02094030(int* noticeQueue, short noticeId, short arg2, int memberIndex);
extern "C" char* GetMessageWindow_020421a0(void);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" int* GetNoticeQueue_020936f8(void);
extern "C" unsigned int func_02092cd0(Struct_02092cd0* arg0, int arg1);
extern "C" int func_02092d18(Struct_02092cd0* arg0, int arg1);
extern "C" int IsTypeInQueue_02046b60(struct Queue_02038598_5* queue, int type);
extern "C" int CountPartyMembersInBattle_020a35f8(unsigned char* battleSetup);

struct Struct_02092cd0 {
    char unknown_0_[0x30];
    short messageIndex_30_;
    short messageDelay_32_;
    unsigned char step_34_;
    unsigned char subStep_35_;
    char unknown_36_[0x39 - 0x36];
    signed char noticeDelayCount_39_;
    char unknown_3a_;
    unsigned char hasNothingHappened_3b_;
};

struct Struct_020930d0 {
    char unknown_0_[0xf7c];
    unsigned char memberCount_f7c_;
};

struct Struct_020930d0_2 {
#if defined(jpn)
    char unknown_0_[0x7ca2];
#else
    char unknown1_0_[0x7f76];
#endif
    unsigned char callToArmsAnswers_7f76_[4];
    unsigned char callToArmsAnswerFlags_7f7a_;
};

struct Struct_020930d0_3 {
#if defined(jpn)
    char unknown_0_[0x868];
#else
    char unknown1_0_[0x998];
#endif
    int isOpen_998_;
    char unknown_99c_[0x9a0 - 0x99c];
    int messageState_9a0_;
};

// USA: UpdateCallToArmsWait_020930d0
extern "C" ARM void UpdateCallToArmsWait_020930d0(struct Struct_02092cd0* callToArms) {
    GameResources* gameResources;
    GameState* gameState;
    Struct_020930d0_3* messageWindow;
    int* noticeQueue;
    unsigned int answerCount;
    unsigned char totalMemberCount;
    int i;
    struct Struct_020930d0* party;
    struct Queue_02038598_5* taskQueue;
    unsigned char subStep;

    gameState = GameState::GetInstance();
    messageWindow = (Struct_020930d0_3*)GetMessageWindow_020421a0();
    gameResources = GetGameResources();
    taskQueue = (struct Queue_02038598_5*)gameResources->unknown_ptr_array_36fc[0];
    party = (struct Struct_020930d0*)GetParty_02010828(gameState);
    noticeQueue = GetNoticeQueue_020936f8();
    subStep = callToArms->subStep_35_;

    if (subStep == 0) {
        callToArms->messageIndex_30_ = 0;
        callToArms->subStep_35_++;
        return;
    }

    if (subStep == 1) {
        answerCount = func_02092cd0(callToArms, 1);
        totalMemberCount = 0;
        for (i = 0; i < 4; i++) {
            if (gameState->GetPartyMemberByIndex(i)) totalMemberCount++;
        }
        unsigned char partyMemberCount = party->memberCount_f7c_;
        unsigned char absentMemberCount = totalMemberCount - partyMemberCount;
        unsigned char expectedMemberCount = partyMemberCount + absentMemberCount;
        int isCallOver = 0;
        if (absentMemberCount == 0) {
            isCallOver = 1;
        } else if (answerCount == 0) {
            answerCount = 0;
            for (int j = 0; j < 4; j++) {
                if (((struct Struct_020930d0_2*)gameState)->callToArmsAnswerFlags_7f7a_ & (1 << j)) answerCount = (answerCount + 1) & 0xff;
            }
            if (answerCount >= absentMemberCount) isCallOver = 1;
        }
        if (isCallOver) {
            if (callToArms->messageDelay_32_ != 0) return;
            ResetMessageWindow_02043204((char*)messageWindow);
            int messageIndex;
            int noAnswerCount = func_02092cd0(callToArms, 0);
            int sameBattleCount = func_02092cd0(callToArms, 5);
            if (noAnswerCount == 4 && absentMemberCount == 0) {
                messageIndex = 8;
            } else {
                messageIndex = 6;
                if (IsTypeInQueue_02046b60(taskQueue, 10)) {
                    if (expectedMemberCount == CountPartyMembersInBattle_020a35f8(func_ov017_021b8478(gameResources->unknown_ptr_3718)) && noAnswerCount + sameBattleCount == 4) callToArms->hasNothingHappened_3b_ = 1;
                }
            }
            callToArms->messageIndex_30_ = messageIndex;
            callToArms->subStep_35_ = 3;
        } else {
            if (messageWindow->isOpen_998_ != 0) return;
            callToArms->messageIndex_30_ = 5;
            callToArms->subStep_35_++;
        }
        return;
    }

    if (subStep == 2) {
        if (messageWindow->messageState_9a0_ != 0) return;
        int choice = GetMessageChoice_020457e0((char*)messageWindow);
        if (choice == 0) {
            callToArms->subStep_35_ = 3;
            func_02092d60(callToArms, 0);
            return;
        }
        if (choice == 1) {
            callToArms->subStep_35_ = 1;
            callToArms->messageDelay_32_ = 0;
        }
        return;
    }

    if (subStep == 3) {
        if (callToArms->noticeDelayCount_39_ < 10) {
            callToArms->noticeDelayCount_39_ += gameState->GetTickCount();
            return;
        }
        if (callToArms->hasNothingHappened_3b_ != 0) {
            callToArms->hasNothingHappened_3b_ = 0;
            QueueNotice_02094030(noticeQueue, 0x4e24, -1, 0);
        }
        if (func_02092cd0(callToArms, 2) > 1) {
            QueueNotice_02094030(noticeQueue, 0x4e22, -1, func_02092d18(callToArms, 2));
        } else if (func_02092cd0(callToArms, 2) == 1) {
            QueueNotice_02094030(noticeQueue, 0x4e21, -1, func_02092d18(callToArms, 2));
        }
        for (unsigned char k = 0; k < 4; k++) {
            if (((struct Struct_020930d0_2*)gameState)->callToArmsAnswers_7f76_[k] == 4) {
                QueueNotice_02094030(noticeQueue, 0x2711, -1, (signed char)k);
            }
        }
        callToArms->subStep_35_++;
        return;
    }

    if (subStep == 4) {
        if (messageWindow->isOpen_998_ == 0) {
            callToArms->step_34_ = 4;
            callToArms->subStep_35_ = 0;
        }
    }
}
