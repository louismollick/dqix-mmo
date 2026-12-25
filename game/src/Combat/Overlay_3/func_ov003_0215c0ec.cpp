#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_0215c0ec_2400=0x800 };
extern "C" void AppendFontSizeTag_02041d9c(char*, int);
extern "C" void AppendXOffsetTag_02041acc(char*, int);
extern char data_ov003_0217e68e[];
extern char data_ov003_0217e696[];
#else
enum { Enum_ov003_0215c0ec_2400=0x960 };
#endif
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Input/Input.h"
#include "Resource/GameStrings.h"

struct Struct_ov003_0215c0ec {
    int unknown_0_;
    char unknown_4_[0x30 - 0x4];
    int touchedIndex_30_;
};

struct Struct_ov003_0215c0ec_2 {
    char unknown_0_[0xf6c];
    int gold_f6c_;
};

struct Struct_ov003_0215c0ec_3 {
    char unknown_0_[0x7c];
    char* pTextBuffer_7c_;
    char unknown_80_[0xf4 - 0x80];
    char windowManager_f4_[0x1a4 - 0xf4];
    unsigned char cursorWindowId_1a4_;
    char unknown_1a5_[0x582 - 0x1a5];
    unsigned char cursorChange_582_;
    unsigned char isGoldTextStale_583_;
};

struct TextWindowManager_0205d5d0;
struct MessageWindow_020465c0;

extern "C" void BuildChurchServiceMenuText_ov003_0215b6f0(struct Struct_ov003_0215c0ec_3* church, char* buffer, int hasFrame);
extern "C" void BuildChurchMemberListText_ov003_0215b964(struct Struct_ov003_0215c0ec_3* church, char* buffer, int hasFrame);
extern "C" void func_ov003_0215be70(struct Struct_ov003_0215c0ec_3* arg0, char* arg1, int arg2);
extern "C" int GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char* window, int index, unsigned char alignment);

// USA: RefreshChurchWindows_ov003_0215c0ec
extern "C" ARM void RefreshChurchWindows_ov003_0215c0ec(struct Struct_ov003_0215c0ec_3* church) {
    if (church->cursorChange_582_ != 0) {
        int hasFrame = 0;
        if (church->cursorChange_582_ == 2 && g_touchInput.isRepeatValid_ != 0 && g_touchInput.currentReading_.isHeld != 0) {
            struct Struct_ov003_0215c0ec* touchCursor = (struct Struct_ov003_0215c0ec*)((char*)church->windowManager_f4_ + 4);
            if (!hasFrame && touchCursor->touchedIndex_30_ < 0) {
                return;
            }
            hasFrame = 1;
        }
        memset(church->pTextBuffer_7c_, 0, Enum_ov003_0215c0ec_2400);
        unsigned char cursorWindowId = church->cursorWindowId_1a4_;
        switch (cursorWindowId) {
        case 1:
            BuildChurchServiceMenuText_ov003_0215b6f0(church, church->pTextBuffer_7c_, hasFrame);
            break;
        case 2:
            BuildChurchMemberListText_ov003_0215b964(church, church->pTextBuffer_7c_, hasFrame);
            break;
        case 3:
            func_ov003_0215be70(church, church->pTextBuffer_7c_, hasFrame);
            break;
        }
#if defined(jpn)
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)church->windowManager_f4_, cursorWindowId, (int)church->pTextBuffer_7c_, 1);
#else
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)church->windowManager_f4_, cursorWindowId, (int)church->pTextBuffer_7c_, 1, 0);
#endif
    }
    if (church->isGoldTextStale_583_ != 0) {
        GameState* gameState = GameState::GetInstance();
        int messageWindow = GetMessageWindow_020421a0();
        memset(church->pTextBuffer_7c_, 0, Enum_ov003_0215c0ec_2400);
#if defined(jpn)
        AppendFontSizeTag_02041d9c(church->pTextBuffer_7c_, 8);
        AppendText_02042058(church->pTextBuffer_7c_, data_ov003_0217e68e);
        AppendXOffsetTag_02041acc(church->pTextBuffer_7c_, 2);
        AppendText_02042058(church->pTextBuffer_7c_, data_ov003_0217e696);
#else
        AppendText_02042058(church->pTextBuffer_7c_, (const char*)((int)GetGameString((eGameString)(0x3f1))));
#endif
        ClearMessageParams_02046380((void*)messageWindow);
        SetMessageNumber_020465c0((struct MessageWindow_020465c0*)messageWindow, 0,
                          ((struct Struct_ov003_0215c0ec_2*)GetParty_02010828(gameState))->gold_f6c_);
        SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 7);
        SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 0, 1);
#if defined(jpn)
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)church->windowManager_f4_, 0, (int)church->pTextBuffer_7c_, 1);
#else
        SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)church->windowManager_f4_, 0, (int)church->pTextBuffer_7c_, 1, 0);
#endif
        church->isGoldTextStale_583_ = 0;
    }
}
