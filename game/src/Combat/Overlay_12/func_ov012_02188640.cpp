#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

struct Struct_ov012_02188640 {
    unsigned int unknown_0_0_ : 12;
    unsigned int unknown_1_4_ : 4;
    unsigned int unknown_2_0_ : 5;
    unsigned int unknown_2_5_ : 4;
    unsigned int unknown_3_1_ : 1;
    unsigned int unknown_3_2_ : 1;
    unsigned int unknown_3_3_ : 1;
    unsigned int unknown_3_4_ : 1;
    unsigned int isTitleSet_3_5_ : 1;
    unsigned int isVocationTitle_3_6_ : 1;
    unsigned int unknown_3_7_ : 1;
    unsigned int unknown_4_0_ : 9;
    int unknown_5_1_ : 10;
    int titleId_6_3_ : 11;
    int unknown_7_6_ : 1;
    unsigned int unknown_7_7_ : 1;
};
struct StringList_02072a68_2;
struct SoundEffectManager_02108760;
struct ProfileMenu_ov012_02186a7c;
struct TextWindowManager_0205de24_2;
struct Struct_0205c570;
extern "C" void SetNextTextWindowBGLayer_0205de24(TextWindowManager_0205de24_2*, unsigned char, unsigned char);
extern "C" void ConfigureProfileMenuCursors_ov023_021e6e60(void*);
extern "C" void func_ov012_0218a574(char*);
extern "C" int GetCursorIndex_0205d794(Struct_0205c570*);
extern "C" int func_ov023_021e6448(void*);
extern "C" int IsProfileMenuConfirmPressed_ov023_021e6de4(void*);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760*, int, int);
extern "C" void func_0202ae18();
extern "C" int GetStoryChapter_0201079c(char*);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2*, int);
extern "C" void func_ov012_0218bba0(void*, int, int);
extern "C" void CloseProfileChoiceWindows_ov012_0218930c(void*, int);
extern "C" int IsProfileMenuCancelPressed_ov023_021e6e20(ProfileMenu_ov012_02186a7c*);
extern "C" char gSoundEffectManager_02108760[];

static inline Struct_ov012_02188640* inline_ov012_02188640(GameState* arg0) {
    return (Struct_ov012_02188640*)((char*)arg0 + 0x543c);
}

extern "C" ARM void UpdateProfileOccupationWindow_ov012_02188640(char* profileMenu) {
    if (*(unsigned char*)(profileMenu + 0x1340) == 0) {
        *(unsigned char*)(profileMenu + 0x1368) = 0;
        GameState* gameState = GameState::GetInstance();
        Struct_ov012_02188640* savedProfile = inline_ov012_02188640(gameState);
        unsigned int occupationIndex;
        if (!savedProfile->isVocationTitle_3_6_ && savedProfile->titleId_6_3_ >= 800 && savedProfile->titleId_6_3_ < 860)
            occupationIndex = savedProfile->titleId_6_3_ - 799;
        else
            occupationIndex = 0;
        *(unsigned int*)(profileMenu + 0x1444) = occupationIndex;
        SetNextTextWindowBGLayer_0205de24((TextWindowManager_0205de24_2*)(profileMenu + 0x90), 0, 3);
        ConfigureProfileMenuCursors_ov023_021e6e60(profileMenu);
        func_ov012_0218a574(profileMenu);
        ++*(unsigned char*)(profileMenu + 0x1340);
        return;
    } else if (*(unsigned char*)(profileMenu + 0x1340) == 1) {
        *(unsigned char*)(profileMenu + 0x1368) = 1;
        *(int*)(profileMenu + 0x1444) = GetCursorIndex_0205d794((Struct_0205c570*)(profileMenu + 0x90));
        if (func_ov023_021e6448(profileMenu))
            *(int*)(profileMenu + 0x1444) = GetCursorIndex_0205d794((Struct_0205c570*)(profileMenu + 0x90));
        if (IsProfileMenuConfirmPressed_ov023_021e6de4(profileMenu)) {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            Struct_ov012_02188640* profile = inline_ov012_02188640(GameState::GetInstance());
            GameState* confirmGameState = GameState::GetInstance();
            func_0202ae18();
            if (*(int*)(profileMenu + 0x1444) == 0) {
                char* memberData = *(char**)((char*)confirmGameState->GetProtagonist() + 0x144);
                int vocation = *(int*)(memberData + 0x8b8);
                profile->isVocationTitle_3_6_ = 1;
                profile->titleId_6_3_ = vocation + 700;
                if (GetStoryChapter_0201079c((char*)confirmGameState) == 1)
                    profile->titleId_6_3_ = 713;
            } else {
                profile->titleId_6_3_ = *(int*)(profileMenu + 0x1444) + 799;
                profile->isVocationTitle_3_6_ = 0;
            }
            const char* titleName = FindStringInList_02072a68((StringList_02072a68_2*)(profileMenu + 0x1314), (short)(profile->titleId_6_3_ + 20000));
            memset(profileMenu + 0x1458, 0, 0x40);
            memcpy(profileMenu + 0x1458, titleName, strlen(titleName));
            profile->isTitleSet_3_5_ = 1;
            func_ov012_0218bba0(profileMenu, 0, -1);
            CloseProfileChoiceWindows_ov012_0218930c(profileMenu, 0);
            return;
        }
        if (IsProfileMenuCancelPressed_ov023_021e6e20((ProfileMenu_ov012_02186a7c*)profileMenu))
            CloseProfileChoiceWindows_ov012_0218930c(profileMenu, 1);
        return;
    }
}

