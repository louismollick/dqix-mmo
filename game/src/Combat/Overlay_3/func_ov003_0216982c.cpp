#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_0216982c_2400 = 0x800 };
enum { Enum_ov003_0216982c_2 = 4 };
enum { Enum_ov003_0216982c_228 = 0xe0 };
enum { Enum_ov003_0216982c_132 = 0x80 };
enum { Enum_ov003_0216982c_134 = 0x82 };
enum { Enum_ov003_0216982c_136 = 0x84 };
enum { Enum_ov003_0216982c_138 = 0x86 };
enum { Enum_ov003_0216982c_140 = 0x88 };
enum { Enum_ov003_0216982c_142 = 0x8a };
enum { Enum_ov003_0216982c_144 = 0x8c };
enum { Enum_ov003_0216982c_146 = 0x8e };
enum { Enum_ov003_0216982c_405 = 0x191 };
enum { Enum_ov003_0216982c_409 = 0x195 };
#else
enum { Enum_ov003_0216982c_2400 = 0x960 };
enum { Enum_ov003_0216982c_2 = 2 };
enum { Enum_ov003_0216982c_228 = 0xe4 };
enum { Enum_ov003_0216982c_132 = 0x84 };
enum { Enum_ov003_0216982c_134 = 0x86 };
enum { Enum_ov003_0216982c_136 = 0x88 };
enum { Enum_ov003_0216982c_138 = 0x8a };
enum { Enum_ov003_0216982c_140 = 0x8c };
enum { Enum_ov003_0216982c_142 = 0x8e };
enum { Enum_ov003_0216982c_144 = 0x90 };
enum { Enum_ov003_0216982c_146 = 0x92 };
enum { Enum_ov003_0216982c_405 = 0x195 };
enum { Enum_ov003_0216982c_409 = 0x199 };
#endif

#if defined(jpn)
extern "C" void AppendFontSizeTag_02041d9c(void*, int);
extern "C" void OpenTextWindow_0205d304(void*, void*, int, int, int, int, int);
struct Struct_0201099c_3;
#endif
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/GameStrings.h"
#include "Resource/StringList.h"

struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);

extern "C" int GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" int AppendText_02042058(char* buffer, const char* text);

struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char* window, int index, unsigned char alignment);

#if !defined(jpn)
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

// USA: OpenBankGoldWindow_ov003_0216982c
extern "C" ARM void OpenBankGoldWindow_ov003_0216982c(unsigned char* bank) {
    GameState* gameState = GameState::GetInstance();
    int messageWindow = GetMessageWindow_020421a0();
    void* party = GetParty_02010828(gameState);

    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(bank + Enum_ov003_0216982c_228), 0, 2);

    *(short*)(bank + 0x100 + Enum_ov003_0216982c_132) = 0xb;
    *(short*)(bank + 0x100 + Enum_ov003_0216982c_134) = 2;
    *(short*)(bank + 0x100 + Enum_ov003_0216982c_136) = 0x14;
    *(short*)(bank + 0x100 + Enum_ov003_0216982c_138) = 0;
    *(short*)(bank + 0x100 + Enum_ov003_0216982c_140) = 0x10;
    *(short*)(bank + 0x100 + Enum_ov003_0216982c_142) = Enum_ov003_0216982c_2;
    *(short*)(bank + 0x100 + Enum_ov003_0216982c_144) = 0xa;
    *(short*)(bank + 0x100 + Enum_ov003_0216982c_146) = 0xe;
    bank[Enum_ov003_0216982c_405] = 0;
    bank[Enum_ov003_0216982c_409] = 1;

    memset(*(void**)(bank + 0x7c), 0, Enum_ov003_0216982c_2400);

#if defined(jpn)
    AppendFontSizeTag_02041d9c(*(void**)(bank + 0x7c), 8);
    int bankGoldText = ((int)((StringList*)((Struct_0201099c_3*)(bank + 0x64)))->GetString(0x65));
    AppendText_02042058((char*)*(void**)(bank + 0x7c), (const char*)bankGoldText);
#else
    int goldText = ((int)GetGameString((eGameString)(0x3f1)));
    AppendText_02042058((char*)*(void**)(bank + 0x7c), (const char*)goldText);
#endif

    ClearMessageParams_02046380((void*)messageWindow);

    int gold = *(int*)((char*)party + 0xf6c);
    SetMessageNumber_020465c0((struct MessageWindow_020465c0*)messageWindow, 0, gold);
    SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 7);
    SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 0, 1);

#if defined(jpn)
    OpenTextWindow_0205d304(bank + Enum_ov003_0216982c_228, *(void**)(bank + 0x7c), 0, 0, 0, 1, 0);
#else
    OpenTextWindow_0205d304(bank + Enum_ov003_0216982c_228, *(void**)(bank + 0x7c), 0, 0, 0, 1, 0, 0);
#endif
}
