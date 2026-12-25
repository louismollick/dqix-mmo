#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"

#if defined(jpn)
#define R(j, u) (j)
#define func_ov012_0218943c func_ov012_02189d18
#else
#define R(j, u) (u)
#endif

struct Struct_ov012_02187608_2
{
    unsigned int unknown_0_0_ : 12;
    unsigned int unknown_1_4_ : 4;
    unsigned int unknown_2_0_ : 5;
    unsigned int unknown_2_5_ : 4;
    unsigned int unknown_3_1_ : 1;
    unsigned int unknown_3_2_ : 1;
    unsigned int unknown_3_3_ : 1;
    unsigned int unknown_3_4_ : 1;
    unsigned int unknown_3_5_ : 1;
    unsigned int unknown_3_6_ : 1;
    unsigned int unknown_3_7_ : 1;
    unsigned int unknown_4_0_ : 9;
    int unknown_5_1_ : 10;
    int unknown_6_3_ : 11;
    int unknown_7_6_ : 1;
    unsigned int unknown_7_7_ : 1;
};

struct Struct_02000c9c_46
{
    char unknown_0_[0x5400];
    Struct_ov012_02187608_2 unknown_5400_;
};

struct Struct_02000c9c_47
{
#if defined(jpn)
    char unknown_0_[0x3c];
#else
    char unknown1_0_[0x29c];
#endif
    Struct_02000c9c_46 unknown_29c_;
};

#if defined(jpn)
struct Struct_ov012_02187608
{
    char unknown_0_[0x90];
    char unknown_ac_[0x1340 - 0x90];
    unsigned char step_1370_;
    unsigned char activeWindowId_1371_;
    char unknown_1342_[0x1368 - 0x1342];
    unsigned char isCursorShown_13a0_;
    char unknown_1369_[0x1370 - 0x1369];
    signed char pressedArrowIndex_13a8_;
    signed char unknown_13a9_;
    unsigned char unknown_13aa_;
    unsigned char enabledArrowFlags_13ab_;
    char unknown_1374_[0x1454 - 0x1374];
    unsigned short birthYear_13fc_;
    unsigned char birthMonth_13fe_;
    unsigned char birthDay_13ff_;
};
#else
struct Struct_ov012_02187608
{
    char unknown_0_[0xac];
    char unknown_ac_[0x1370 - 0xac];
    unsigned char step_1370_;
    unsigned char activeWindowId_1371_;
    char unknown_1372_[0x13a0 - 0x1372];
    unsigned char isCursorShown_13a0_;
    char unknown_13a1_[0x13a8 - 0x13a1];
    signed char pressedArrowIndex_13a8_;
    signed char unknown_13a9_;
    unsigned char unknown_13aa_;
    unsigned char enabledArrowFlags_13ab_;
    char unknown_13ac_[0x13fc - 0x13ac];
    unsigned short birthYear_13fc_;
    unsigned char birthMonth_13fe_;
    unsigned char birthDay_13ff_;
};
#endif

struct TextWindowManager_0205d6a0;
struct SoundEffectManager_02108760;
struct ProfileMenu_ov012_02186a7c;

extern "C" int GetTouchedArrowDirection_ov023_021e63bc(Struct_ov012_02187608* profileMenuBytes);
extern "C" void UpdateBirthDateArrowFlags_ov023_021e61f4(Struct_ov012_02187608* profileMenu);
extern "C" void RebuildProfileWindowText_ov012_02185bf0(Struct_ov012_02187608* profileMenu, unsigned char windowId, int hasCursorMark);
extern "C" int IsTextWindowTouched_0205df38(void* windowManager, int windowId);
extern "C" void SetActiveBirthDateWindow_ov023_021e6378(void* profileMenu, int activeWindowId, int yearPalette, int monthPalette, unsigned char dayPalette);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" int IsProfileMenuConfirmPressed_ov023_021e6de4(Struct_ov012_02187608* menu);
extern "C" int CalculateAge_02098f20(int birthYear, int birthMonth, int birthDay);
#if defined(jpn)
struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(TextWindowManager_0205de24_2*, unsigned char, unsigned char);
extern "C" void func_ov012_0218a054(Struct_ov012_02187608* arg0);
extern "C" void func_ov023_021e65a0(Struct_ov012_02187608* arg0);
extern "C" void func_ov023_021e65e8(Struct_ov012_02187608* arg0);
extern "C" void func_ov012_0218bba0(Struct_ov012_02187608* arg0, int arg1, int arg2);
#else
extern "C" void func_ov012_0218adac(Struct_ov012_02187608* arg0, int arg1, int arg2, int arg3);
#endif
extern "C" int IsProfileMenuCancelPressed_ov023_021e6e20(ProfileMenu_ov012_02186a7c* menu);
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0* windowManager, int isAll);
extern "C" void ConfigureProfileMenuCursors_ov023_021e6e60(Struct_ov012_02187608* menu);
extern "C" void func_ov012_0218943c(Struct_ov012_02187608* arg0);

