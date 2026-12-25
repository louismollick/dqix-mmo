#if defined(jpn)
#define func_ov012_0218432c func_ov012_021853a0
#define func_ov012_0218adac func_ov012_0218bba0
enum {
    Enum_ov012_02186fd8_4976 = 0x1340,
    Enum_ov012_02186fd8_5024 = 0x1368,
    Enum_ov012_02186fd8_172 = 0x90,
    Enum_ov012_02186fd8_5088 = 0x1438,
    Enum_ov012_02186fd8_4924 = 0x1314,
    Enum_ov012_02186fd8_22172 = 0x543c,
    Enum_ov012_02186fd8_5184 = 0x1498
};
#else
enum {
    Enum_ov012_02186fd8_4976 = 0x1370,
    Enum_ov012_02186fd8_5024 = 0x13a0,
    Enum_ov012_02186fd8_172 = 0xac,
    Enum_ov012_02186fd8_5088 = 0x13e0,
    Enum_ov012_02186fd8_4924 = 0x133c,
    Enum_ov012_02186fd8_22172 = 0x569c,
    Enum_ov012_02186fd8_5184 = 0x1440
};
#endif

#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

struct Struct_ov012_02186e38 {
    unsigned int unknown_0_;
    unsigned int unknown_4_0_ : 9;
    int locationId_5_1_ : 10;
    int unknown_6_3_ : 11;
    unsigned int unknown_7_6_ : 1;
    unsigned int unknown_7_7_ : 1;
};

static inline Struct_ov012_02186e38* inline_ov012_02186e38(GameState* arg0) {
    return (Struct_ov012_02186e38*)((char*)arg0 + Enum_ov012_02186fd8_22172);
}

extern "C" int func_ov012_0218432c(int arg0);
struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
extern "C" void ConfigureProfileMenuCursors_ov023_021e6e60(void* menu);
extern "C" void func_ov012_02189c44(char* arg0);
struct Struct_0205c570;
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);
extern "C" int IsProfileMenuConfirmPressed_ov023_021e6de4(char* menu);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
struct StringList_02072a68_2;
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);
#if defined(jpn)
extern "C" void func_ov012_0218adac(void*, int, int);
#else
extern "C" void func_ov012_0218adac(void* arg0, int arg1, int arg2, int arg3);
#endif
extern "C" void CloseProfileChoiceWindows_ov012_0218930c(void* profileMenu, int isSingleClose);
struct ProfileMenu_ov012_02186a7c;
extern "C" int IsProfileMenuCancelPressed_ov023_021e6e20(struct ProfileMenu_ov012_02186a7c* menu);
extern int gSoundEffectManager_02108760;

// USA: UpdateProfileContinentWindow_ov012_02186fd8
extern "C" ARM void UpdateProfileContinentWindow_ov012_02186fd8(char* profileMenu) {
    unsigned char step = *(unsigned char*)(profileMenu + Enum_ov012_02186fd8_4976);
    if (step == 0) {
        *(unsigned char*)(profileMenu + Enum_ov012_02186fd8_5024) = 0;
        int savedLocationIndex = func_ov012_0218432c(1);
        *(int*)(profileMenu + Enum_ov012_02186fd8_5088) = savedLocationIndex;
        if (savedLocationIndex < 0) {
            *(int*)(profileMenu + Enum_ov012_02186fd8_5088) = 0;
        }

        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(profileMenu + Enum_ov012_02186fd8_172), 0, 3);
        ConfigureProfileMenuCursors_ov023_021e6e60(profileMenu);
        func_ov012_02189c44(profileMenu);

        (*(unsigned char*)(profileMenu + Enum_ov012_02186fd8_4976))++;
        return;
    }
    if (step != 1) return;

    *(unsigned char*)(profileMenu + Enum_ov012_02186fd8_5024) = 1;
    int cursorIndex = GetCursorIndex_0205d794((struct Struct_0205c570*)(profileMenu + Enum_ov012_02186fd8_172));
    *(int*)(profileMenu + Enum_ov012_02186fd8_5088) = cursorIndex;

    if (IsProfileMenuConfirmPressed_ov023_021e6de4(profileMenu) != 0) {
        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);

        GameState* gameState = GameState::GetInstance();
        int stringId = (short)(*(int*)(profileMenu + Enum_ov012_02186fd8_5088) + 0x27d8);
        void* locationName = FindStringInList_02072a68((struct StringList_02072a68_2*)(profileMenu + Enum_ov012_02186fd8_4924), stringId);
        Struct_ov012_02186e38* profile = inline_ov012_02186e38(gameState);

        memset(profileMenu + Enum_ov012_02186fd8_5184, 0, 0x40);
        memcpy(profileMenu + Enum_ov012_02186fd8_5184, locationName, strlen((char*)locationName));

        profile->locationId_5_1_ = *(int*)(profileMenu + Enum_ov012_02186fd8_5088) + 0xc8;

#if defined(jpn)
        func_ov012_0218adac(profileMenu, 0, -1);
#else
        func_ov012_0218adac(profileMenu, 0, -1, 0);
#endif
        CloseProfileChoiceWindows_ov012_0218930c(profileMenu, 0);
    } else {
        if (IsProfileMenuCancelPressed_ov023_021e6e20((struct ProfileMenu_ov012_02186a7c*)profileMenu) != 0) {
            CloseProfileChoiceWindows_ov012_0218930c(profileMenu, 1);
        }
    }
}
