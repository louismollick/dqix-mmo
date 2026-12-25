#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_0215af9c_2456 = 0x868 };
#else
enum { Enum_ov003_0215af9c_2456 = 0x998 };
#endif
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "Resource/StringList.h"

struct Struct_ov003_021594c4_2 {
    char unknown_0_[0x64];
    char stringList_64_[0x580 - 0x64];
    unsigned char step_580_;
    char unknown_581_[0x587 - 0x581];
    unsigned char visitType_587_;
    unsigned char state_588_;
    char unknown_589_[0x59d - 0x589];
    unsigned char isFontLoading_59d_;
};

struct Struct_ov003_0215af9c {
    char unknown_0_[Enum_ov003_0215af9c_2456];
    int isOpen_998_;
};

extern "C" Struct_ov003_0215af9c* GetMessageWindow_020421a0(void);
int IsBrightnessTransitionActive(GameResources*);
void SetMainBrightness(GameResources*, int, int);
extern "C" int GetOwnPartyLeaderObjectIndex_020100b0(GameState*);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState*, int);
extern "C" void ClearMessageParams_02046380(Struct_ov003_0215af9c*);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
struct Struct_0201099c_3;
extern "C" void StartChurchMessage_ov003_02159250(Struct_ov003_021594c4_2*, void*);

// USA: UpdateChurchBlessing_ov003_0215af9c
extern "C" ARM void UpdateChurchBlessing_ov003_0215af9c(Struct_ov003_021594c4_2* church) {
    GameResources* gameResources = GetGameResources();
    Struct_ov003_0215af9c* messageWindow = GetMessageWindow_020421a0();
    unsigned char step = church->step_580_;

    if (step == 0) {
        if (!IsBrightnessTransitionActive(gameResources) &&
            GetBrightness((GameResources*)gameResources, false) &&
            GetBrightness((GameResources*)gameResources, true)) {
            SetMainBrightness(gameResources, 0, 0xf);
        }
        church->step_580_++;
    }

    if (step == 1) {
        if (church->isFontLoading_59d_ != 0) return;
        if (IsBrightnessTransitionActive(gameResources)) return;
        if (GetBrightness((GameResources*)gameResources, false)) return;

        if (church->visitType_587_ == 1) {
            GameState* gameState = GameState::GetInstance();
            GameObject* leader = GetPartyMemberBaseByIndex_0200ff1c(gameState, GetOwnPartyLeaderObjectIndex_020100b0(gameState));
            ClearMessageParams_02046380(messageWindow);
            SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, (char*)leader->baseStats_);
        }
        messageWindow->isOpen_998_ = 1;
        StartChurchMessage_ov003_02159250(church, ((void*)((StringList*)((Struct_0201099c_3*)church->stringList_64_))->GetString((short)(church->visitType_587_ + 0x438))));
        church->step_580_++;
    }

    if (step == 2 && messageWindow->isOpen_998_ == 0) {
        church->state_588_ = 0xb;
        church->step_580_ = 0;
    }
}
