#include <globaldefs.h>

#include "GameState/GameState.h"

extern int gSoundEffectManager_02108760;

struct YesNoWindow_020e28dc;
extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc* yesNoWindow);

struct YesNoWindow_020e263c_2;
extern "C" void UpdateYesNoWindow_020e263c(struct YesNoWindow_020e263c_2* yesNoWindow, int ticks);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);

struct Struct_020e29a8;
extern "C" void SetYesNoWindowDefaultCursor_020e29a8(struct Struct_020e29a8* yesNoWindow, int cursorIndex);

struct YesNoWindow_020e280c;
extern "C" void OpenYesNoWindow_020e280c(struct YesNoWindow_020e280c* yesNoWindow, void* objVRAMEnd);

extern "C" int GetYesNoWindowChoice_020e2918(signed char* yesNoWindow);

extern "C" int IsYesNoWindowCancelPressed_020e2984(struct YesNoWindow_020e28dc* yesNoWindow);

struct YesNoWindow_020e25e8;
extern "C" void CloseYesNoWindow_020e25e8(struct YesNoWindow_020e25e8* yesNoWindow);

// USA: RunChurchYesNoWindow_ov003_0215bf18
extern "C" ARM int RunChurchYesNoWindow_ov003_0215bf18(void* church, int defaultCursorIndex) {
    char* churchBytes = (char*)church;
    if (*(void**)(churchBytes + 0x570) != 0 && IsYesNoWindowOpen_020e28dc((struct YesNoWindow_020e28dc*)*(void**)(churchBytes + 0x570)) != 0) {
        GameState* gameState = GameState::GetInstance();
        int tickCount = gameState->GetTickCount();
        UpdateYesNoWindow_020e263c((struct YesNoWindow_020e263c_2*)*(void**)(churchBytes + 0x570), tickCount);
    }
    unsigned char step = *(unsigned char*)(churchBytes + 0x581);
    if (step == 0) {
        PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 5, 0);
        SetYesNoWindowDefaultCursor_020e29a8((struct Struct_020e29a8*)*(void**)(churchBytes + 0x570), (signed char)defaultCursorIndex);
        OpenYesNoWindow_020e280c((struct YesNoWindow_020e280c*)*(void**)(churchBytes + 0x570), (void*)-1);
        *(unsigned char*)(churchBytes + 0x581) = *(unsigned char*)(churchBytes + 0x581) + 1;
    }
    if (step == 1) {
        *(unsigned char*)(churchBytes + 0x59f) |= 1;
        int choice = GetYesNoWindowChoice_020e2918((signed char*)*(void**)(churchBytes + 0x570));
        if (choice >= 0) {
            *(unsigned char*)(churchBytes + 0x581) = 0;
            *(unsigned char*)(churchBytes + 0x59f) &= ~1;
            CloseYesNoWindow_020e25e8((struct YesNoWindow_020e25e8*)*(void**)(churchBytes + 0x570));
            return choice;
        }
        if (IsYesNoWindowCancelPressed_020e2984(*(struct YesNoWindow_020e28dc**)(churchBytes + 0x570))) {
            *(unsigned char*)(churchBytes + 0x581) = 0;
            *(unsigned char*)(churchBytes + 0x59f) &= ~1;
            CloseYesNoWindow_020e25e8((struct YesNoWindow_020e25e8*)*(void**)(churchBytes + 0x570));
            return -2;
        }
    }
    return -1;
}
