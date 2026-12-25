#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Combat/CombatantRecovery.h"

struct Struct_ov017_021aa1ac {
    char unknown_0_[0xf78];
    signed char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

struct Struct_ov017_021aa1ac_2 {
#if defined(jpn)
    char unknown_0_[0x868];
#else
    char unknown1_0_[0x998];
#endif
    int isOpen_998_;
#if defined(jpn)
    char unknown_86c_[0x17e2 - 0x86c];
#else
    char unknown_99c_[0x19b2 - 0x99c];
#endif
    unsigned char hasTextSound_19b2_;
};

struct Struct_ov017_021aa1ac_3 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[6];
    short memberIndices_8_[4];
    unsigned char memberCount_10_;
    unsigned char shownCount_11_;
    unsigned short step_12_;
};

extern "C" Struct_ov017_021aa1ac_2* GetMessageWindow_020421a0(void);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" void __clear(void* arg0, unsigned int arg1);
#if defined(jpn)
extern "C" void StartMessage_0204500c(Struct_ov017_021aa1ac_2* window, const char* text, int arg2);
#else
extern "C" void StartMessage_0204500c(Struct_ov017_021aa1ac_2* window, const char* text, int arg2, int arg3);
#endif
extern "C" int func_ov017_021aa080(void);

extern char gHPDroppedToOneMessageFormat_ov017_021d783c[];
extern char gAddTag_ov017_021d7868[];

// USA: UpdatePartyHPToOneTask_ov017_021aa1ac
extern "C" ARM void UpdatePartyHPToOneTask_ov017_021aa1ac(Struct_ov017_021aa1ac_3* task) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov017_021aa1ac* party = (Struct_ov017_021aa1ac*)GetParty_02010828(gameState);
    Struct_ov017_021aa1ac_2* messageWindow = GetMessageWindow_020421a0();
    int partyMemberCount = party->memberCount_f7c_;
    if (task->step_12_ == 0) {
        memset(task->memberIndices_8_, -1, sizeof(task->memberIndices_8_));
        task->shownCount_11_ = 0;
        task->memberCount_10_ = 0;
        for (int i = 0; i < partyMemberCount; i++) {
            int memberObjectIndex = party->memberObjectIndices_f78_[i];
            GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberObjectIndex);
            if (member == NULL) {
                continue;
            }
            Struct_020200c0* memberStatus = member->unknown_ac_.unknown_84_;
            if (memberStatus->unknown_0_ & 1) {
                continue;
            }
            memberStatus->unknown_4_ = 1;
            QueuePartyMemberStatusPacket_ov017_021c9e00(memberObjectIndex, 1, 0, 1);
            task->memberIndices_8_[task->memberCount_10_++] = memberObjectIndex;
        }
        if (task->memberCount_10_ != 0) {
            char messageText[0x100];
            __clear(messageText, sizeof(messageText));
            sprintf(messageText, gHPDroppedToOneMessageFormat_ov017_021d783c, GetPartyMemberBaseByIndex_0200ff1c(gameState, task->memberIndices_8_[0])->baseStats_);
            if (++task->shownCount_11_ >= task->memberCount_10_) {
                task->step_12_++;
            } else {
                strcat(messageText, gAddTag_ov017_021d7868);
            }
#if defined(jpn)
            StartMessage_0204500c(messageWindow, messageText, 0);
#else
            StartMessage_0204500c(messageWindow, messageText, 0, 0xe3);
#endif
            messageWindow->hasTextSound_19b2_ = 0;
            messageWindow->isOpen_998_ = 1;
        }
        task->step_12_++;
    } else if (task->step_12_ == 1) {
        if (func_ov017_021aa080() == 0) {
            return;
        }
        if (task->shownCount_11_ >= task->memberCount_10_) {
            return;
        }
        char nextMessageText[0x100];
        __clear(nextMessageText, sizeof(nextMessageText));
        sprintf(nextMessageText, gHPDroppedToOneMessageFormat_ov017_021d783c, GetPartyMemberBaseByIndex_0200ff1c(gameState, task->memberIndices_8_[task->shownCount_11_])->baseStats_);
        if (++task->shownCount_11_ >= task->memberCount_10_) {
            task->step_12_++;
        } else {
            strcat(nextMessageText, gAddTag_ov017_021d7868);
        }
#if defined(jpn)
        StartMessage_0204500c(messageWindow, nextMessageText, 0);
#else
        StartMessage_0204500c(messageWindow, nextMessageText, 0, 0xe3);
#endif
        messageWindow->hasTextSound_19b2_ = 0;
        messageWindow->isOpen_998_ = 1;
    } else if (task->step_12_ == 2) {
        if (func_ov017_021aa080() != 0) {
            task->isFinished_1_ = 1;
        }
    }
}
