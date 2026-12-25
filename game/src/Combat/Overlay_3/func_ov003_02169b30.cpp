#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov003_02169b30_1257 = 0x4e5 };
enum { Enum_ov003_02169b30_228 = 0xe0 };
enum { Enum_ov003_02169b30_1439 = 0x59b };
enum { Enum_ov003_02169b30_1261 = 0x4e9 };
enum { Enum_ov003_02169b30_1258 = 0x4e6 };
#else
enum { Enum_ov003_02169b30_1257 = 0x4e9 };
enum { Enum_ov003_02169b30_228 = 0xe4 };
enum { Enum_ov003_02169b30_1439 = 0x59f };
enum { Enum_ov003_02169b30_1261 = 0x4ed };
enum { Enum_ov003_02169b30_1258 = 0x4ea };
#endif


extern "C" void func_ov003_02169594(void* arg0);
extern "C" int func_ov003_0216950c(void* arg0);
extern "C" void func_ov003_0216a974(void* arg0, int arg1, int arg2);
extern "C" void RefreshBankWindows_ov003_0216aa28(void* bank);

extern "C" void EnableTouchMenuCursor_0205cef8(void* windowManager);
extern "C" void EnableKeyMenuCursor_0205cf04(void* windowManager);
extern "C" void DisableTouchMenuCursor_0205cf10(void* windowManager);

struct TextWindowManager_0205cf1c;
extern "C" void DisableKeyMenuCursor_0205cf1c(struct TextWindowManager_0205cf1c* windowManager);

struct Struct_0205c570;
extern "C" int GetCursorIndex_0205d794(struct Struct_0205c570* windowManager);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

extern "C" int func_ov003_02169554(void* arg0);

extern int gSoundEffectManager_02108760;

// USA: RunBankMenu_ov003_02169b30
extern "C" ARM int RunBankMenu_ov003_02169b30(void* bank) {
    char* bankBytes = (char*)bank;
    unsigned char step = *(unsigned char*)(bankBytes + Enum_ov003_02169b30_1257);
    if (step == 0) {
        func_ov003_02169594(bankBytes);
        EnableTouchMenuCursor_0205cef8(bankBytes + Enum_ov003_02169b30_228);
        EnableKeyMenuCursor_0205cf04(bankBytes + Enum_ov003_02169b30_228);
        *(unsigned char*)(bankBytes + Enum_ov003_02169b30_1257) = *(unsigned char*)(bankBytes + Enum_ov003_02169b30_1257) + 1;
    } else if (step == 1) {
        *(unsigned char*)(bankBytes + Enum_ov003_02169b30_1439) |= 1;
        int cursorIndex = GetCursorIndex_0205d794((struct Struct_0205c570*)(bankBytes + Enum_ov003_02169b30_228));
        *(unsigned char*)(bankBytes + Enum_ov003_02169b30_1261) = (unsigned char)cursorIndex;
        if (func_ov003_0216950c(bankBytes) != 0) {
            func_ov003_0216a974(bankBytes, 1, 1);
            *(unsigned char*)(bankBytes + Enum_ov003_02169b30_1439) &= ~1;
            RefreshBankWindows_ov003_0216aa28(bankBytes);
            *(unsigned char*)(bankBytes + Enum_ov003_02169b30_1258) = 0;
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
            DisableTouchMenuCursor_0205cf10(bankBytes + Enum_ov003_02169b30_228);
            DisableKeyMenuCursor_0205cf1c((struct TextWindowManager_0205cf1c*)(bankBytes + Enum_ov003_02169b30_228));
            *(unsigned char*)(bankBytes + Enum_ov003_02169b30_1257) = 0;
            return *(signed char*)(bankBytes + Enum_ov003_02169b30_1261);
        } else {
            if (func_ov003_02169554(bankBytes) != 0) {
                *(unsigned char*)(bankBytes + Enum_ov003_02169b30_1439) &= ~1;
                DisableTouchMenuCursor_0205cf10(bankBytes + Enum_ov003_02169b30_228);
                DisableKeyMenuCursor_0205cf1c((struct TextWindowManager_0205cf1c*)(bankBytes + Enum_ov003_02169b30_228));
                *(unsigned char*)(bankBytes + Enum_ov003_02169b30_1257) = 0;
                return -2;
            }
        }
    }
    return -1;
}
