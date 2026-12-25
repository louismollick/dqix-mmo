#include <globaldefs.h>
#if defined(jpn)
enum { Enum_ov003_0215b1dc_2456 = 0x868 };
enum { Enum_ov003_0215b1dc_2460 = 0x86c };
enum { Enum_ov003_0215b1dc_2464 = 0x870 };
enum { Enum_ov003_0215b1dc_2468 = 0x874 };
enum { Enum_ov003_0215b1dc_6574 = 0x17de };
#else
enum { Enum_ov003_0215b1dc_2456 = 0x998 };
enum { Enum_ov003_0215b1dc_2460 = 0x99c };
enum { Enum_ov003_0215b1dc_2464 = 0x9a0 };
enum { Enum_ov003_0215b1dc_2468 = 0x9a4 };
enum { Enum_ov003_0215b1dc_6574 = 0x19ae };
#endif
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov003_021594c4_2 {
    char unknown_0_[0x64];
    char stringList_64_[0x580 - 0x64];
    unsigned char step_580_;
};

struct Struct_ov003_0215af9c {
    char unknown_0_[Enum_ov003_0215b1dc_2456];
    int isOpen_998_;
    char unknown_99c_[Enum_ov003_0215b1dc_2464 - Enum_ov003_0215b1dc_2460];
    int messageState_9a0_;
    char unknown_9a4_[Enum_ov003_0215b1dc_6574 - Enum_ov003_0215b1dc_2468];
    unsigned char nextPageMarkerCounter_19ae_;
};

extern "C" Struct_ov003_0215af9c* GetMessageWindow_020421a0(void);
extern "C" GameResources* GetResources_0200fb8c(int*);
struct MusicManager_02109bf4_4;
extern "C" void StopMusic_0209c678(MusicManager_02109bf4_4*, int);
void SetBrightness(GameResources*, int, int);
int IsBrightnessTransitionActive(GameResources*);
int IsMainBrightnessTransitionActive(GameResources*);
void SetMainBrightness(GameResources*, int, int);
extern "C" void CloseMessageWindow_02043124(Struct_ov003_0215af9c*);
extern "C" void ResetMessageWindow_02043204(char*);
extern "C" void func_ov003_0215c270(Struct_ov003_021594c4_2*, unsigned int, unsigned int);
struct Struct_0201099c_3;
extern "C" void StartChurchMessage_ov003_02159250(Struct_ov003_021594c4_2*, void*);
extern "C" int* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" void EndLocalWirelessSession_ov017_021c37a4(void);

extern unsigned char gMusicManager_02109bf4;

// USA: UpdateChurchPowerOffMessage_ov003_0215b1dc
extern "C" ARM void UpdateChurchPowerOffMessage_ov003_0215b1dc(Struct_ov003_021594c4_2* church) {
    Struct_ov003_0215af9c* messageWindow = GetMessageWindow_020421a0();
    GameResources* gameResources = GetResources_0200fb8c((int*)GameState::GetInstance());

    if (messageWindow->messageState_9a0_ == 3) {
        messageWindow->nextPageMarkerCounter_19ae_ = 0;
    }

    unsigned char step = church->step_580_;

    if (step == 0) {
        if (messageWindow->messageState_9a0_ != 3) return;
        StopMusic_0209c678((MusicManager_02109bf4_4*)&gMusicManager_02109bf4, 0xb4);
        SetBrightness(gameResources, -16, 0xb4);
        church->step_580_++;
    }

    if (step == 1) {
        if (IsBrightnessTransitionActive(gameResources)) return;
        CloseMessageWindow_02043124(messageWindow);
        ResetMessageWindow_02043204((char*)messageWindow);
        SetMainBrightness(gameResources, 0, 0x3c);
        church->step_580_++;
    }

    if (step == 2) {
        func_ov003_0215c270(church, 0, 0x1f);
        if (IsMainBrightnessTransitionActive(gameResources)) return;
        if (BackgroundLoader::GetInstance()->GetNumQueuedTasks() > 0) return;
        messageWindow->isOpen_998_ = 1;
        StartChurchMessage_ov003_02159250(church, ((void*)((StringList*)((Struct_0201099c_3*)church->stringList_64_))->GetString(0x6e)));
        if (IsLocalWirelessOn_0202b7d8(func_0202ae18())) {
            EndLocalWirelessSession_ov017_021c37a4();
        }
        church->step_580_++;
    }

    if (step == 3) {
        func_ov003_0215c270(church, 0, 0x1f);
    }
}