extern "C" char gSoundEffectManager_02108760[];

static inline Struct_ov012_02187608_2* inline_ov012_02187608(GameState* arg0)
{
    return &((Struct_02000c9c_47*)arg0)->unknown_29c_.unknown_5400_;
}

// USA: func_ov012_02187608
extern "C" ARM void func_ov012_02187608(Struct_ov012_02187608* arg0)
{
#if defined(jpn)
    if (arg0->step_1370_ == 0)
    {
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)arg0->unknown_ac_, 1);
        arg0->step_1370_++;
    }
    else if (arg0->step_1370_ == 1)
        arg0->step_1370_++;
    else if (arg0->step_1370_ == 2)
        arg0->step_1370_++;
    if (arg0->step_1370_ == 3)
    {
        GameState* var0 = GameState::GetInstance();
        arg0->birthYear_13fc_ = inline_ov012_02187608(var0)->unknown_0_0_;
        arg0->birthMonth_13fe_ = inline_ov012_02187608(var0)->unknown_1_4_;
        arg0->birthDay_13ff_ = inline_ov012_02187608(var0)->unknown_2_0_;
        SetNextTextWindowBGLayer_0205de24((TextWindowManager_0205de24_2*)arg0->unknown_ac_, 0, 2);
        ConfigureProfileMenuCursors_ov023_021e6e60(arg0);
        func_ov012_0218a054(arg0);
        arg0->isCursorShown_13a0_ = 0;
        arg0->step_1370_++;
        return;
    }
    else
