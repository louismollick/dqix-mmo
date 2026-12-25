#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

struct FontLoader_0208cb08;
extern "C" void* GetMessageWindow_020421a0();
struct Queue_02038598_5;
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5*, int);
extern "C" void func_ov016_0218b5c0(int, int);
extern "C" void RequestPartyMemberPanelRedraw_ov017_0218b5f8(int);
extern "C" void ClearMessageParams_02046380(void*);
#if defined(jpn)
extern "C" void StartMessage_0204500c(void*, void*, int);
#else
extern "C" void StartMessage_0204500c(void*, void*, int, int);
#endif
extern "C" void SetMessageWindowBottomLayout_02042b3c(void*);
extern "C" void ResetMessageWindow_02043204(char*);
extern char data_020f2348[];

struct Struct_020d7b04_2 {
#if defined(jpn)
    char text_0_[0x4f];
    unsigned char isFontLoadNeeded_6f_0_ : 7;
#else
    char text_0_[0x6f];
    unsigned char isFontLoadNeeded_6f_0_ : 6;
    unsigned char isWrapNarrow_6f_6_ : 1;
#endif
    unsigned char isFontLoadSkippedInFieldMenu_6f_7_ : 1;
};

struct Struct_020d7b04_3 {
    Struct_020d7b04_2 messages_0_[3];
    unsigned char messageCount_150_0_ : 6;
    unsigned char isShowing_150_6_ : 1;
    unsigned char isFontRequested_150_7_ : 1;
    unsigned char unknown_151_;
    unsigned short remainingTimeMs_152_;
};

struct Struct_020d7b04 {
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
#if defined(jpn)
    char unknown_17e3_[0x17ff - 0x17e3];
    unsigned char unknown_17ff_0_ : 2;
    unsigned char isMessageHeld_19d0_ : 1;
    unsigned char unknown_17ff_3_ : 5;
#else
    char unknown_19b3_[0x19d0 - 0x19b3];
    unsigned char isMessageHeld_19d0_;
#endif
};

extern "C" ARM void UpdateTimedMessageQueue_020d7b04(Struct_020d7b04_3* queue) {
    char messageText[0xc8];
    GameState* gameState = GameState::GetInstance();
    FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
    Struct_020d7b04* messageWindow = static_cast<Struct_020d7b04*>(GetMessageWindow_020421a0());
    if (queue->isFontRequested_150_7_ && !UpdateFontLoad_02094b4c(fontLoader)) return;

    void* taskQueue = GetGameResources()->unknown_ptr_array_36fc[0];
    if (IsTypeInQueue_02046b60((Queue_02038598_5*)taskQueue, 0x25)) return;
    if (IsTypeInQueue_02046b60((Queue_02038598_5*)taskQueue, 0x26)) return;

    unsigned short deltaTime = gameState->GetEffectiveDeltaTime();
    if (queue->remainingTimeMs_152_ != 0) {
        if (deltaTime < queue->remainingTimeMs_152_) {
            queue->remainingTimeMs_152_ -= deltaTime;
            return;
        }
        if (messageWindow->isMessageHeld_19d0_) return;
        queue->remainingTimeMs_152_ = 0;
        if (queue->messageCount_150_0_ == 0) return;
        memcpy(&queue->messages_0_[0], &queue->messages_0_[1], sizeof(Struct_020d7b04_2));
        memcpy(&queue->messages_0_[1], &queue->messages_0_[2], sizeof(Struct_020d7b04_2));
        queue->messageCount_150_0_--;
        if (queue->messageCount_150_0_ == 0) {
            func_ov016_0218b5c0(1, -1);
            RequestPartyMemberPanelRedraw_ov017_0218b5f8(-1);
        }
        return;
    }

    if (messageWindow->isMessageHeld_19d0_) return;
    if (queue->messageCount_150_0_ != 0) {
        if (queue->messages_0_[0].isFontLoadNeeded_6f_0_ != 0) {
            int isFontLoadAllowed = 1;
            if (queue->messages_0_[0].isFontLoadSkippedInFieldMenu_6f_7_) {
                isFontLoadAllowed = !IsTypeInQueue_02046b60((Queue_02038598_5*)taskQueue, 0xc);
            }
            if (isFontLoadAllowed) {
                ClearLoadedFontSetForSize_02094b3c(fontLoader, 10);
                RequestSingleFontLoad_02094b30(fontLoader, 505, 0);
                queue->messages_0_[0].isFontLoadNeeded_6f_0_ = 0;
                queue->isFontRequested_150_7_ = 1;
                return;
            }
        }
        sprintf(messageText, data_020f2348, queue->messages_0_[0].text_0_);
        if (queue->messageCount_150_0_ > 1) {
            queue->remainingTimeMs_152_ = 1000;
        } else {
            queue->remainingTimeMs_152_ = 3000;
        }
        if (queue->messages_0_[0].text_0_[0] != 0) {
#if defined(jpn)
            StartMessage_0204500c(messageWindow, messageText, 0);
#else
            ClearMessageParams_02046380(messageWindow);
            if (queue->messages_0_[0].isWrapNarrow_6f_6_) {
                StartMessage_0204500c(messageWindow, messageText, 0, 0xe3);
            } else {
                StartMessage_0204500c(messageWindow, messageText, 0, 0x100);
            }
#endif
            SetMessageWindowBottomLayout_02042b3c(messageWindow);
            messageWindow->isOpen_998_ = 1;
            messageWindow->hasTextSound_19b2_ = 1;
            queue->isShowing_150_6_ = 1;
            return;
        }
        queue->isShowing_150_6_ = 0;
        queue->remainingTimeMs_152_ = 0;
        queue->messageCount_150_0_ = 0;
        return;
    } else {
        if (queue->isFontRequested_150_7_) {
            CancelFontLoad_02094ab0(fontLoader);
            queue->isFontRequested_150_7_ = 0;
        }
        if (queue->isShowing_150_6_) {
            ResetMessageWindow_02043204(static_cast<char*>(GetMessageWindow_020421a0()));
            queue->isShowing_150_6_ = 0;
        }
    }
    queue->remainingTimeMs_152_ = 0;
    queue->messageCount_150_0_ = 0;
}
