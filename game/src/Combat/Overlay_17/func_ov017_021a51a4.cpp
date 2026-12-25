#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "NitroSDK/OverlayId.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


#if defined(jpn)
enum { Enum_ov017_021a51a4_14032 = 0x34c0, Enum_ov017_021a51a4_14036 = 0x34c4, Enum_ov017_021a51a4_14076 = 0x34ec, Enum_ov017_021a51a4_14080 = 0x34f0, Enum_ov017_021a51a4_14108 = 0x350c, Enum_ov017_021a51a4_14112 = 0x3510, Enum_ov017_021a51a4_15180 = 0x392c, Enum_ov017_021a51a4_15184 = 0x3930, Enum_ov017_021a51a4_15216 = 0x3950, Enum_ov017_021a51a4_15220 = 0x3954, Enum_ov017_021a51a4_16832 = 0x3fa0, Enum_ov017_021a51a4_16836 = 0x3fa4, Enum_ov017_021a51a4_17124 = 0x40c4, Enum_ov017_021a51a4_396 = 0x180 };
#else
enum { Enum_ov017_021a51a4_14032 = 0x36d0, Enum_ov017_021a51a4_14036 = 0x36d4, Enum_ov017_021a51a4_14076 = 0x36fc, Enum_ov017_021a51a4_14080 = 0x3700, Enum_ov017_021a51a4_14108 = 0x371c, Enum_ov017_021a51a4_14112 = 0x3720, Enum_ov017_021a51a4_15180 = 0x3b4c, Enum_ov017_021a51a4_15184 = 0x3b50, Enum_ov017_021a51a4_15216 = 0x3b70, Enum_ov017_021a51a4_15220 = 0x3b74, Enum_ov017_021a51a4_16832 = 0x41c0, Enum_ov017_021a51a4_16836 = 0x41c4, Enum_ov017_021a51a4_17124 = 0x42e4, Enum_ov017_021a51a4_396 = 0x18c };
#endif

struct LocalWireless_0202b2f0;
struct GlobalFlags_02012de8;
struct Struct_0203402c;
struct Struct_02000c9c_8;
struct Struct_ov017_021befe4;
struct SoundEffectManager_02108760;
struct Struct_02018300_3;
struct MenuTask_0206f81c_2;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
struct Struct_020213fc;
struct Struct_02027bac;
struct SafeAllocator;

extern "C" int GetMessageWindow_020421a0();
extern "C" LocalWireless_0202b2f0* func_0202ae18(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" GlobalFlags_02012de8* func_020d6c00();
extern "C" unsigned char* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" int IsQueueEmpty_02046b08(void** queue);
extern "C" int IsControllable_02039820(void* object);
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
extern "C" int func_02046708(GlobalFlags_02012de8* arg0, unsigned int arg1);
extern "C" int IsInPitfall_0203402c(Struct_0203402c* gameObject);
extern "C" int ReadBrightnessRegister_020c39c8(volatile unsigned short* reg);
extern "C" int func_0200fb08(Struct_02000c9c_8* arg0);
extern "C" int IsNotLocalWirelessGuest_0202c508(LocalWireless_0202b2f0* wireless);
extern "C" int IsLocalWirelessGuest_0202c540(LocalWireless_0202b2f0* wireless);
extern "C" void func_ov017_021befe4(Struct_ov017_021befe4* arg0);
extern "C" void AppendToQueue_020469b4(Queue_0201bdac_2* queue, QueueNode_0201bdac* node);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3* object, int standStill);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void ResetFieldMenuTask_ov017_021a5568(void* fieldMenuTask);
extern "C" int IsOnLadder_02039d7c(char* object);
extern "C" void ResetMenuTask_ov017_021b2174(unsigned char* node);
extern "C" void SetMenuTaskFileName_ov017_021b2ba0(MenuTask_0206f81c_2* menuTask, char* fileName);
extern "C" void SetMenuTaskSetupFunction_ov017_021b2bd0(void* menuTask, int setupFunction, int overlayId);
extern "C" void RestartMapDisplay_020dc2d0(int modeOverride);
extern "C" void SetSubScreenFadeInHeld_020213fc(Struct_020213fc* subScreenDisplay, int isHeld);
extern "C" void func_02027bac(Struct_02027bac* arg0, unsigned char arg1);
extern "C" void SetupStorySoFarMenu_ov004_0216ae2c(SafeAllocator* allocator, void* menu);
extern char gSoundEffectManager_02108760;
extern char gStorySoFarMenuFileName_ov017_021d76dc;

