#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Combat/Main/BattleList.h"
#include "Resource/CharacterCreationUI.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
enum { Enum_ov002_0215bf34_3784 = 0xe20, Enum_ov002_0215bf34_7120 = 0x1a98, Enum_ov002_0215bf34_2400 = 0x800, Enum_ov002_0215bf34_41 = 44 };
#else
enum { Enum_ov002_0215bf34_3784 = 0xec8, Enum_ov002_0215bf34_7120 = 0x1bd0, Enum_ov002_0215bf34_2400 = 0x960, Enum_ov002_0215bf34_41 = 41 };
#endif

namespace {
struct Struct_ov002_0215bf34 {
    unsigned char unknown_0_[Enum_ov002_0215bf34_3784];
    Struct_ov023_021d9c7c windowManager_ec8_;
    unsigned char unknown_f84_[Enum_ov002_0215bf34_7120 - Enum_ov002_0215bf34_3784 - sizeof(Struct_ov023_021d9c7c)];
    char* pTextBuffer_1bd0_;
};

struct Struct_ov002_0215bf34_2 {
    unsigned char unknown_0_[0xf6c];
    int gold_f6c_;
};
}

struct MessageWindow_020465c0;
extern "C" int GetMessageWindow_020421a0();
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char*, int, unsigned char);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char*, int, unsigned char);
extern "C" void SetNextTextWindow_ov002_0215be00(void*, int, short, short);
extern "C" void ClearMessageParams_02046380(void*);
extern "C" void UpdateTextWindowManager_0205d0e0(void*, int);
#if defined(jpn)
extern const char data_ov002_0216d908[];
extern "C" void func_020474a8(void*, unsigned char, const char*, char*);
#else
extern "C" void func_02046608(void*, int, int, int, int, int, unsigned char);
#endif
extern "C" void OpenTextWindow_0205d304(void*, const char*, int, unsigned char, unsigned char, unsigned char, void*
#if !defined(jpn)
                            , unsigned char
#endif
);

// USA: OpenGoldWindow_ov002_0215bf34
// JPN: func_ov002_0215d060
extern "C" ARM void OpenGoldWindow_ov002_0215bf34(char* menuBytes) {
    Struct_ov002_0215bf34* menu = ((Struct_ov002_0215bf34*)(menuBytes));
    SetNextTextWindow_ov002_0215be00(menu, Enum_ov002_0215bf34_41, 0x15, 0x15);

    Struct_ov002_0215bf34_2* party = static_cast<Struct_ov002_0215bf34_2*>(GetParty_02010828(GameState::GetInstance()));
    MessageWindow_020465c0* messageWindow = ((MessageWindow_020465c0*)(GetMessageWindow_020421a0()));
    ClearMessageParams_02046380(messageWindow);
    SetMessageNumber_020465c0(messageWindow, 0, party->gold_f6c_);
    unsigned char* messageWindowBytes = ((unsigned char*)(messageWindow));
    SetMessageNumberAlignment_020465d8(messageWindowBytes, 0, 1);
    SetMessageNumberWidth_020465f0(messageWindowBytes, 0, 7);
    memset(menu->pTextBuffer_1bd0_, 0, Enum_ov002_0215bf34_2400);
#if defined(jpn)
    func_020474a8(messageWindow, 8, data_ov002_0216d908, menu->pTextBuffer_1bd0_);
#else
    int goldFormat = ((int)GetGameString((eGameString)(0x3f1)));
    func_02046608(messageWindow, 8, goldFormat, ((int)(menu->pTextBuffer_1bd0_)), 0x100, 0, 0);
#endif
    OpenTextWindow_0205d304(&menu->windowManager_ec8_, menu->pTextBuffer_1bd0_, 0, 0, 0,
#if defined(jpn)
                 1, 0);
#else
                 0, 0, 0);
#endif
    UpdateTextWindowManager_0205d0e0(&menu->windowManager_ec8_, 4);
}