#else
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

struct Struct_ov012_02188640_2
{
    unsigned int unknown_0_0_ : 12;
    unsigned int unknown_1_4_ : 4;
    unsigned int unknown_2_0_ : 5;
    unsigned int unknown_2_5_ : 4;
    unsigned int unknown_3_1_ : 1;
    unsigned int unknown_3_2_ : 1;
    unsigned int unknown_3_3_ : 1;
    unsigned int unknown_3_4_ : 1;
    unsigned int isTitleSet_3_5_ : 1;
    unsigned int isVocationTitle_3_6_ : 1;
    unsigned int unknown_3_7_ : 1;
    unsigned int unknown_4_0_ : 9;
    int unknown_5_1_ : 10;
    int titleId_6_3_ : 11;
    int unknown_7_6_ : 1;
    unsigned int unknown_7_7_ : 1;
};

struct Struct_ov012_02188640_3
{
    short unknown_0_[10];
    unsigned char gender_14_0_ : 1;
    unsigned char unknown_14_1_ : 3;
    unsigned char unknown_14_4_ : 4;
    char unknown_15_[0x1c - 0x15];
};

struct Struct_ov012_02188640_4
{
    char unknown_0_[0x488];
    Struct_ov012_02188640_3 appearance_488_;
    char unknown_4a4_[0x950 - 0x4a4];
    int vocation_950_;
};

struct Struct_ov012_02188640_5
{
    char unknown_0_[0x150];
    Struct_ov012_02188640_4* pPartyMemberData_150_;
};

struct Struct_ov012_02188640_6
{
    char unknown_0_[0xac];
    char windowManager_ac_[0x133c - 0xac];
    char stringList_133c_[0x1370 - 0x133c];
    unsigned char step_1370_;
    unsigned char unknown_1371_;
    char unknown_1372_[0x13a0 - 0x1372];
    unsigned char isCursorShown_13a0_;
    char unknown_13a1_[0x13d8 - 0x13a1];
    int cursorIndices_13d8_[6];
    char unknown_13f0_[0x1400 - 0x13f0];
    char titleText_1400_[0x40];
};

struct StringList_02072a68_2;
struct SoundEffectManager_02108760;
struct ProfileMenu_ov012_02186a7c;
struct TextWindowManager_0205de24_2;
struct Struct_0205c570;

