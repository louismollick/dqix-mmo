#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_0215b478_2400 = 0x800 };
enum { Enum_ov003_0215b478_2 = 4 };
#else
enum { Enum_ov003_0215b478_2400 = 0x960 };
enum { Enum_ov003_0215b478_2 = 2 };
#endif

#if defined(jpn)
extern "C" void AppendFontSizeTag_02041d9c(void*, int);
extern "C" void OpenTextWindow_0205d304(void*, void*, int, int, int, int, int);
extern "C" void AppendXOffsetTag_02041acc(void*, int);
extern char data_ov003_0217e68e[], data_ov003_0217e696[];
#endif
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/GameStrings.h"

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

// USA: OpenChurchGoldWindow_ov003_0215b478
extern "C" ARM void OpenChurchGoldWindow_ov003_0215b478(unsigned char* church) {
    GameState* gameState = GameState::GetInstance();
    int messageWindow = GetMessageWindow_020421a0();

    SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(church + 0xf4), 0, 2);

    *(short*)(church + 0x100 + 0x94) = 0xb;
    *(short*)(church + 0x100 + 0x96) = 2;
    *(short*)(church + 0x100 + 0x98) = 0x14;
    *(short*)(church + 0x100 + 0x9a) = 0;
    *(short*)(church + 0x100 + 0x9c) = 0x10;
    *(short*)(church + 0x100 + 0x9e) = Enum_ov003_0215b478_2;
    *(short*)(church + 0x100 + 0xa0) = 0xa;
    *(short*)(church + 0x100 + 0xa2) = 0xe;
    church[0x1a5] = 0;
    church[0x1a9] = 1;

    memset(*(void**)(church + 0x7c), 0, Enum_ov003_0215b478_2400);

#if defined(jpn)
    AppendFontSizeTag_02041d9c(*(void**)(church + 0x7c), 8);
    AppendText_02042058(*(char**)(church + 0x7c), data_ov003_0217e68e);
    AppendXOffsetTag_02041acc(*(void**)(church + 0x7c), 2);
    AppendText_02042058(*(char**)(church + 0x7c), data_ov003_0217e696);
#else
    int goldText = ((int)GetGameString((eGameString)(0x3f1)));
    AppendText_02042058((char*)*(void**)(church + 0x7c), (const char*)goldText);
#endif

    ClearMessageParams_02046380((void*)messageWindow);

    void* party = GetParty_02010828(gameState);
    int gold = *(int*)((char*)party + 0xf6c);
    SetMessageNumber_020465c0((struct MessageWindow_020465c0*)messageWindow, 0, gold);
    SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 7);
    SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 0, 1);

#if defined(jpn)
    OpenTextWindow_0205d304(church + 0xf4, *(void**)(church + 0x7c), 0, 0, 0, 1, 0);
#else
    OpenTextWindow_0205d304(church + 0xf4, *(void**)(church + 0x7c), 0, 0, 0, 1, 0, 0);
#endif
}
