#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

#if defined(jpn)
#define R(j, u) (j)
#define func_ov012_0218943c func_ov012_02189d18
#else
#define R(j, u) (u)
#endif

struct Struct_ov012_02187fe4_2
{
    unsigned int birthYear_0_0_ : 12;
    unsigned int birthMonth_1_4_ : 4;
    unsigned int birthDay_2_0_ : 5;
    unsigned int unknown_2_5_ : 4;
    unsigned int unknown_3_1_ : 1;
    unsigned int unknown_3_2_ : 1;
    unsigned int unknown_3_3_ : 1;
    unsigned int isBirthDateSet_3_4_ : 1;
    unsigned int unknown_3_5_ : 1;
    unsigned int unknown_3_6_ : 1;
    unsigned int unknown_3_7_ : 1;
    unsigned int age_4_0_ : 9;
    int unknown_5_1_ : 10;
    int unknown_6_3_ : 11;
    int unknown_7_6_ : 1;
    unsigned int unknown_7_7_ : 1;
};

struct Struct_02000c9c_50
{
    char unknown_0_[0x5400];
    Struct_ov012_02187fe4_2 unknown_5400_;
};

struct Struct_02000c9c_51
{
#if defined(jpn)
    char unknown_0_[0x3c];
#else
    char unknown1_0_[0x29c];
#endif
    Struct_02000c9c_50 unknown_29c_;
};

struct Struct_ov012_02187fe4
{
#if defined(jpn)
    char unknown_0_[0x90];
    char windowManager_ac_[0x1340 - 0x90];
    unsigned char step_1370_;
    unsigned char activeWindowId_1371_;
    char unknown_1342_[0x1368 - 0x1342];
    unsigned char isCursorShown_13a0_;
    char unknown_1369_[0x1370 - 0x1369];
    signed char pressedArrowIndex_13a8_;
    signed char arrowRepeatCount_13a9_;
    unsigned char isLastStepApplied_13aa_;
    unsigned char enabledArrowFlags_13ab_;
    char unknown_1374_[0x1454 - 0x1374];
#else
    char unknown1_0_[0xac];
    char windowManager_ac_[0x1370 - 0xac];
    unsigned char step_1370_;
    unsigned char activeWindowId_1371_;
    char unknown_1372_[0x13a0 - 0x1372];
    unsigned char isCursorShown_13a0_;
    char unknown_13a1_[0x13a8 - 0x13a1];
    signed char pressedArrowIndex_13a8_;
    signed char arrowRepeatCount_13a9_;
    unsigned char isLastStepApplied_13aa_;
    unsigned char enabledArrowFlags_13ab_;
    char unknown_13ac_[0x13fc - 0x13ac];
#endif
    unsigned short birthYear_13fc_;
    unsigned char birthMonth_13fe_;
    unsigned char birthDay_13ff_;
};

struct TextWindowManager_0205d6a0;
struct SoundEffectManager_02108760;
struct ProfileMenu_ov012_02186a7c;
struct TextWindowManager_0205de24_2;

extern "C" void SetNextTextWindowBGLayer_0205de24(TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
extern "C" void func_ov012_0218a054(Struct_ov012_02187fe4* arg0);
extern "C" int GetTouchedArrowDirection_ov023_021e63bc(Struct_ov012_02187fe4* profileMenuBytes);
extern "C" void UpdateBirthDateArrowFlags_ov023_021e61f4(Struct_ov012_02187fe4* profileMenu);
extern "C" void RebuildProfileWindowText_ov012_02185bf0(Struct_ov012_02187fe4* profileMenu, unsigned char windowId, int hasCursorMark);
extern "C" int IsTextWindowTouched_0205df38(void* windowManager, int windowId);
extern "C" void SetActiveBirthDateWindow_ov023_021e6378(void* profileMenu, int activeWindowId, int yearPalette, int monthPalette, unsigned char dayPalette);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" int IsProfileMenuConfirmPressed_ov023_021e6de4(Struct_ov012_02187fe4* menu);
extern "C" int CalculateAge_02098f20(int birthYear, int birthMonth, int birthDay);
#if defined(jpn)
extern "C" void func_ov023_021e65a0(Struct_ov012_02187fe4* arg0);
extern "C" void func_ov023_021e655c(Struct_ov012_02187fe4* arg0);
extern "C" void func_ov012_0218bba0(Struct_ov012_02187fe4* arg0, int arg1, int arg2);
#else
extern "C" void func_ov012_0218adac(Struct_ov012_02187fe4* arg0, int arg1, int arg2, int arg3);
#endif
extern "C" int IsProfileMenuCancelPressed_ov023_021e6e20(ProfileMenu_ov012_02186a7c* menu);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0* windowManager, int isAll);
extern "C" void ConfigureProfileMenuCursors_ov023_021e6e60(Struct_ov012_02187fe4* menu);
extern "C" void func_ov012_0218943c(Struct_ov012_02187fe4* arg0);

