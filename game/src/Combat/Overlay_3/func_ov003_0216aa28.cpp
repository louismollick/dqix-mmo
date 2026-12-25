#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"
#include "Input/Input.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define MENU_SHIFT 4
#define TEXT_BYTES 0x800
extern "C" void AppendFontSizeTag_02041d9c(char*, int);
#else
#define MENU_SHIFT 0
#define TEXT_BYTES 0x960
#endif
struct Struct_ov003_0216aa28 {
    char unknown_0_[0x30];
    int touchedIndex_30_;
    char unknown_34_[0x50 - 0x34];
};

struct Struct_02000c9c_86 {
    int unknown_0_;
    struct Struct_ov003_0216aa28 unknown_4_[2];
};

struct Struct_0201099c_3;
struct TextWindowManager_0205d5d0;

struct Struct_ov003_0216aa28_2 {
    char unknown_0_[0x64];
    char stringList_64_[0x7c - 0x64];
    char* pTextBuffer_7c_;
    char unknown_80_[0xe4 - MENU_SHIFT - 0x80];
    struct Struct_02000c9c_86 windowManager_e4_;
    char unknown_188_[0x194 - 0x188];
    unsigned char cursorWindowId_194_;
    char unknown_195_[0x4ea - 0x195];
    unsigned char cursorChange_4ea_;
    unsigned char isGoldTextStale_4eb_;
    char unknown_4ec_[0x56c - 0x4ec];
    int arrowTouchedIndex_56c_;
};

struct Struct_ov003_0216aa28_3 {
    char unknown_0_[0xf6c];
    int gold_f6c_;
};

struct MessageWindow_020465c0;

extern "C" int AppendText_02042058(char* buffer, const char* text);
#if defined(jpn)
#define APPLY_MENU(a,b,c,d,e) SetTextWindowText_0205d5d0(a,b,c,d)
#else
#define APPLY_MENU(a,b,c,d,e) SetTextWindowText_0205d5d0(a,b,c,d,e)
#endif
extern "C" void BuildBankMenuText_ov003_02169a84(struct Struct_ov003_0216aa28_2* bank, char* buffer, int hasFrame);
extern "C" void BuildBankAmountText_ov003_02169d10(struct Struct_ov003_0216aa28_2* bank, char* buffer, int hasFrame);
extern "C" struct MessageWindow_020465c0* GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(struct MessageWindow_020465c0* window);
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char* window, int index, unsigned char alignment);

static inline struct Struct_ov003_0216aa28* inline_ov003_02169594(void* arg0) { SDK_NULL_ASSERT(arg0); return ((struct Struct_02000c9c_86*)arg0)->unknown_4_; }

// USA: RefreshBankWindows_ov003_0216aa28
extern "C" ARM void RefreshBankWindows_ov003_0216aa28(struct Struct_ov003_0216aa28_2* bank) {
    unsigned char cursorChange = bank->cursorChange_4ea_;
    if (cursorChange != 0) {
        int hasFrame = 0;
        if (cursorChange == 2) {
            if (g_touchInput.isRepeatValid_ != 0 && g_touchInput.currentReading_.isHeld != 0) {
                if (inline_ov003_02169594(&bank->windowManager_e4_)->touchedIndex_30_ >= 0) {
                    hasFrame = 1;
                } else if (bank->arrowTouchedIndex_56c_ >= 0) {
                    hasFrame = 1;
                } else {
                    return;
                }
            }
        } else if (cursorChange == 4) {
            hasFrame = 1;
        }
        memset(bank->pTextBuffer_7c_, 0, TEXT_BYTES);
        unsigned char cursorWindowId = bank->cursorWindowId_194_;
        switch (cursorWindowId) {
        case 1:
            BuildBankMenuText_ov003_02169a84(bank, bank->pTextBuffer_7c_, hasFrame);
            break;
        case 2:
            BuildBankAmountText_ov003_02169d10(bank, bank->pTextBuffer_7c_, hasFrame);
            break;
        }
#if defined(jpn)
        APPLY_MENU((struct TextWindowManager_0205d5d0*)&bank->windowManager_e4_, cursorWindowId, (int)bank->pTextBuffer_7c_, 1, 0);
#else
        if (cursorWindowId == 2) {
            APPLY_MENU((struct TextWindowManager_0205d5d0*)&bank->windowManager_e4_, cursorWindowId, (int)bank->pTextBuffer_7c_, 0, 1);
        } else {
            APPLY_MENU((struct TextWindowManager_0205d5d0*)&bank->windowManager_e4_, cursorWindowId, (int)bank->pTextBuffer_7c_, 1, 0);
        }
#endif
    }
    if (bank->isGoldTextStale_4eb_ == 0) {
        return;
    }
    GameState* gameState = GameState::GetInstance();
    struct MessageWindow_020465c0* messageWindow = GetMessageWindow_020421a0();
    struct Struct_ov003_0216aa28_3* party = (struct Struct_ov003_0216aa28_3*)GetParty_02010828(gameState);
    memset(bank->pTextBuffer_7c_, 0, TEXT_BYTES);
#if defined(jpn)
    AppendFontSizeTag_02041d9c(bank->pTextBuffer_7c_, 8);
#endif
    AppendText_02042058(bank->pTextBuffer_7c_, ((StringList*)((struct Struct_0201099c_3*)bank->stringList_64_))->GetString(0x65));
    ClearMessageParams_02046380(messageWindow);
    SetMessageNumber_020465c0(messageWindow, 0, party->gold_f6c_);
    SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 7);
    SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 0, 1);
    APPLY_MENU((struct TextWindowManager_0205d5d0*)&bank->windowManager_e4_, 0, (int)bank->pTextBuffer_7c_, 1, 0);
    bank->isGoldTextStale_4eb_ = 0;
}
