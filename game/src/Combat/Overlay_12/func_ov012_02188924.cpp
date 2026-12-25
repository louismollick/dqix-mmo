#if defined(jpn)
#define R(j,u) (j)
#define func_ov012_0218a7a0 func_ov012_0218b234
#define func_ov012_0218adac func_ov012_0218bba0
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#if defined(jpn)
#define func_ov012_02184384 func_ov012_021853f8
#endif
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "Resource/StringList.h"

extern "C" int func_ov012_02184384(void* arg0, int arg1);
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
#if defined(jpn)
#define func_ov012_0218a7a0 func_ov012_0218b234
extern "C" void func_ov012_0218a7a0(char* arg0);
#else
extern "C" void func_ov012_0218a7a0(char* arg0);
#endif

struct TextWindowManager_0205de24_2;
extern "C" void SetNextTextWindowBGLayer_0205de24(struct TextWindowManager_0205de24_2* windowManager, unsigned char isSubScreen, unsigned char bgIndex);
struct Struct_0205c570;
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);
struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern int gSoundEffectManager_02108760;
struct Struct_0201099c_3;

struct Struct_ov012_02188924 { unsigned short unknown_0_0_ : 5; unsigned short accoladeCount_0_5_ : 11; };

// USA: UpdateProfileAccoladeWindow_ov012_02188924
extern "C" ARM void UpdateProfileAccoladeWindow_ov012_02188924(char* profileMenu) {
    int step = *(unsigned char*)(profileMenu + R(0x1340,0x1370));
    if (step == 0) {
        *(unsigned char*)(profileMenu + R(0x1368,0x13a0)) = 0;
        int accoladeCount = ((struct Struct_ov012_02188924*)(profileMenu + R(0x1400,0x1300) + R(0x1c,0xc4)))->accoladeCount_0_5_;
        void* accoladeIds = *(void**)(profileMenu + 0x1000 + R(0x420,0x3c8));
        int currentTitleIndex = func_ov012_02184384(accoladeIds, accoladeCount);
        *(int*)(profileMenu + 0x1000 + R(0x448,0x3f0)) = currentTitleIndex;
        if (currentTitleIndex < 0) {
            *(int*)(profileMenu + 0x1000 + R(0x448,0x3f0)) = 0;
        }
        SetNextTextWindowBGLayer_0205de24((struct TextWindowManager_0205de24_2*)(profileMenu + R(0x90,0xac)), 0, 3);
        ConfigureProfileMenuCursors_ov023_021e6e60(profileMenu);
        func_ov012_0218a7a0(profileMenu);
        (*(unsigned char*)(profileMenu + R(0x1340,0x1370)))++;
        return;
    }
    if (step != 1) return;
    *(unsigned char*)(profileMenu + R(0x1368,0x13a0)) = 1;
    *(int*)(profileMenu + R(0x1448,0x13f0)) = GetCursorIndex_0205d794((struct Struct_0205c570*)(profileMenu + R(0x90,0xac)));
    if (func_ov023_021e6448(profileMenu)) {
        *(int*)(profileMenu + R(0x1448,0x13f0)) = GetCursorIndex_0205d794((struct Struct_0205c570*)(profileMenu + R(0x90,0xac)));
    }
    if (IsProfileMenuConfirmPressed_ov023_021e6de4(profileMenu)) {
        short* shownAccoladeIds = *(short**)(profileMenu + 0x1000 + R(0x420,0x3c8));
        int cursorIndex = *(int*)(profileMenu + 0x1000 + R(0x448,0x3f0));
        short accoladeId = shownAccoladeIds[cursorIndex];
        struct Struct_0201099c_3* stringList = (struct Struct_0201099c_3*)(profileMenu + R(0x131c,0x1344));
        char* accoladeName = (char*)((int)((StringList*)(stringList))->GetString(accoladeId));
        if (!accoladeName) return;
        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
        memset(profileMenu + R(0x1458,0x1400), 0, 0x40);
        memcpy(profileMenu + R(0x1458,0x1400), accoladeName, strlen(accoladeName));
        GameState* gameState = GameState::GetInstance();
        char* profile = (char*)gameState + R(0x3c,0x29c) + 0x5400;
        int titleWord = *(int*)(profile + 0x4);
        int chosenIndex = *(int*)(profileMenu + 0x1000 + R(0x448,0x3f0));
        unsigned short* selectableTitleIds = *(unsigned short**)(profileMenu + 0x1000 + R(0x420,0x3c8));
        unsigned int titleId = selectableTitleIds[chosenIndex];
        *(int*)(profile + 0x4) = (titleWord & 0xc007ffff) | ((titleId & 0x7ff) << 19);
        int profileFlags = *(int*)((char*)gameState + 0x5000 + R(0x43c,0x69c));
        profileFlags = (profileFlags & ~0x40000000) | 0x20000000;
        *(int*)((char*)gameState + 0x5000 + R(0x43c,0x69c)) = profileFlags;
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
