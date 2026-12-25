#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "Resource/MessageSystem.h"
#include "std_library_functions.h"
#include "Resource/GameResources.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_ov017_021be0c4 { unsigned char unknown_0_, isFinished_1_; char unknown_2_[6]; int step_8_, elapsedTicks_c_; };
struct Struct_02046574_2 {
#if defined(jpn)
    char unknown_0_[0x28];
#else
    char unknown1_0_[0x5c];
#endif
    char* unknown_5c_;
#if defined(jpn)
    char unknown_2c_[0x868 - 0x2c];
#else
    char unknown_60_[0x938];
#endif
    int unknown_998_;
    char unknown_99c_[4];
    int unknown_9a0_;
#if defined(jpn)
    char unknown_874_[0x17de - 0x874];
#else
    char unknown_9a4_[0x100a];
#endif
    unsigned char unknown_19ae_;
    char unknown_19af_[3];
    unsigned char unknown_19b2_;
};
struct Struct_ov017_021be0c4_2 {
#if defined(jpn)
    char unknown_0_[0x26a4];
#else
    char unknown1_0_[0x2664];
#endif
    char grottoEntrance_2664_[4];
};
struct Struct_02018300_3;
extern "C" Struct_ov017_021be0c4_2* GetZone3D_02012fe4();
extern "C" int* func_0202ae18();
extern "C" Struct_02046574_2* GetMessageWindow_020421a0();
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" void LoadExtraSoundSet_0205ebc0(void*, int, int);
extern "C" void PlayExtraSoundEffect_0205ebfc(void*, int, int);
extern "C" void UnloadExtraSoundSet_0205ebec(void*);
extern char gSoundEffectManager_02108760[];
extern "C" int ShowGrottoEntrance_0208f748(void*, int*);
extern "C" void __clear(void*, unsigned int);
extern "C" void func_020426bc(BaseCombatStats*, char*, int);
extern "C" void VectorizedInvertedMemcpy(const void*, void*, unsigned int);
extern "C" void func_02011744(GameState*);
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
#if defined(jpn)
extern char data_ov017_021d8658[];
#endif
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" int IsNotLocalWirelessGuest_0202c508(int*);
extern "C" void SendGrottoInfo_ov017_021cf730(int, int);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" void SendNotice_ov017_021d1810(int, int, signed char);
extern "C" void func_02011408(void*);
extern "C" void func_ov017_021d3ec8();
extern "C" void ResetMessageWindow_02043204(char*);
extern "C" void EnablePlayerControl_020397c0(void*);

// USA: UpdateGrottoDiscoveryTask_ov017_021be0c4
// JPN: func_ov017_021be6bc
extern "C" ARM void UpdateGrottoDiscoveryTask_ov017_021be0c4(Struct_ov017_021be0c4* task) {
    GameState* gameState = GameState::GetInstance();
    func_0202ae18();
    GameResources* gameResources = GetGameResources();
    Struct_02046574_2* messageWindow = GetMessageWindow_020421a0();
    GetZone3D_02012fe4();
    GrottoStruct* grotto = gameState->GetGrottoStruct();
    if (task->step_8_ == 0) {
        DisablePlayerControl_020397cc((Struct_02018300_3*)gameState->GetUnknownGameObject(), 1);
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        RequestSingleFontLoad_02094b30(fontLoader, 0x203, 0);
        if (UpdateFontLoad_02094b4c(fontLoader)) task->step_8_ = 1;
    } else if (task->step_8_ == 1) {
        SetMainBrightness(gameResources, 0x10, 0xf);
        LoadExtraSoundSet_0205ebc0(gSoundEffectManager_02108760, 0x83, 0x83);
        PlayExtraSoundEffect_0205ebfc(gSoundEffectManager_02108760, 0, 0);
        task->step_8_ = 2;
    } else if (task->step_8_ == 2) {
        if (!IsMainBrightnessTransitionActive(gameResources)) {
            if (ShowGrottoEntrance_0208f748(GetZone3D_02012fe4()->grottoEntrance_2664_, &grotto->entranceX)) {
                grotto->activeMapData.SetDiscoveryState(DiscoveryState_Discovered);
                if (grotto->activeMapData.DiscoveredBy[0] == 0) {
#if defined(jpn)
                    VectorizedInvertedMemcpy(gameState->GetProtagonist()->baseStats_, grotto->activeMapData.DiscoveredBy, 10);
#else
                    char discovererName[10];
                    __clear(discovererName, 10);
                    func_020426bc(gameState->GetProtagonist()->baseStats_, discovererName, 1);
                    VectorizedInvertedMemcpy(discovererName, grotto->activeMapData.DiscoveredBy, 10);
#endif
                }
                func_02011744(gameState);
                task->step_8_ = 3;
            } else task->step_8_ = 5;
        }
    } else if (task->step_8_ == 3) {
        SetMainBrightness(gameResources, 0, 0xf);
        task->elapsedTicks_c_ = 0;
        task->step_8_ = 4;
    } else if (task->step_8_ == 4) {
        task->elapsedTicks_c_ += gameState->GetTickCount();
        if (!IsMainBrightnessTransitionActive(gameResources) && task->elapsedTicks_c_ > 30) {
            char* text = messageWindow->unknown_5c_;
#if defined(jpn)
            sprintf(text, data_ov017_021d8658, gameState->GetUnknownGameObject()->baseStats_->unk);
            StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, text, 0);
#else
            sprintf(text, GetGameString((eGameString)(0x3f)));
            SetMessageString_02046574(messageWindow, 0, (char*)gameState->GetUnknownGameObject()->baseStats_);
            StartMessage_0204500c((MessageWindow_02021b84*)messageWindow, text, 0, 0xe3);
#endif
            messageWindow->unknown_19b2_ = 0;
            messageWindow->unknown_998_ = 1;
            int* wireless = func_0202ae18();
            if (IsLocalWirelessOn_0202b7d8(wireless) && IsNotLocalWirelessGuest_0202c508(wireless)) {
                SendGrottoInfo_ov017_021cf730(-1, 0);
                SendNotice_ov017_021d1810(0x2713, -1, GetProtagonistObjectIndex_020100a8(gameState));
            }
            func_02011408(gameState);
            func_ov017_021d3ec8();
            task->step_8_ = 5;
        }
    } else if (task->step_8_ == 5) {
        messageWindow->unknown_19ae_ = 0;
        if (!messageWindow->unknown_9a0_) {
            ResetMessageWindow_02043204((char*)messageWindow);
            EnablePlayerControl_020397c0(gameState->GetUnknownGameObject());
            FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
            ClearLoadedFontSet_02094b38(fontLoader, 0x203);
            CancelFontLoad_02094ab0(fontLoader);
            UnloadExtraSoundSet_0205ebec(gSoundEffectManager_02108760);
            task->isFinished_1_ = 1;
        }
    }
}