extern "C" char gSoundEffectManager_02108760[];

static inline Struct_ov012_02187fe4_2* inline_ov012_02187fe4(GameState* arg0)
{
    return &((Struct_02000c9c_51*)arg0)->unknown_29c_.unknown_5400_;
}

// USA: UpdateProfileBirthDayWindow_ov012_02187fe4
extern "C" ARM void UpdateProfileBirthDayWindow_ov012_02187fe4(Struct_ov012_02187fe4* profileMenu)
{
#if !defined(jpn)
    if (profileMenu->step_1370_ == 0)
    {
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)profileMenu->windowManager_ac_, 1);
        profileMenu->step_1370_++;
        return;
    }
    else if (profileMenu->step_1370_ == 1)
    {
        profileMenu->step_1370_++;
        return;
    }
    else if (profileMenu->step_1370_ == 2)
    {
        profileMenu->step_1370_++;
        return;
    }
    else if (profileMenu->step_1370_ == 3)
    {
        GameState* gameState = GameState::GetInstance();
        profileMenu->birthYear_13fc_ = inline_ov012_02187fe4(gameState)->birthYear_0_0_;
        profileMenu->birthMonth_13fe_ = inline_ov012_02187fe4(gameState)->birthMonth_1_4_;
        profileMenu->birthDay_13ff_ = inline_ov012_02187fe4(gameState)->birthDay_2_0_;
        SetNextTextWindowBGLayer_0205de24((TextWindowManager_0205de24_2*)profileMenu->windowManager_ac_, 0, 2);
        ConfigureProfileMenuCursors_ov023_021e6e60(profileMenu);
        func_ov012_0218a054(profileMenu);
        profileMenu->isCursorShown_13a0_ = 0;
        profileMenu->step_1370_++;
        return;
    }
    else
