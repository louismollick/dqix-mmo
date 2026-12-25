#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_02168b50_2456 = 0x868 };
enum { Enum_ov003_02168b50_228 = 0xe0 };
enum { Enum_ov003_02168b50_1256 = 0x4e4 };
enum { Enum_ov003_02168b50_1260 = 0x4e8 };
enum { Enum_ov003_02168b50_1257 = 0x4e5 };
enum { Enum_ov003_02168b50_1261 = 0x4e9 };
enum { Enum_ov003_02168b50_1444 = 0x5a0 };
enum { Enum_ov003_02168b50_2400 = 0x800 };
#else
enum { Enum_ov003_02168b50_2456 = 0x998 };
enum { Enum_ov003_02168b50_228 = 0xe4 };
enum { Enum_ov003_02168b50_1256 = 0x4e8 };
enum { Enum_ov003_02168b50_1260 = 0x4ec };
enum { Enum_ov003_02168b50_1257 = 0x4e9 };
enum { Enum_ov003_02168b50_1261 = 0x4ed };
enum { Enum_ov003_02168b50_1444 = 0x5a4 };
enum { Enum_ov003_02168b50_2400 = 0x960 };
#endif
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/StringList.h"

struct Struct_ov003_02168b50 {
    char unknown_0_[Enum_ov003_02168b50_2456];
    int isOpen_998_;
    int textSoundType_99c_;
    int messageState_9a0_;
};

struct Struct_ov003_02168b50_2 {
    char unknown_0_[0x10];
    char talkText_10_[0x20];
};

struct Struct_ov003_02168b50_3 {
    char unknown_0_[0xf68];
    int depositedGold_f68_;
};

struct Struct_0201099c_3;
struct Struct_02046574_2;
struct MessageWindow_020465c0;
struct TextWindowManager_0205d81c;

struct Struct_ov003_02168b50_4 {
    char unknown_0_[0x64];
    char stringList_64_[0x7c - 0x64];
    char* pTextBuffer_7c_;
    char unknown_80_[Enum_ov003_02168b50_228 - 0x80];
    char windowManager_e4_[Enum_ov003_02168b50_1256 - Enum_ov003_02168b50_228];
    unsigned char step_4e8_;
    char unknown_4e9_[Enum_ov003_02168b50_1260 - Enum_ov003_02168b50_1257];
    unsigned char state_4ec_;
    char unknown_4ed_[Enum_ov003_02168b50_1444 - Enum_ov003_02168b50_1261];
    unsigned char isFontLoading_5a4_;
};

extern "C" struct Struct_ov003_02168b50* GetMessageWindow_020421a0();
extern "C" struct Struct_ov003_02168b50_2* GetFacilityTags_0206f504();
extern "C" int func_02041fe8(char* arg0, int arg1);
extern "C" int AppendText_02042058(char* buffer, const char* text);
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void SetMessageString_02046574(struct Struct_02046574_2* window, int index, char* text);
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);

#if defined(jpn)
extern "C" void StartMessage_0204500c(void*, char*, int);
#endif
#if !defined(jpn)
extern "C" void StartMessage_0204500c(void* window, char* text, int arg2, int arg3);
#endif
extern "C" void OpenBankGoldWindow_ov003_0216982c(struct Struct_ov003_02168b50_4* bank);
extern "C" void func_ov003_0216997c(struct Struct_ov003_02168b50_4* arg0);
extern "C" void SetTextWindowPalette_0205deb4(struct TextWindowManager_0205d81c* windowManager, int windowId, int palette);

// USA: UpdateBankGreeting_ov003_02168b50
extern "C" ARM void UpdateBankGreeting_ov003_02168b50(struct Struct_ov003_02168b50_4* bank) {
    struct Struct_ov003_02168b50* messageWindow = GetMessageWindow_020421a0();
    struct Struct_0201099c_3* stringList = (struct Struct_0201099c_3*)bank->stringList_64_;
    if (bank->step_4e8_ == 0) {
        memset(bank->pTextBuffer_7c_, 0, Enum_ov003_02168b50_2400);
        struct Struct_ov003_02168b50_2* facilityTags = GetFacilityTags_0206f504();
        if (facilityTags->talkText_10_[0] != 0) {
            func_02041fe8(bank->pTextBuffer_7c_, (int)facilityTags->talkText_10_);
        }
        AppendText_02042058(bank->pTextBuffer_7c_, (const char*)((int)((StringList*)(stringList))->GetString(0x3e8)));
        GameState* gameState = GameState::GetInstance();
        struct Struct_ov003_02168b50_3* party = (struct Struct_ov003_02168b50_3*)GetParty_02010828(gameState);
        ClearMessageParams_02046380(messageWindow);
        SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 0, (char*)gameState->GetProtagonist()->baseStats_);
        if (party->depositedGold_f68_ != 0) {
            SetMessageNumber_020465c0((struct MessageWindow_020465c0*)messageWindow, 0, party->depositedGold_f68_);
            SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 0);
            AppendText_02042058(bank->pTextBuffer_7c_, (const char*)((int)((StringList*)(stringList))->GetString(0x3ea)));
        } else {
            AppendText_02042058(bank->pTextBuffer_7c_, (const char*)((int)((StringList*)(stringList))->GetString(0x3e9)));
        }
        messageWindow->isOpen_998_ = 1;
#if defined(jpn)
        StartMessage_0204500c(messageWindow, bank->pTextBuffer_7c_, 0);
#else
        StartMessage_0204500c(messageWindow, bank->pTextBuffer_7c_, 0, 0xe3);
#endif
        messageWindow->textSoundType_99c_ = 2;
        bank->step_4e8_++;
    } else if (bank->step_4e8_ == 1 && bank->isFontLoading_5a4_ == 0 && messageWindow->messageState_9a0_ == 3) {
        OpenBankGoldWindow_ov003_0216982c(bank);
        func_ov003_0216997c(bank);
        SetTextWindowPalette_0205deb4((struct TextWindowManager_0205d81c*)bank->windowManager_e4_, 0, 0);
        bank->state_4ec_ = 2;
        bank->step_4e8_ = 0;
    }
}