extern "C" void SetNextTextWindowBGLayer_0205de24(TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
extern "C" void ConfigureProfileMenuCursors_ov023_021e6e60(Struct_ov012_02188640_6* menu);
extern "C" void func_ov012_0218a574(char* arg0);
extern "C" int GetCursorIndex_0205d794(Struct_0205c570* windowManager);
extern "C" int func_ov023_021e6448(Struct_ov012_02188640_6* arg0);
extern "C" int IsProfileMenuConfirmPressed_ov023_021e6de4(Struct_ov012_02188640_6* menu);
extern "C" void PlaySoundEffect_0205eaa0(SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern "C" void func_0202ae18();
extern "C" int GetStoryChapter_0201079c(char* gameState);
extern "C" const char* FindStringInList_02072a68(StringList_02072a68_2* stringList, int stringId);
extern "C" void func_ov012_0218adac(Struct_ov012_02188640_6* arg0, int arg1, int arg2, int arg3);
extern "C" void CloseProfileChoiceWindows_ov012_0218930c(Struct_ov012_02188640_6* profileMenu, int isSingleClose);
extern "C" int IsProfileMenuCancelPressed_ov023_021e6e20(ProfileMenu_ov012_02186a7c* menu);

extern "C" char gSoundEffectManager_02108760[];

static inline Struct_ov012_02188640_2* inline_ov012_02188640_2(GameState* arg0)
{
    return (Struct_ov012_02188640_2*)((char*)arg0 + 0x569c);
}

// USA: UpdateProfileOccupationWindow_ov012_02188640
extern "C" ARM void UpdateProfileOccupationWindow_ov012_02188640(Struct_ov012_02188640_6* profileMenu)
{
    if (profileMenu->step_1370_ == 0)
    {
        profileMenu->isCursorShown_13a0_ = 0;
        GameState* gameState = GameState::GetInstance();
        unsigned int occupationIndex;
        if (!inline_ov012_02188640_2(gameState)->isVocationTitle_3_6_)
        {
            int titleId = inline_ov012_02188640_2(gameState)->titleId_6_3_;
            if (titleId >= 800 && titleId < 900)
            {
                occupationIndex = titleId - 799;
                goto found;
            }
            if (titleId >= 900 && titleId < 1000)
            {
                occupationIndex = titleId - 899;
                goto found;
            }
        }
        occupationIndex = 0;
    found:
        profileMenu->cursorIndices_13d8_[5] = occupationIndex;
        SetNextTextWindowBGLayer_0205de24((TextWindowManager_0205de24_2*)profileMenu->windowManager_ac_, 0, 3);
        ConfigureProfileMenuCursors_ov023_021e6e60(profileMenu);
        func_ov012_0218a574((char*)profileMenu);
        profileMenu->step_1370_++;
        return;
    }
    else if (profileMenu->step_1370_ == 1)
    {
        profileMenu->isCursorShown_13a0_ = 1;
        profileMenu->cursorIndices_13d8_[5] = GetCursorIndex_0205d794((Struct_0205c570*)profileMenu->windowManager_ac_);
        if (func_ov023_021e6448(profileMenu))
            profileMenu->cursorIndices_13d8_[5] = GetCursorIndex_0205d794((Struct_0205c570*)profileMenu->windowManager_ac_);
        if (IsProfileMenuConfirmPressed_ov023_021e6de4(profileMenu))
        {
            PlaySoundEffect_0205eaa0((SoundEffectManager_02108760*)gSoundEffectManager_02108760, 1, 0);
            Struct_ov012_02188640_2* profile = inline_ov012_02188640_2(GameState::GetInstance());
            GameState* confirmGameState = GameState::GetInstance();
            func_0202ae18();
            Struct_ov012_02188640_5* protagonist = (Struct_ov012_02188640_5*)confirmGameState->GetProtagonist();
            if (profileMenu->cursorIndices_13d8_[5] == 0)
            {
                Struct_ov012_02188640_4* memberData = protagonist->pPartyMemberData_150_;
                int vocationTitleBaseId = 0x50dc;
                if (memberData->appearance_488_.gender_14_0_ == 1)
                    vocationTitleBaseId = 0x510e;
                int vocation = memberData->vocation_950_;
                profile->isVocationTitle_3_6_ = 1;
                profile->titleId_6_3_ = vocationTitleBaseId + vocation - 0x4e20;
                if (GetStoryChapter_0201079c((char*)confirmGameState) == 1)
                    profile->titleId_6_3_ = vocationTitleBaseId + 13 - 0x4e20;
            }
            else
            {
                int occupationTitleBaseId = 0x5140;
                if (protagonist->pPartyMemberData_150_->appearance_488_.gender_14_0_ == 1)
                    occupationTitleBaseId = 0x51a4;
                profile->titleId_6_3_ = occupationTitleBaseId + profileMenu->cursorIndices_13d8_[5] - 0x4e21;
                profile->isVocationTitle_3_6_ = 0;
            }
            const char* titleName = FindStringInList_02072a68((StringList_02072a68_2*)profileMenu->stringList_133c_, (short)(profile->titleId_6_3_ + 20000));
            memset(profileMenu->titleText_1400_, 0, sizeof(profileMenu->titleText_1400_));
            memcpy(profileMenu->titleText_1400_, titleName, strlen(titleName));
            profile->isTitleSet_3_5_ = 1;
            func_ov012_0218adac(profileMenu, 0, -1, 0);
            CloseProfileChoiceWindows_ov012_0218930c(profileMenu, 0);
            return;
        }
        if (IsProfileMenuCancelPressed_ov023_021e6e20((ProfileMenu_ov012_02186a7c*)profileMenu))
            CloseProfileChoiceWindows_ov012_0218930c(profileMenu, 1);
        return;
    }
}

#endif