#endif
    if (profileMenu->step_1370_ == 4)
    {
        int isSelectionChanged = 0;
        int isCancelAllowed = 1;
        int touchedArrowDirection = GetTouchedArrowDirection_ov023_021e63bc(profileMenu);
        if (g_keyManager.TestKeyRepeat(0x80) || touchedArrowDirection < 0)
        {
            if (profileMenu->isLastStepApplied_13aa_ != 0)
                profileMenu->pressedArrowIndex_13a8_ = 5;
            if (profileMenu->arrowRepeatCount_13a9_ > -3)
                profileMenu->arrowRepeatCount_13a9_--;
        }
        else if (g_keyManager.TestKeyRepeat(0x40) || touchedArrowDirection > 0)
        {
            if (profileMenu->isLastStepApplied_13aa_ != 0)
                profileMenu->pressedArrowIndex_13a8_ = 4;
            if (profileMenu->arrowRepeatCount_13a9_ < 3)
                profileMenu->arrowRepeatCount_13a9_++;
        }
        else
        {
            profileMenu->arrowRepeatCount_13a9_ = 0;
        }
        UpdateBirthDateArrowFlags_ov023_021e61f4(profileMenu);
        if (g_keyManager.TestKeysPressed(0x80) || profileMenu->arrowRepeatCount_13a9_ <= -3)
        {
            if (!(profileMenu->enabledArrowFlags_13ab_ & 0x20))
            {
                profileMenu->isLastStepApplied_13aa_ = 0;
            }
            else
            {
                isSelectionChanged = 1;
                profileMenu->birthDay_13ff_--;
                profileMenu->pressedArrowIndex_13a8_ = 5;
                profileMenu->isLastStepApplied_13aa_ = 1;
            }
            profileMenu->arrowRepeatCount_13a9_ = 0;
        }
        else if (g_keyManager.TestKeysPressed(0x40) || profileMenu->arrowRepeatCount_13a9_ >= 3)
        {
            if (!(profileMenu->enabledArrowFlags_13ab_ & 0x10))
            {
                profileMenu->isLastStepApplied_13aa_ = 0;
            }
            else
            {
                isSelectionChanged = 1;
                profileMenu->birthDay_13ff_++;
                profileMenu->pressedArrowIndex_13a8_ = 4;
                profileMenu->isLastStepApplied_13aa_ = 1;
            }
            profileMenu->arrowRepeatCount_13a9_ = 0;
        }
        else if (g_keyManager.TestKeysPressed(R(0x20, 0x10)) || IsTextWindowTouched_0205df38(profileMenu->windowManager_ac_, 8))
        {
#if defined(jpn)
            func_ov023_021e65a0(profileMenu);
#else
            SetActiveBirthDateWindow_ov023_021e6378(profileMenu, 8, 1, 0, 1);
#endif
            isSelectionChanged = 1;
            isCancelAllowed = 0;
            RebuildProfileWindowText_ov012_02185bf0(profileMenu, 9, 1);
        }
        else if (IsTextWindowTouched_0205df38(profileMenu->windowManager_ac_, 7))
        {
            GameState::GetInstance();
#if defined(jpn)
            func_ov023_021e655c(profileMenu);
#else
            SetActiveBirthDateWindow_ov023_021e6378(profileMenu, 7, 0, 1, 1);
#endif
            isSelectionChanged = 1;
            isCancelAllowed = 0;
            RebuildProfileWindowText_ov012_02185bf0(profileMenu, 9, 1);
        }
        else if (IsTextWindowTouched_0205df38(profileMenu->windowManager_ac_, 9))
        {
            isCancelAllowed = 0;
        }
        if (isSelectionChanged)
        {
            RebuildProfileWindowText_ov012_02185bf0(profileMenu, profileMenu->activeWindowId_1371_, 1);
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 2, 0);
        }

        int isCancelled = 0;
        if (IsProfileMenuConfirmPressed_ov023_021e6de4(profileMenu) || IsTextWindowTouched_0205df38(profileMenu->windowManager_ac_, 0x10))
        {
            GameState* confirmGameState = GameState::GetInstance();
            Struct_ov012_02187fe4_2* profile = inline_ov012_02187fe4(confirmGameState);
            RebuildProfileWindowText_ov012_02185bf0(profileMenu, profileMenu->activeWindowId_1371_, 1);
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            profile->birthYear_0_0_ = profileMenu->birthYear_13fc_;
            profile->birthMonth_1_4_ = profileMenu->birthMonth_13fe_;
            profile->birthDay_2_0_ = profileMenu->birthDay_13ff_;
            profile->isBirthDateSet_3_4_ = 1;
            profile->age_4_0_ = CalculateAge_02098f20(profileMenu->birthYear_13fc_, profileMenu->birthMonth_13fe_, profileMenu->birthDay_13ff_);
#if defined(jpn)
            func_ov012_0218bba0(profileMenu, 0, -1);
#else
            func_ov012_0218adac(profileMenu, 0, -1, 0);
#endif
            profileMenu->activeWindowId_1371_ = 6;
            profileMenu->step_1370_ = 0;
        }
        else if (IsProfileMenuCancelPressed_ov023_021e6e20((ProfileMenu_ov012_02186a7c*)profileMenu) && isCancelAllowed)
        {
            isCancelled = 1;
        }
        if (!isCancelled)
            return;
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)profileMenu->windowManager_ac_, 1);
        profileMenu->step_1370_++;
        return;
    }
    else if (profileMenu->step_1370_ == 5)
    {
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
        profileMenu->pressedArrowIndex_13a8_ = -1;
        profileMenu->arrowRepeatCount_13a9_ = 0;
        profileMenu->step_1370_ = 1;
        return;
    }
}
