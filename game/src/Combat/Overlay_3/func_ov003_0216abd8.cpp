#include <globaldefs.h>
#if defined(jpn)
extern "C" void func_020474a8(void*, int, int, char*);
#endif
#include "GameState/GameState.h"
#include "Resource/StringList.h"

extern "C" void* GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(void* window);
struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(struct Struct_02046574_2* window, int index, char* text);
struct Struct_0201099c_3;
extern "C" void func_02046608(void* arg0, int arg1, int arg2, char* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" int AppendText_02042058(char* buffer, const char* text);

struct Struct_ov003_0216abd8 {
    char unknown_0_[0xf68];
    int depositedGold_f68_;
};

struct Struct_ov003_0216abd8_2 {
    char unknown_0_[0x600];
    char formattedText_600_[0x100];
};

struct Struct_ov003_0216abd8_3 {
    char unknown_0_[0x64];
    char stringList_64_[0x18];
    struct Struct_ov003_0216abd8_2* pTextBuffer_7c_;
};

// USA: AppendBankBalanceText_ov003_0216abd8
extern "C" ARM void AppendBankBalanceText_ov003_0216abd8(struct Struct_ov003_0216abd8_3* bank, char* buffer) {
#if defined(jpn)
    const volatile struct Struct_ov003_0216abd8_3* bankView = bank;
#else
    struct Struct_ov003_0216abd8_3* bankView = bank;
#endif
    if (buffer == NULL) {
        return;
    }
    GameState* gameState = GameState::GetInstance();
    void* messageWindow = GetMessageWindow_020421a0();
    struct Struct_ov003_0216abd8* party = (struct Struct_ov003_0216abd8*)GetParty_02010828(gameState);
    struct Struct_ov003_0216abd8_2* textBuffer = bankView->pTextBuffer_7c_;
    ClearMessageParams_02046380(messageWindow);
    if (party->depositedGold_f68_ != 0) {
        SetMessageNumber_020465c0((struct MessageWindow_020465c0*)messageWindow, 0, party->depositedGold_f68_);
        SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 0);
        int balanceFormat = ((int)((StringList*)((struct Struct_0201099c_3*)bankView->stringList_64_))->GetString(0x443));
#if defined(jpn)
        func_020474a8(messageWindow, 0xc, balanceFormat, textBuffer->formattedText_600_);
#else
#if defined(jpn)
        func_020474a8(messageWindow, 0xc, fmt, textBuffer->text);
#else
        func_02046608(messageWindow, 0xc, balanceFormat, textBuffer->formattedText_600_, 0xe3, 0, 1);
#endif
#endif
        AppendText_02042058(buffer, textBuffer->formattedText_600_);
    } else {
        char* protagonistName = (char*)gameState->GetProtagonist()->baseStats_;
        SetMessageString_02046574((struct Struct_02046574_2*)messageWindow, 0, protagonistName);
        int noDepositFormat = ((int)((StringList*)((struct Struct_0201099c_3*)bankView->stringList_64_))->GetString(0x442));
#if defined(jpn)
        func_020474a8(messageWindow, 0xc, noDepositFormat, textBuffer->formattedText_600_);
#else
#if defined(jpn)
        func_020474a8(messageWindow, 0xc, fmt, textBuffer->text);
#else
        func_02046608(messageWindow, 0xc, noDepositFormat, textBuffer->formattedText_600_, 0xe3, 0, 1);
#endif
#endif
        AppendText_02042058(buffer, textBuffer->formattedText_600_);
    }
}
