#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"
#include "Input/Input.h"

struct StringList_02072a68_2;
struct TextWindowManager_0205d6a0;
struct Struct_ov003_0215e6d8;
struct Struct_ov003_0215efb8;
struct TextWindowManager_0205de24_2;
struct TextWindowManager_0205def8;
struct SoundEffectManager_02108760;

struct Struct_ov012_02188cd0_2
{
    void* pSelectedKey_0_;
    void* pKeyList_4_;
    char* pText_8_;
    int unknown_c_;
    int textBufferSize_10_;
    int textLengthLimit_14_;
    int repeatTimer_18_;
    short repeatedKey_1c_;
    unsigned char unknown_1e_;
    unsigned char font_1f_;
    unsigned char isShiftOn_20_;
    unsigned char isVerticalWrapEnabled_21_;
    unsigned char isLButtonEnabled_22_;
    unsigned char isBButtonDeleteEnabled_23_;
    unsigned char isKeyRepeatEnabled_24_;
    char unknown_25_[3];
};

struct Struct_ov012_02188cd0_3
{
    char unknown_0_[8];
    char greeting_8_[0x74];
};

struct Struct_01ff8b48_10
{
    char unknown_0_[0x5400];
    Struct_ov012_02188cd0_3 unknown_5400_;
};

struct Struct_01ff8b48_11
{
    char unknown_0_[0x29c];
    Struct_01ff8b48_10 unknown_29c_;
};

struct Struct_ov012_02188cd0_4
{
    char unknown_0_[0x998];
    int isOpen_998_;
};

struct Struct_ov012_02188cd0
{
    void* pKeyboard_0_;
    void* pKeyList_4_;
    char unknown_8_[0x20 - 0x8];
    char allocators_20_[7][0x14];
    char windowManager_ac_[0xd28 - 0xac];
    char playerInfoPanel_d28_[0x600];
    char* pTypedGreeting_1328_;
    char unknown_132c_[0x133c - 0x132c];
    char stringList_133c_[0x1370 - 0x133c];
    unsigned char step_1370_;
    unsigned char activeWindowId_1371_;
    char unknown_1372_[0x1380 - 0x1372];
    int loadTaskIds_1380_[6];
    int unknown_1398_;
    int unknown_139c_;
    unsigned char isCursorShown_13a0_;
    char unknown_13a1_[3];
    int ticks_13a4_;
    char unknown_13a8_[4];
    void* pSavedGreeting_13ac_;
    char unknown_13b0_[0x13d0 - 0x13b0];
    char* pInputText_13d0_;
    char unknown_13d4_[0x1480 - 0x13d4];
    unsigned char bannedWordChecker_1480_[0x14bc - 0x1480];
};

extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0* windowManager, int isAll);
extern "C" void func_02042764(const void* arg0, char* arg1, int arg2);
extern "C" void InitKeyList_ov003_0215e6d8(Struct_ov003_0215e6d8* keyList);
extern "C" void LoadKeyList_ov003_0215e6f8(void* keyList, SafeAllocator* allocator, void* scriptData, unsigned int scriptSize);
extern "C" void InitKeyboard_ov003_0215efb8(Struct_ov003_0215efb8* keyboard);
extern "C" int func_ov012_0218ae74(Struct_ov012_02188cd0* arg0, Struct_ov012_02188cd0_3* arg1);
extern "C" void SetNextTextWindowBGLayer_0205de24(TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
extern "C" void ConfigureProfileMenuCursors_ov023_021e6e60(Struct_ov012_02188cd0* menu);
extern "C" void func_ov012_0218aabc(char* arg0);
extern "C" void func_ov003_0215f41c(void* arg0, const char* arg1);
extern "C" void func_ov012_0218ab34(Struct_ov012_02188cd0* arg0, char* arg1, int arg2);
extern "C" int HitTestCursorWindowTouch_0205d97c(void* windowManager);
extern "C" int UpdateKeyboard_ov003_0215f000(void* keyboard, int ticks);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void func_ov023_021e8270(void* arg0);
extern "C" void func_ov012_021845f8(void* arg0);
extern "C" int HasBannedWord_ov012_02184d80(void* bannedWordChecker, char* text);
extern "C" void SetTextWindowVisible_0205def8(TextWindowManager_0205def8* windowManager, int isVisible, int windowId);
extern "C" void func_020426bc(const char* arg0, char* arg1, int arg2);
extern "C" void func_ov012_0218943c(Struct_ov012_02188cd0* arg0);
extern "C" Struct_ov012_02188cd0_4* GetMessageWindow_020421a0();
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" void StartMessage_0204500c(Struct_ov012_02188cd0_4* window, const char* text, int arg2, int arg3);

extern "C" const char data_ov012_0218b2ea[];
extern "C" const char data_ov012_0218b303[];
extern "C" char gSoundEffectManager_02108760[];

static inline Struct_ov012_02188cd0_3* inline_ov012_02188cd0(GameState* arg0)
{
    return &((Struct_01ff8b48_11*)arg0)->unknown_29c_.unknown_5400_;
}

// USA: UpdateProfileGreetingInput_ov012_02188cd0
extern "C" ARM void UpdateProfileGreetingInput_ov012_02188cd0(Struct_ov012_02188cd0* profileMenu)
{
    if (profileMenu->step_1370_ == 0)
    {
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)profileMenu->windowManager_ac_, 1);
        Struct_ov012_02188cd0_3* profile = inline_ov012_02188cd0(GameState::GetInstance());
        memset(profileMenu->pInputText_13d0_, 0, 0x400);
        profileMenu->pTypedGreeting_1328_ = profileMenu->pInputText_13d0_;
        func_02042764(profile->greeting_8_, profileMenu->pInputText_13d0_, 1);
        profileMenu->loadTaskIds_1380_[0] = BackgroundLoader::GetInstance()->QueueLoadFile(data_ov012_0218b2ea, 0);
        profileMenu->step_1370_++;
        return;
    }
    else if (profileMenu->step_1370_ == 1)
    {
        BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
        if (backgroundLoader->GetTaskStatus(profileMenu->loadTaskIds_1380_[0]))
        {
            if (backgroundLoader->GetDetailedTaskStatus(profileMenu->loadTaskIds_1380_[0]) != 2)
            {
                backgroundLoader->RemoveTask(profileMenu->loadTaskIds_1380_[0]);
                profileMenu->loadTaskIds_1380_[0] = -1;
            }
            void* fileData;
            unsigned int fileSize;
            backgroundLoader->GetLoadedFileByID(profileMenu->loadTaskIds_1380_[0], &fileData, &fileSize);
            if (fileData != 0 && fileSize != 0)
            {
                ((SafeAllocator*)profileMenu->allocators_20_[4])->Reset();
                InitKeyList_ov003_0215e6d8((Struct_ov003_0215e6d8*)profileMenu->pKeyList_4_);
                LoadKeyList_ov003_0215e6f8(profileMenu->pKeyList_4_, (SafeAllocator*)profileMenu->allocators_20_[4], fileData, fileSize);
                InitKeyboard_ov003_0215efb8((Struct_ov003_0215efb8*)profileMenu->pKeyboard_0_);
                ((Struct_ov012_02188cd0_2*)profileMenu->pKeyboard_0_)->pKeyList_4_ = profileMenu->pKeyList_4_;
                ((Struct_ov012_02188cd0_2*)profileMenu->pKeyboard_0_)->pSelectedKey_0_ = 0;
            }
            backgroundLoader->RemoveTask(profileMenu->loadTaskIds_1380_[0]);
            profileMenu->loadTaskIds_1380_[0] = -1;
            profileMenu->step_1370_++;
            return;
        }
        return;
    }
    else if (profileMenu->step_1370_ == 2)
    {
        func_ov012_0218ae74(profileMenu, inline_ov012_02188cd0(GameState::GetInstance()));
        profileMenu->step_1370_++;
        return;
    }
    else if (profileMenu->step_1370_ == 3)
    {
        profileMenu->isCursorShown_13a0_ = 0;
        SetNextTextWindowBGLayer_0205de24((TextWindowManager_0205de24_2*)profileMenu->windowManager_ac_, 0, 2);
        ConfigureProfileMenuCursors_ov023_021e6e60(profileMenu);
        func_ov012_0218aabc((char*)profileMenu);
        memcpy(profileMenu->pSavedGreeting_13ac_, inline_ov012_02188cd0(GameState::GetInstance())->greeting_8_, 0x72);
        Struct_ov012_02188cd0_2* keyboard = (Struct_ov012_02188cd0_2*)profileMenu->pKeyboard_0_;
        keyboard->pText_8_ = profileMenu->pInputText_13d0_;
        keyboard->textBufferSize_10_ = 0x400;
        ((Struct_ov012_02188cd0_2*)profileMenu->pKeyboard_0_)->textLengthLimit_14_ = 0x39;
        ((Struct_ov012_02188cd0_2*)profileMenu->pKeyboard_0_)->font_1f_ = 1;
        ((Struct_ov012_02188cd0_2*)profileMenu->pKeyboard_0_)->isVerticalWrapEnabled_21_ = 1;
        ((Struct_ov012_02188cd0_2*)profileMenu->pKeyboard_0_)->isKeyRepeatEnabled_24_ = 1;
        func_ov003_0215f41c(profileMenu->pKeyboard_0_, data_ov012_0218b303);
        ((Struct_ov012_02188cd0_2*)profileMenu->pKeyboard_0_)->isLButtonEnabled_22_ = 1;
        ((Struct_ov012_02188cd0_2*)profileMenu->pKeyboard_0_)->isBButtonDeleteEnabled_23_ = 0;
        func_ov012_0218ab34(profileMenu, 0, 0);
        profileMenu->step_1370_++;
        return;
    }
    else if (profileMenu->step_1370_ == 4)
    {
        if ((g_keyManager.TestKeysPressed(2) || HitTestCursorWindowTouch_0205d97c(profileMenu->windowManager_ac_) == 2) && *profileMenu->pInputText_13d0_ == 0)
        {
            CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)profileMenu->windowManager_ac_, 1);
            profileMenu->step_1370_++;
        }
        Struct_ov012_02188cd0_2* activeKeyboard = (Struct_ov012_02188cd0_2*)profileMenu->pKeyboard_0_;
        unsigned char wasShiftOn = activeKeyboard->isShiftOn_20_;
        switch (UpdateKeyboard_ov003_0215f000(activeKeyboard, profileMenu->ticks_13a4_))
        {
            case 1:
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 2, 0);
                return;

            case 2:
            case 3:
            case 8:
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
                if (wasShiftOn != ((Struct_ov012_02188cd0_2*)profileMenu->pKeyboard_0_)->isShiftOn_20_)
                    func_ov012_0218ab34(profileMenu, 0, 0);
                func_ov023_021e8270(profileMenu->playerInfoPanel_d28_);
                return;

            case 4:
            case 5:
            case 6:
            case 7:
            case 11:
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
                func_ov012_0218ab34(profileMenu, 0, 0);
                return;

            case 9:
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
                return;

            case 10:
                PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
                if (*profileMenu->pInputText_13d0_ != 0)
                {
                    GameState::GetInstance();
                    BackgroundLoader::AddLockGlobal();
                    BackgroundLoader::FreeAllocationsGlobal();
                    func_ov012_021845f8(profileMenu->bannedWordChecker_1480_);
                    int isGreetingRefused = HasBannedWord_ov012_02184d80(profileMenu->bannedWordChecker_1480_, profileMenu->pInputText_13d0_);
                    BackgroundLoader::RemoveLockGlobal();
                    if (isGreetingRefused)
                    {
                        SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)profileMenu->windowManager_ac_, 0, 14);
                        profileMenu->step_1370_ = 10;
                        return;
                    }
                }
                CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)profileMenu->windowManager_ac_, 1);
                profileMenu->step_1370_++;
                return;
        }
    }
    else if (profileMenu->step_1370_ == 5)
    {
        func_020426bc(profileMenu->pInputText_13d0_, inline_ov012_02188cd0(GameState::GetInstance())->greeting_8_, 1);
        profileMenu->pTypedGreeting_1328_ = 0;
        memset(profileMenu->pInputText_13d0_, 0, 0x400);
        profileMenu->step_1370_++;
        return;
    }
    else if (profileMenu->step_1370_ == 6)
    {
        profileMenu->step_1370_++;
        return;
    }
    else if (profileMenu->step_1370_ == 7)
    {
        profileMenu->activeWindowId_1371_ = 1;
        ConfigureProfileMenuCursors_ov023_021e6e60(profileMenu);
        func_ov012_0218943c(profileMenu);
        profileMenu->isCursorShown_13a0_ = 1;
        profileMenu->step_1370_ = 1;
        return;
    }
    else if (profileMenu->step_1370_ == 10)
    {
        Struct_ov012_02188cd0_4* messageWindow = GetMessageWindow_020421a0();
        StartMessage_0204500c(messageWindow, FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 501), 0, 0xe3);
        messageWindow->isOpen_998_ = 1;
        profileMenu->step_1370_++;
        return;
    }
    else if (profileMenu->step_1370_ == 11)
    {
        if (GetMessageWindow_020421a0()->isOpen_998_ == 0)
        {
            SetTextWindowVisible_0205def8((TextWindowManager_0205def8*)profileMenu->windowManager_ac_, 1, 14);
            profileMenu->step_1370_ = 4;
            ((Struct_ov012_02188cd0_2*)profileMenu->pKeyboard_0_)->repeatTimer_18_ = 0;
            ((Struct_ov012_02188cd0_2*)profileMenu->pKeyboard_0_)->repeatedKey_1c_ = 0;
        }
    }
}