struct Struct_ov017_021d6a80 {
    short leftEdges_0_[5];
};

extern Struct_ov017_021d6a80 data_ov017_021d6a80;

struct Struct_ov017_021a51a4 {
    char unknown_0_[0xac];
    short fallSpeed_ac_;
    char unknown_ae_[0xb2 - 0xae];
    short moveSpeed_b2_;
    char unknown_b4_[Enum_ov017_021a51a4_396 - 0xb4];
    int memberFlags_18c_;
};

struct Struct_ov017_021a51a4_2 {
    char unknown_0_[0x24];
    unsigned char isSaved_24_;
    char unknown_25_[0x28 - 0x25];
    int mainCursorIndex_28_;
    int miscCursorIndex_2c_;
};

struct Struct_ov017_021a51a4_3 {
    char unknown_0_[0xc];
    unsigned char zoneType_c_0_ : 4;
};

struct Struct_ov017_021a51a4_4 {
    char unknown_0_[Enum_ov017_021a51a4_14032];
    Struct_020213fc* pSubScreenDisplay_36d0_;
    char unknown_36d4_[Enum_ov017_021a51a4_14076 - Enum_ov017_021a51a4_14036];
    Queue_0201bdac_2* pTaskQueue_36fc_;
    char unknown_3700_[Enum_ov017_021a51a4_14108 - Enum_ov017_021a51a4_14080];
    Struct_ov017_021a51a4_2* pFieldMenuTask_371c_;
    char unknown_3720_[Enum_ov017_021a51a4_15180 - Enum_ov017_021a51a4_14112];
    unsigned char* pMenuTask_3b4c_;
    char unknown_3b50_[Enum_ov017_021a51a4_15216 - Enum_ov017_021a51a4_15184];
    Struct_ov017_021befe4* pStopFollowingTreasureMapTask_3b70_;
    char unknown_3b74_[Enum_ov017_021a51a4_16832 - Enum_ov017_021a51a4_15220];
    int isPutMapAwayButtonActive_41c0_;
    char unknown_41c4_[Enum_ov017_021a51a4_17124 - Enum_ov017_021a51a4_16836];
    unsigned char isFieldMenuRequested_42e4_;
};

