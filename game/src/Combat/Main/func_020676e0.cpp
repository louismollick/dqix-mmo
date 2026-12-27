#include "host.h"
#include <globaldefs.h>
#define IS_JPN 0
#include "GameState/GameState.h"
#include "Input/Input.h"

struct Struct_020676e0 {
    char unknown_0_[0x23c];
    int unknown_23c_;
    char unknown_240_[4];
    unsigned char flags_244_;
};
struct Struct_020676e0_2 { char unknown_0_[0xda]; unsigned short displayFlags_da_; };
struct Struct_020676e0_3 { char unknown_0_[(IS_JPN ? 0x5a68 : 0x5cc8)]; unsigned char errorType_5cc8_; };
struct Struct_020676e0_4 {
    char unknown_0_[(IS_JPN ? 0x4c : 0x8c)];
    Struct_020676e0_2* pQuestDisplay_8c_;
    unsigned char choiceList_90_[(IS_JPN ? 0x824 - 0x50 : 0x954 - 0x90)];
    int choice_954_;
    char unknown_958_[(IS_JPN ? 0x85c - 0x828 : 0x98c - 0x958)];
    int choiceKind_98c_;
    char unknown_990_[(IS_JPN ? 0x870 - 0x860 : 0x9a0 - 0x990)];
    int messageState_9a0_;
    char unknown_9a4_[(IS_JPN ? 0x17ea - 0x874 : 0x19ba - 0x9a4)];
    unsigned char hasChoiceList_19ba_;
    char unknown_19bb_[(IS_JPN ? 0x17ff - 0x17eb : 0x19d2 - 0x19bb)];
    unsigned char isLButtonConfirmEnabled_19d2_;
};
typedef void (Struct_020676e0_4::*Type_02000c9c_11)(int);
extern Type_02000c9c_11 data_020f08b8[2];
extern "C" void UpdateChoiceList_0205c904(unsigned char*, int);
extern "C" int IsChoiceListFrameExpanded_0205cde8(unsigned char*);
extern "C" void func_0205cd94(unsigned char*);
extern "C" int GetFollowCamera_020100f8(char*);
extern "C" int GetResources_0200fb8c(int*);
extern "C" int IsCameraTurningEnabled_020a27c4(Struct_020676e0*);
extern "C" int IsInputCooldownOver_ov017_021a4e70(unsigned char*);
extern "C" int GetChoiceListEntryTouchedAgain_0205cecc(void*);
extern "C" int GetChoiceListCursorIndex_0205cb64(void*);

// USA: UpdateMessageWindowChoice_020676e0
extern "C" ARM void UpdateMessageWindowChoice_020676e0(Struct_020676e0_4* window, int numTicks) {
    if (window->messageState_9a0_ != 6) return;
    if (!window->hasChoiceList_19ba_) return;
    UpdateChoiceList_0205c904(window->choiceList_90_, numTicks);
    if (!IsChoiceListFrameExpanded_0205cde8(window->choiceList_90_)) {
        func_0205cd94(window->choiceList_90_);
        return;
    }
    int isTouchAccepted = 1;
    bool isConfirmPressed = g_keyManager.TestKeysPressed(0x401) != 0;
    bool isCancelPressed = g_keyManager.TestKeysPressed(2) != 0;
    GameState* gameState;
    unsigned char* gameResources;
    int choiceKind = window->choiceKind_98c_;
    gameState = GameState::GetInstance();
    Struct_020676e0* camera = (Struct_020676e0*)GetFollowCamera_020100f8((char*)gameState);
    gameResources = (unsigned char*)GetResources_0200fb8c((int*)gameState);
    if (choiceKind != 1 && window->isLButtonConfirmEnabled_19d2_) {
        if (camera) {
            if ((camera->flags_244_ & 2) || !IsCameraTurningEnabled_020a27c4(camera))
                isConfirmPressed |= g_keyManager.TestKeysPressed(0x200);
        } else {
            isConfirmPressed |= g_keyManager.TestKeysPressed(0x200);
        }
    }
    int isInputAlwaysAccepted = 0;
    if (((Struct_020676e0_3*)gameState)->errorType_5cc8_ == 2) isInputAlwaysAccepted = 1;
    if (!isInputAlwaysAccepted && gameResources && !IsInputCooldownOver_ov017_021a4e70(gameResources)) {
        isConfirmPressed = 0;
        isCancelPressed = 0;
        isTouchAccepted = 0;
    }
    if (!isInputAlwaysAccepted && window->pQuestDisplay_8c_ && (window->pQuestDisplay_8c_->displayFlags_da_ & 0x20)) {
        isConfirmPressed = 0;
        isCancelPressed = 0;
        isTouchAccepted = 0;
    }
    int choice = -1;
    if (isTouchAccepted) choice = GetChoiceListEntryTouchedAgain_0205cecc(window->choiceList_90_);
    if (isConfirmPressed) choice = GetChoiceListCursorIndex_0205cb64(window->choiceList_90_);
    else if (isCancelPressed) choice = -2;
    // Share the native cooldown, quest lock and both cancel handlers.
    if (isTouchAccepted && gInput.answerPage == gInput.messagePage &&
        gInput.advanceDialogue >= 3 && gInput.advanceDialogue <= 5) {
        choice = gInput.advanceDialogue == 3 ? -2 : int(gInput.advanceDialogue) - 4;
        gInput.advanceDialogue = 0;
    }
    window->choice_954_ = choice;
    (window->*data_020f08b8[choiceKind])(choice);
}
