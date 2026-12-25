#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Input/Input.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_ov012_02185cf8 func_ov012_0218634c
#define data_ov012_0218b188 data_ov012_0218bea8
#endif

struct Struct_ov012_02184acc_2
{
#if defined(jpn)
    char unknown_0_[0x868];
#else
    char unknown1_0_[0x998];
#endif
    int isOpen_998_;
};

struct Struct_ov012_02184acc_3
{
    unsigned int unknown_0_0_ : 12;
    unsigned int unknown_1_4_ : 4;
    unsigned int unknown_2_0_ : 5;
    unsigned int unknown_2_5_ : 4;
    unsigned int gender_3_1_ : 1;
    unsigned int unknown_3_2_ : 1;
    unsigned int unknown_3_3_ : 1;
    unsigned int unknown_3_4_ : 1;
    unsigned int unknown_3_5_ : 1;
    unsigned int unknown_3_6_ : 1;
    unsigned int unknown_3_7_ : 1;
};

struct Struct_01ff91ac_12
{
    char unknown_0_[0x5400];
    Struct_ov012_02184acc_3 unknown_5400_;
};

struct Struct_01ff91ac_13
{
    char unknown_0_[0x29c];
    Struct_01ff91ac_12 unknown_29c_;
};

struct Struct_ov012_02184acc
{
#if defined(jpn)
    char unknown_0_[0x90];
    char windowManager_ac_[0xd0c - 0x90];
    char playerInfoPanel_d28_[0x608];
    char unknown_1314_[0x1340 - 0x1314];
    unsigned char step_1370_;
    unsigned char activeWindowId_1371_;
    char unknown_1342_[0x1350 - 0x1342];
    int loadTaskIds_1380_[4];
    int cursorChange_1398_;
    int isClosed_139c_;
    unsigned char isCursorShown_13a0_;
    char unknown_1369_[3];
    int ticks_13a4_;
    char unknown_1370_[0x1428 - 0x1370];
    char* pInputText_13d0_;
    unsigned int cursorIndex_13d4_;
    char unknown_1430_[0x144c - 0x1430];
    unsigned int unknown_144c_;
    char unknown_1450_[0x14d8 - 0x1450];
    unsigned char bannedWordChecker_1480_[0x20];
    unsigned char isReturningToField_14bc_;
#else
    char unknown1_0_[0xac];
    char windowManager_ac_[0xd28 - 0xac];
    char playerInfoPanel_d28_[0x60c];
    unsigned char isSecondPageIconShown_1334_;
    char unknown_1335_[0x1370 - 0x1335];
    unsigned char step_1370_;
    unsigned char activeWindowId_1371_;
    char unknown_1372_[0x1380 - 0x1372];
    int loadTaskIds_1380_[6];
    int cursorChange_1398_;
    int isClosed_139c_;
    unsigned char isCursorShown_13a0_;
    char unknown_13a1_[3];
    int ticks_13a4_;
    char unknown_13a8_[0x13d0 - 0x13a8];
    char* pInputText_13d0_;
    unsigned int cursorIndex_13d4_;
    char unknown_13d8_[0x13f4 - 0x13d8];
    unsigned int cursorIndex_13f4_;
    char unknown_13f8_[0x1480 - 0x13f8];
    unsigned char bannedWordChecker_1480_[0x3c];
    unsigned char isReturningToField_14bc_;
    unsigned char isSecondPage_14bd_;
    char unknown_14be_[2];
#endif
};

typedef void (Struct_ov012_02184acc::*Type_01ff91ac_5)();

struct Struct_ov012_0218b188
{
    Type_01ff91ac_5 windowHandlers_0_[17];
};

struct TextWindowManager_0205def8;
struct TextWindowManager_0205d6a0;

extern "C" void UpdatePlayerInfoPanel_ov023_021e7404(void* panel, int ticks);
extern "C" int UpdateTextWindowManager_0205d0e0(void* windowManager, int ticks);
extern "C" void func_ov012_02185cf8(Struct_ov012_02184acc* arg0);
extern "C" Struct_ov012_02184acc_2* GetMessageWindow_020421a0();
extern "C" void func_ov012_0218adac(Struct_ov012_02184acc* arg0, int arg1, int arg2, int arg3);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4();
extern "C" void func_ov012_021845f8(void* arg0);
extern "C" int HasBannedWord_ov012_02184d80(void* bannedWordChecker, char* text);
#if defined(jpn)
struct LocalWireless_0202b2f0;
extern "C" LocalWireless_0202b2f0* func_0202ae18();
extern "C" int IsLocalWirelessPlayerDisconnected_0202c578(LocalWireless_0202b2f0*, int);
#endif
extern "C" void SetTextWindowVisible_0205def8(TextWindowManager_0205def8* windowManager, int isVisible, int windowId);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0* windowManager, int isAll);
extern "C" void ResetMessageWindow_02043204(char* window);