// USA: UpdateFieldMenuButtons_ov017_021a51a4
extern "C" ARM void UpdateFieldMenuButtons_ov017_021a51a4(Struct_ov017_021a51a4_4* gameResources) {
    GameState* gameState;
    Struct_ov017_021a51a4* currentLeader;
    unsigned char* menuTask;
    LocalWireless_0202b2f0* wireless;
    GlobalFlags_02012de8* globalFlags;
    unsigned char* zoneEntry;
    int isFieldMenuRequested;
    int touchX;
    int touchY;
    unsigned char* grotto;
    int language;
    Struct_ov017_021a51a4_3* currentMap;
    gameState = GameState::GetInstance();
    currentLeader = (Struct_ov017_021a51a4*)gameState->GetUnknownGameObject();
    GetMessageWindow_020421a0();
    wireless = func_0202ae18();
    currentMap = *(Struct_ov017_021a51a4_3**)((char*)GetZone3D_02012fe4() + 8);
    globalFlags = func_020d6c00();
    zoneEntry = GetZoneEntry_0200fd0c(gameState);
    if (!IsQueueEmpty_02046b08((void**)gameResources->pTaskQueue_36fc_)) {
        return;
    }
    if (!IsControllable_02039820(currentLeader)) {
        return;
    }
    if (IsPerformingGesture_020535c8((signed char*)currentLeader)) {
        return;
    }
    if (currentLeader->memberFlags_18c_ & 1) {
        return;
    }
    if (currentLeader->fallSpeed_ac_ > 0) {
        return;
    }
    if (zoneEntry[2] != 0) {
        return;
    }
    isFieldMenuRequested = 0;
    if (!func_02046708(globalFlags, 0x800)) {
        if ((g_keyManager.TestKeysPressed(0x400) || gameResources->isFieldMenuRequested_42e4_ == 1) && currentLeader->fallSpeed_ac_ == 0) {
            if (!IsInPitfall_0203402c((Struct_0203402c*)currentLeader)) {
                isFieldMenuRequested = 1;
            }
        }
    } else {
        gameResources->isFieldMenuRequested_42e4_ = isFieldMenuRequested;
    }
    touchX = g_touchInput.pressX_;
    touchY = g_touchInput.pressY_;
    if (ReadBrightnessRegister_020c39c8((volatile unsigned short*)0x400006c) != 0) {
        return;
    }
    grotto = (unsigned char*)gameState->GetGrottoStruct();
#if !defined(jpn)
    Struct_ov017_021d6a80 buttonLeftEdges = data_ov017_021d6a80;
    language = func_0200fb08((Struct_02000c9c_8*)GameState::GetInstance());
#endif
    int isPutMapAwayTouched;
    if (g_touchInput.isRepeatValid_ && g_touchInput.currentReading_.isHeld &&
#if defined(jpn)
        0xb0 <= touchX
#else
        buttonLeftEdges.leftEdges_0_[language - 1] <= touchX
#endif
         && touchX <= 0xf8 && touchY >= 0xa2 && touchY <= 0xb2) {
        isPutMapAwayTouched = 1;
    } else {
        isPutMapAwayTouched = 0;
    }
    if (IsNotLocalWirelessGuest_0202c508(wireless) && grotto[0] != 0 && currentMap->zoneType_c_0_ == 0
        && (g_keyManager.TestKeysPressed(0x800) || isPutMapAwayTouched)) {
        func_ov017_021befe4(gameResources->pStopFollowingTreasureMapTask_3b70_);
        AppendToQueue_020469b4(gameResources->pTaskQueue_36fc_, (QueueNode_0201bdac*)gameResources->pStopFollowingTreasureMapTask_3b70_);
        return;
    }
    if (isFieldMenuRequested) {
        DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
        currentLeader->moveSpeed_b2_ = 0;
        gameResources->isFieldMenuRequested_42e4_ = 0;
        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
        ResetFieldMenuTask_ov017_021a5568(gameResources->pFieldMenuTask_371c_);
        Struct_ov017_021a51a4_2* fieldMenuTask = gameResources->pFieldMenuTask_371c_;
        fieldMenuTask->isSaved_24_ = 0;
        fieldMenuTask->mainCursorIndex_28_ = 0;
        fieldMenuTask->miscCursorIndex_2c_ = -1;
        AppendToQueue_020469b4(gameResources->pTaskQueue_36fc_, (QueueNode_0201bdac*)gameResources->pFieldMenuTask_371c_);
        return;
    }
    if (grotto[0] != 0 && IsLocalWirelessGuest_0202c540(wireless) == 0 && currentMap->zoneType_c_0_ == 0) {
        return;
    }
    if (gameResources->isPutMapAwayButtonActive_41c0_ != 0) {
        return;
    }
    if (!g_keyManager.TestKeysPressed(0x800)) {
        return;
    }
    if (gameResources->isFieldMenuRequested_42e4_ != 0 || currentLeader->fallSpeed_ac_ != 0) {
        return;
    }
    if (IsInPitfall_0203402c((Struct_0203402c*)currentLeader)) {
        return;
    }
    if (IsOnLadder_02039d7c((char*)currentLeader)) {
        return;
    }
    DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
    currentLeader->moveSpeed_b2_ = 0;
    menuTask = gameResources->pMenuTask_3b4c_;
    ResetMenuTask_ov017_021b2174(menuTask);
    SetMenuTaskFileName_ov017_021b2ba0((MenuTask_0206f81c_2*)menuTask, &gStorySoFarMenuFileName_ov017_021d76dc);
    SetMenuTaskSetupFunction_ov017_021b2bd0(menuTask, (int)SetupStorySoFarMenu_ov004_0216ae2c, OVERLAY_ID(4));
    AppendToQueue_020469b4(gameResources->pTaskQueue_36fc_, (QueueNode_0201bdac*)menuTask);
    RestartMapDisplay_020dc2d0(3);
    SetSubScreenFadeInHeld_020213fc(gameResources->pSubScreenDisplay_36d0_, 1);
    func_02027bac((Struct_02027bac*)gameResources->pSubScreenDisplay_36d0_, 1);
}
