#include <globaldefs.h>
enum { Enum_ov003_0215de6c_955 = 0x3bb };
enum { Enum_ov003_0215de6c_972 = 0x3cc };

#include "GameState/GameState.h"
#include "Resource/GameStrings.h"
#include "Resource/StringList.h"

struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char* window, int index, unsigned char alignment);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char* window, int index, unsigned char width);
extern "C" int GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(void* window);
extern "C" void func_02046608(int arg0, int arg1, void* arg2, void* arg3, int arg4, int arg5, unsigned char arg6);

// USA: BuildInnGoldText_ov003_0215de6c
extern "C" ARM void BuildInnGoldText_ov003_0215de6c(char* inn, void* buffer) {
    GameState* gameState = GameState::GetInstance();
    int messageWindow = GetMessageWindow_020421a0();
    void* party = GetParty_02010828(gameState);

    unsigned char goldMode = *(unsigned char*)(inn + Enum_ov003_0215de6c_955);
    int gold = *(int*)((char*)party + 0xf6c);
    if (goldMode == 2) {
        gold -= *(int*)(inn + Enum_ov003_0215de6c_972);
    }

    ClearMessageParams_02046380((void*)messageWindow);

    SetMessageNumber_020465c0((struct MessageWindow_020465c0*)messageWindow, 0, gold);
    SetMessageNumberWidth_020465f0((unsigned char*)messageWindow, 0, 7);
    SetMessageNumberAlignment_020465d8((unsigned char*)messageWindow, 0, 1);

    int goldFormat = ((int)GetGameString((eGameString)(0x3f1)));
    func_02046608(messageWindow, 8, (void*)goldFormat, buffer, 0x100, 0, 0);
}