extern "C" const Struct_ov012_0218b188 data_ov012_0218b188;
extern "C" Type_01ff91ac_5 gNullMemberFunctionPointer_020e6d5c;

static inline Struct_ov012_02184acc_3* inline_ov012_02184acc(GameState* arg0)
{
    return &((Struct_01ff91ac_13*)arg0)->unknown_29c_.unknown_5400_;
}

// USA: UpdateProfileMenu_ov012_02184acc
extern "C" ARM int UpdateProfileMenu_ov012_02184acc(Struct_ov012_02184acc* profileMenu, int ticks)
{
    profileMenu->ticks_13a4_ = ticks;
    UpdatePlayerInfoPanel_ov023_021e7404(profileMenu->playerInfoPanel_d28_, ticks);
    profileMenu->cursorChange_1398_ = UpdateTextWindowManager_0205d0e0(profileMenu->windowManager_ac_, ticks);
    Struct_ov012_0218b188 windowHandlers = data_ov012_0218b188;
    windowHandlers.windowHandlers_0_[16] = gNullMemberFunctionPointer_020e6d5c;
    if (windowHandlers.windowHandlers_0_[profileMenu->activeWindowId_1371_] != 0)
        (profileMenu->*windowHandlers.windowHandlers_0_[profileMenu->activeWindowId_1371_])();
    func_ov012_02185cf8(profileMenu);

    Struct_ov012_02184acc_2* messageWindow = GetMessageWindow_020421a0();
#if !defined(jpn)
    GameState* gameState = GameState::GetInstance();
#endif
    if ((profileMenu->activeWindowId_1371_ != 0 && profileMenu->activeWindowId_1371_ < 15) || (profileMenu->activeWindowId_1371_ == 0 && messageWindow->isOpen_998_ != 0))
    {
#if !defined(jpn)
        if (messageWindow->isOpen_998_ == 0 && g_keyManager.TestKeysPressed(0x800))
        {
            profileMenu->isSecondPage_14bd_ = ++profileMenu->isSecondPage_14bd_ & 1;
            profileMenu->isSecondPageIconShown_1334_ = profileMenu->isSecondPage_14bd_;
            if (profileMenu->activeWindowId_1371_ == 13 && profileMenu->step_1370_ == 3)
                func_ov012_0218adac(profileMenu, 0, inline_ov012_02184acc(gameState)->gender_3_1_ + profileMenu->cursorIndex_13f4_ * 2, 1);
            else
                func_ov012_0218adac(profileMenu, 0, -1, 1);
        }

#endif
#if defined(jpn)
        if ((messageWindow->isOpen_998_ == 0 && g_keyManager.TestKeysPressed(0x800)) ||
            IsLocalWirelessPlayerDisconnected_0202c578(func_0202ae18(), 0))
#else
        if (IsLocalWirelessHostDisconnected_ov017_021959b4())
#endif
        {
#if defined(jpn)
            if (profileMenu->activeWindowId_1371_ == 14 && profileMenu->step_1370_ == 4)
#else
            if (profileMenu->activeWindowId_1371_ == 14 && profileMenu->step_1370_ == 4 && *profileMenu->pInputText_13d0_ != 0)
#endif
            {
                GameState::GetInstance();
#if !defined(jpn)
                BackgroundLoader::AddLockGlobal();
                BackgroundLoader::FreeAllocationsGlobal();
                func_ov012_021845f8(profileMenu->bannedWordChecker_1480_);
#endif
                int isGreetingRefused = HasBannedWord_ov012_02184d80(profileMenu->bannedWordChecker_1480_, profileMenu->pInputText_13d0_);
#if !defined(jpn)
                BackgroundLoader::RemoveLockGlobal();
#endif
                if (isGreetingRefused)
                {
                    SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)profileMenu->windowManager_ac_, 0, 14);
                    profileMenu->step_1370_ = 10;
                    return 0;
                }
            }

            profileMenu->isReturningToField_14bc_ = 1;
            profileMenu->isCursorShown_13a0_ = 0;
            profileMenu->cursorIndex_13d4_ = 0;
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)profileMenu->windowManager_ac_, 1);
            profileMenu->activeWindowId_1371_ = 15;
            profileMenu->step_1370_ = 0;
            if (messageWindow->isOpen_998_ != 0)
                ResetMessageWindow_02043204((char*)messageWindow);

            BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
            for (int i = 0; i < (int)(sizeof(profileMenu->loadTaskIds_1380_) / sizeof(profileMenu->loadTaskIds_1380_[0])); i++)
            {
                if (profileMenu->loadTaskIds_1380_[i] > BackgroundLoader::TaskStatus_Invalid)
                {
                    backgroundLoader->RemoveTask(profileMenu->loadTaskIds_1380_[i]);
                    profileMenu->loadTaskIds_1380_[i] = -1;
                }
            }
        }
    }
    return profileMenu->isClosed_139c_;
}
