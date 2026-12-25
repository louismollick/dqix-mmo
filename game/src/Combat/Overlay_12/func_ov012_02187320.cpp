#if defined(jpn)
#define R(j,u) (j)
#define func_ov012_0218943c func_ov012_02189d18
#define func_ov012_0218adac func_ov012_0218bba0
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov012_02187320
{
    char unknown_0_[R(0x868,0x998)];
    int isOpen_998_;
    int unknown_99c_;
    int messageState_9a0_;
    char unknown_9a4_[R(0x17de,0x19ae) - R(0x874,0x9a4)];
    unsigned char nextPageMarkerCounter_19ae_;
};

struct Struct_ov012_02187320_2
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
    unsigned int isAgeShown_3_7_ : 1;
};

struct Struct_ov012_02187320_3
{
    char unknown_0_[R(0x90,0xac)];
    char windowManager_ac_[R(0x1314,0x133c) - R(0x90,0xac)];
    char stringList_133c_[R(0x1340,0x1370) - R(0x1314,0x133c)];
    unsigned char step_1370_;
    unsigned char activeWindowId_1371_;
    char unknown_1372_[R(0x1368,0x13a0) - R(0x1342,0x1372)];
    unsigned char isCursorShown_13a0_;
    char unknown_13a1_[R(0x1370,0x13a8) - R(0x1369,0x13a1)];
    signed char pressedArrowIndex_13a8_;
    signed char arrowRepeatCount_13a9_;
    char unknown_13aa_[R(0x1450,0x13f8) - R(0x1372,0x13aa)];
    unsigned int cursorIndex_13f8_;
};

struct StringList_02072a68_2;
struct TextWindowManager_0205d6a0;
struct TextWindowManager_0205de24_2;
struct SoundEffectManager_02108760;
struct Struct_0205c570;
struct ProfileMenu_ov012_02186a7c;

