#if defined(jpn)
#define R(j,u) (j)
#define data_ov009_0218ac04 data_ov009_0218bb6c
#define data_ov013_02187d94 data_ov013_02188cd0
#define func_ov012_0218adac func_ov012_0218bba0
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#if defined(jpn)
#define func_ov012_0218432c func_ov012_021853a0
#endif
#include "std_library_functions.h"
#include "GameState/GameState.h"

extern "C" int func_ov012_0218432c(int arg0);
extern "C" void ConfigureProfileMenuCursors_ov023_021e6e60(void* menu);
extern "C" int func_ov023_021e6448(void* arg0);
extern "C" int IsProfileMenuConfirmPressed_ov023_021e6de4(char* menu);
struct ProfileMenu_ov012_02186a7c { char unknown_0_[R(0x90,0xac)]; };
extern "C" int IsProfileMenuCancelPressed_ov023_021e6e20(struct ProfileMenu_ov012_02186a7c* menu);
#if defined(jpn)
extern "C" void func_ov012_0218adac(void* arg0, int arg1, int arg2);
#else
extern "C" void func_ov012_0218adac(void* arg0, int arg1, int arg2, int arg3);
#endif
extern "C" void CloseProfileChoiceWindows_ov012_0218930c(void* profileMenu, int isSingleClose);
extern "C" void func_ov012_02189d68(char* arg0);

struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
struct Struct_0205c570;
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern int gSoundEffectManager_02108760;
struct StringList_02072a68_2;
extern "C" void* FindStringInList_02072a68(struct StringList_02072a68_2* stringList, int stringId);

struct Struct_ov012_02187158 { unsigned short dqLocationCount_0_0_ : 5; unsigned short unknown_0_5_ : 11; };

// USA: UpdateProfileDQLocationWindow_ov012_02187158
extern "C" ARM void UpdateProfileDQLocationWindow_ov012_02187158(char* profileMenu) {
    int step = *(unsigned char*)(profileMenu + R(0x1340,0x1370));
    if (step == 0) {
        *(unsigned char*)(profileMenu + R(0x1368,0x13a0)) = 0;
        *(int*)(profileMenu + R(0x143c,0x13e4)) = 0;
        int savedLocationId = func_ov012_0218432c(2);
        int i;
        for (i = 0; i < ((struct Struct_ov012_02187158*)(profileMenu + R(0x1400,0x1300) + R(0x1c,0xc4)))->dqLocationCount_0_0_; i++) {
            if (savedLocationId == (*(signed char**)(profileMenu + 0x1000 + R(0x418,0x3c0)))[i]) {
                *(int*)(profileMenu + 0x1000 + R(0x43c,0x3e4)) = i;
                break;
            }
        }
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(profileMenu + R(0x90,0xac)), 0, 3);
        ConfigureProfileMenuCursors_ov023_021e6e60(profileMenu);
        func_ov012_02189d68(profileMenu);
        (*(unsigned char*)(profileMenu + R(0x1340,0x1370)))++;
        return;
    }
    if (step != 1) return;
    *(unsigned char*)(profileMenu + R(0x1368,0x13a0)) = 1;
    *(int*)(profileMenu + R(0x143c,0x13e4)) = GetCursorIndex_0205d794((struct Struct_0205c570*)(profileMenu + R(0x90,0xac)));
    if (func_ov023_021e6448(profileMenu)) {
        *(int*)(profileMenu + R(0x143c,0x13e4)) = GetCursorIndex_0205d794((struct Struct_0205c570*)(profileMenu + R(0x90,0xac)));
    }
    if (IsProfileMenuConfirmPressed_ov023_021e6de4(profileMenu)) {
        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
        GameState* gameState = GameState::GetInstance();
        int locationId = (*(signed char**)(profileMenu + 0x1000 + R(0x418,0x3c0)))[*(int*)(profileMenu + 0x1000 + R(0x43c,0x3e4))];
        short stringId = (short)(locationId + 0x2710);
        char* locationName = (char*)FindStringInList_02072a68((struct StringList_02072a68_2*)(profileMenu + R(0x1314,0x133c)), stringId);
        char* profile = (char*)gameState + R(0x3c,0x29c) + 0x5400;
        memset(profileMenu + R(0x1498,0x1440), 0, 0x40);
        memcpy(profileMenu + R(0x1498,0x1440), locationName, strlen(locationName));
        int profileBits = *(int*)(profile + 0x4);
        *(int*)(profile + 0x4) = (profileBits & 0xfff801ff) | ((locationId & 0x3ff) << 9);
#if defined(jpn)
        func_ov012_0218adac(profileMenu, 0, -1);
#else
        func_ov012_0218adac(profileMenu, 0, -1, 0);
#endif
        CloseProfileChoiceWindows_ov012_0218930c(profileMenu, 0);
        return;
    }
    if (IsProfileMenuCancelPressed_ov023_021e6e20((struct ProfileMenu_ov012_02186a7c*)profileMenu)) {
        CloseProfileChoiceWindows_ov012_0218930c(profileMenu, 1);
    }
}