#endif
    if (arg0->step_1370_ == 4)
    {
        int var1 = 0;
        int var2 = 1;
        int var3 = GetTouchedArrowDirection_ov023_021e63bc(arg0);
        if (g_keyManager.TestKeyRepeat(0x80) || var3 < 0)
        {
            if (arg0->unknown_13aa_ != 0)
                arg0->pressedArrowIndex_13a8_ = 1;
            if (arg0->unknown_13a9_ > -3)
                arg0->unknown_13a9_--;
        }
        else if (g_keyManager.TestKeyRepeat(0x40) || var3 > 0)
        {
            if (arg0->unknown_13aa_ != 0)
                arg0->pressedArrowIndex_13a8_ = 0;
            if (arg0->unknown_13a9_ < 3)
                arg0->unknown_13a9_++;
        }
        else
        {
            arg0->unknown_13a9_ = 0;
        }
        UpdateBirthDateArrowFlags_ov023_021e61f4(arg0);
        if (g_keyManager.TestKeysPressed(0x80) || arg0->unknown_13a9_ <= -3)
        {
            if (arg0->enabledArrowFlags_13ab_ & 2)
            {
                var1 = 1;
                arg0->birthYear_13fc_--;
                arg0->pressedArrowIndex_13a8_ = 1;
                arg0->unknown_13aa_ = 1;
                if (arg0->birthYear_13fc_ % 4 != 0 && arg0->birthMonth_13fe_ == 2 && arg0->birthDay_13ff_ == 29)
                {
                    arg0->birthDay_13ff_ = 28;
                    RebuildProfileWindowText_ov012_02185bf0(arg0, 9, 1);
                }
            }
            else
            {
                arg0->unknown_13aa_ = 0;
            }
            arg0->unknown_13a9_ = 0;
        }
        else if (g_keyManager.TestKeysPressed(0x40) || arg0->unknown_13a9_ >= 3)
        {
            if (arg0->enabledArrowFlags_13ab_ & 1)
            {
                var1 = 1;
                arg0->birthYear_13fc_++;
                arg0->pressedArrowIndex_13a8_ = 0;
                arg0->unknown_13aa_ = 1;
                if (arg0->birthYear_13fc_ % 4 != 0 && arg0->birthMonth_13fe_ == 2 && arg0->birthDay_13ff_ == 29)
                {
                    arg0->birthDay_13ff_ = 28;
                    RebuildProfileWindowText_ov012_02185bf0(arg0, 9, 1);
                }
            }
            else
            {
                arg0->unknown_13aa_ = 0;
            }
            arg0->unknown_13a9_ = 0;
        }
        else if (g_keyManager.TestKeysPressed(R(0x10, 0x20)) || IsTextWindowTouched_0205df38(arg0->unknown_ac_, 8))
        {
#if defined(jpn)
            func_ov023_021e65a0(arg0);
#else
            SetActiveBirthDateWindow_ov023_021e6378(arg0, 8, 1, 0, 1);
#endif
            var1 = 1;
            var2 = 0;
            RebuildProfileWindowText_ov012_02185bf0(arg0, 7, 1);
        }
        else if (IsTextWindowTouched_0205df38(arg0->unknown_ac_, 9))
        {
#if defined(jpn)
            func_ov023_021e65e8(arg0);
#else
            SetActiveBirthDateWindow_ov023_021e6378(arg0, 9, 1, 1, 0);
#endif
            var1 = 1;
            var2 = 0;
            RebuildProfileWindowText_ov012_02185bf0(arg0, 7, 1);
        }
        else if (IsTextWindowTouched_0205df38(arg0->unknown_ac_, 7))
        {
            var2 = 0;
        }
        if (var1)
        {
            RebuildProfileWindowText_ov012_02185bf0(arg0, arg0->activeWindowId_1371_, 1);
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 2, 0);
        }

        int var4 = 0;
        if (IsProfileMenuConfirmPressed_ov023_021e6de4(arg0) || IsTextWindowTouched_0205df38(arg0->unknown_ac_, 0x10))
        {
            GameState* var5 = GameState::GetInstance();
            Struct_ov012_02187608_2* var6 = inline_ov012_02187608(var5);
            RebuildProfileWindowText_ov012_02185bf0(arg0, arg0->activeWindowId_1371_, 1);
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            var6->unknown_0_0_ = arg0->birthYear_13fc_;
            var6->unknown_1_4_ = arg0->birthMonth_13fe_;
            var6->unknown_2_0_ = arg0->birthDay_13ff_;
            var6->unknown_3_4_ = 1;
            var6->unknown_4_0_ = CalculateAge_02098f20(arg0->birthYear_13fc_, arg0->birthMonth_13fe_, arg0->birthDay_13ff_);
#if defined(jpn)
            func_ov012_0218bba0(arg0, 0, -1);
#else
            func_ov012_0218adac(arg0, 0, -1, 0);
#endif
            arg0->activeWindowId_1371_ = 6;
            arg0->step_1370_ = 0;
        }
        else if (IsProfileMenuCancelPressed_ov023_021e6e20((ProfileMenu_ov012_02186a7c*)arg0) && var2)
        {
            var4 = 1;
        }
        if (!var4)
            return;
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)arg0->unknown_ac_, 1);
        arg0->step_1370_++;
        return;
    }
    else if (arg0->step_1370_ == 5)
    {
        arg0->step_1370_++;
        return;
    }
    else if (arg0->step_1370_ == 6)
    {
        arg0->step_1370_++;
        return;
    }
    else if (arg0->step_1370_ == 7)
    {
        arg0->activeWindowId_1371_ = 1;
        ConfigureProfileMenuCursors_ov023_021e6e60(arg0);
        func_ov012_0218943c(arg0);
        arg0->isCursorShown_13a0_ = 1;
        arg0->pressedArrowIndex_13a8_ = -1;
        arg0->unknown_13a9_ = 0;
        arg0->unknown_13aa_ = 0;
        arg0->step_1370_ = 1;
        return;
    }
}