extern "C" Struct_ov012_02187320* GetMessageWindow_020421a0();
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
#if defined(jpn)
extern "C" void StartMessage_0204500c(Struct_ov012_02187320* window, const char* text, int arg2);
#else
extern "C" void StartMessage_0204500c(Struct_ov012_02187320* window, const char* text, int arg2, int arg3);
#endif
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0* windowManager, int isAll);
extern "C" void SetNextTextWindowBGLayer_0205de24(TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
extern "C" void ConfigureProfileMenuCursors_ov023_021e6e60(Struct_ov012_02187320_3* menu);
extern "C" void func_ov012_02189f38(char* arg0);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" int GetCursorIndex_0205d794(Struct_0205c570* windowManager);
extern "C" int IsProfileMenuConfirmPressed_ov023_021e6de4(Struct_ov012_02187320_3* menu);
extern "C" int IsProfileMenuCancelPressed_ov023_021e6e20(ProfileMenu_ov012_02186a7c* menu);
extern "C" void RebuildProfileWindowText_ov012_02185bf0(Struct_ov012_02187320_3* profileMenu, unsigned char windowId, int hasCursorMark);
#if defined(jpn)
extern "C" void func_ov012_0218adac(Struct_ov012_02187320_3* arg0, int arg1, int arg2);
#else
extern "C" void func_ov012_0218adac(Struct_ov012_02187320_3* arg0, int arg1, int arg2, int arg3);
#endif
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void func_ov012_0218943c(Struct_ov012_02187320_3* arg0);
extern "C" int GetMessageChoice_020457e0(Struct_ov012_02187320* window);

extern "C" char gSoundEffectManager_02108760[];

static inline Struct_ov012_02187320_2* inline_ov012_02187320(GameState* arg0)
{
    return (Struct_ov012_02187320_2*)((char*)arg0 + R(0x543c,0x569c));
}

// USA: UpdateProfileAgeSecretPrompt_ov012_02187320
extern "C" ARM void UpdateProfileAgeSecretPrompt_ov012_02187320(Struct_ov012_02187320_3* profileMenu)
{
    Struct_ov012_02187320* messageWindow = GetMessageWindow_020421a0();
    int messageState = messageWindow->messageState_9a0_;
    if (messageState == 3)
        messageWindow->nextPageMarkerCounter_19ae_ = 0;
    if (profileMenu->step_1370_ == 0)
    {
#if defined(jpn)
        StartMessage_0204500c(messageWindow, FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 0xf), 0);
#else
        StartMessage_0204500c(messageWindow, FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, 0xf), 0, 0xe3);
#endif
        messageWindow->isOpen_998_ = 1;
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)profileMenu->windowManager_ac_, 1);
        profileMenu->step_1370_ = 10;
        return;
    }
    else if (profileMenu->step_1370_ == 1)
    {
        if (messageState == 0 || messageState == 3)
            profileMenu->step_1370_++;
        return;
    }
    else if (profileMenu->step_1370_ == 2)
    {
        profileMenu->isCursorShown_13a0_ = 0;
        profileMenu->cursorIndex_13f8_ = 0;
        SetNextTextWindowBGLayer_0205de24((TextWindowManager_0205de24_2*)profileMenu->windowManager_ac_, 0, 2);
        ConfigureProfileMenuCursors_ov023_021e6e60(profileMenu);
        func_ov012_02189f38((char*)profileMenu);
        PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 5, 0);
        profileMenu->step_1370_++;
        return;
    }
    else if (profileMenu->step_1370_ == 3)
    {
        profileMenu->isCursorShown_13a0_ = 1;
        profileMenu->cursorIndex_13f8_ = GetCursorIndex_0205d794((Struct_0205c570*)profileMenu->windowManager_ac_);
        int isAnswered = 0;
        if (IsProfileMenuConfirmPressed_ov023_021e6de4(profileMenu) || IsProfileMenuCancelPressed_ov023_021e6e20((ProfileMenu_ov012_02186a7c*)profileMenu))
        {
            RebuildProfileWindowText_ov012_02185bf0(profileMenu, profileMenu->activeWindowId_1371_, 1);
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            Struct_ov012_02187320_2* profile = inline_ov012_02187320(GameState::GetInstance());
            switch (profileMenu->cursorIndex_13f8_)
            {
                case 1:
                    profile->isAgeShown_3_7_ = 1;
                    break;
                case 0:
                    profile->isAgeShown_3_7_ = 0;
                    break;
            }
            if (IsProfileMenuCancelPressed_ov023_021e6e20((ProfileMenu_ov012_02186a7c*)profileMenu))
                profile->isAgeShown_3_7_ = 1;
#if defined(jpn)
            func_ov012_0218adac(profileMenu, 0, -1);
#else
    #if defined(jpn)
        func_ov012_0218adac(profileMenu, 0, -1);
#else
        func_ov012_0218adac(profileMenu, 0, -1, 0);
#endif
#endif
            isAnswered = 1;
        }
        if (!isAnswered)
            return;
        Struct_ov012_02187320* openMessageWindow = GetMessageWindow_020421a0();
        int isMessageClosed = openMessageWindow->isOpen_998_ == 0 ? 1 : 0;
        if (!isMessageClosed)
            ResetMessageWindow_02043204((char*)openMessageWindow);
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)profileMenu->windowManager_ac_, 1);
        profileMenu->step_1370_++;
        return;
    }
    else if (profileMenu->step_1370_ == 4)
    {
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
        profileMenu->activeWindowId_1371_ = 1;
        ConfigureProfileMenuCursors_ov023_021e6e60(profileMenu);
        func_ov012_0218943c(profileMenu);
        profileMenu->isCursorShown_13a0_ = 1;
        profileMenu->pressedArrowIndex_13a8_ = -1;
        profileMenu->arrowRepeatCount_13a9_ = 0;
        profileMenu->step_1370_ = 1;
        return;
    }
    else if (profileMenu->step_1370_ == 10 && messageWindow->isOpen_998_ == 0)
    {
        Struct_ov012_02187320_2* answeredProfile = inline_ov012_02187320(GameState::GetInstance());
        if (GetMessageChoice_020457e0(messageWindow) == 0)
            answeredProfile->isAgeShown_3_7_ = 0;
        else
            answeredProfile->isAgeShown_3_7_ = 1;
#if defined(jpn)
        func_ov012_0218adac(profileMenu, 0, -1);
#else
        func_ov012_0218adac(profileMenu, 0, -1, 0);
#endif
        CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)profileMenu->windowManager_ac_, 1);
        profileMenu->step_1370_ = 5;
    }
}
