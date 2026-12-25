#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Cache.h"
#include "std_library_functions.h"
#include "Graphics/OBJSpriteSet.h"


struct BGControlSave_02074bd0;
extern "C" void RestoreMainBGControl_02074bd0(struct BGControlSave_02074bd0* save);

struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0* windowManager, int isAll);

struct TextWindowManager_0205d1e0;
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(struct TextWindowManager_0205d1e0* windowManager);

struct TextWindowManager_0205d274;
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(struct TextWindowManager_0205d274* windowManager);

struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(struct TextWindowManager_0205d2bc* windowManager);

extern "C" void ResetTextWindowManager_0205d048(void* windowManager);

extern "C" void LoadToMainBG1CharacterData(int arg0, int arg1, unsigned int arg2);

// USA: CloseGuestList_ov003_021700dc
extern "C" ARM void CloseGuestList_ov003_021700dc(void* guestList) {
    ((OBJSpriteSet*)((char*)guestList + 0x68))->Destroy();
    if (((SafeAllocator*)((char*)guestList + 0xbc))->GetSignedAllocator() != 0) {
        ((SafeAllocator*)((char*)guestList + 0xbc))->Destroy();
    }
    RestoreMainBGControl_02074bd0((struct BGControlSave_02074bd0*)((char*)guestList + 0x48));
    unsigned int* displayControl = (unsigned int*)0x4000000;
    *displayControl = (*displayControl & ~0x1f00) | (*(int*)((char*)guestList + 0x5c) << 8);
    void* windowManager = *(void**)((char*)guestList + 0x3c);
    if (windowManager != 0) {
        CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)windowManager, 1);
        windowManager = *(void**)((char*)guestList + 0x3c);
        ClearTextWindowManagerBGScreenData_0205d1e0((struct TextWindowManager_0205d1e0*)windowManager);
        windowManager = *(void**)((char*)guestList + 0x3c);
        FlushTextWindowManagerBGScreenData_0205d274((struct TextWindowManager_0205d274*)windowManager);
        windowManager = *(void**)((char*)guestList + 0x3c);
        CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((struct TextWindowManager_0205d2bc*)windowManager);
        windowManager = *(void**)((char*)guestList + 0x3c);
        ResetTextWindowManager_0205d048(windowManager);
    }
    *(void**)((char*)guestList + 0x3c) = 0;
    void* characterData = *(void**)((char*)guestList + 0x14);
    memset(characterData, 0, 0x20);
    characterData = *(void**)((char*)guestList + 0x14);
    CleanInvalidateCacheRange((const void*)(characterData), 0x20);
    characterData = *(void**)((char*)guestList + 0x14);
    LoadToMainBG1CharacterData((int)characterData, 0, 0x20);
    *(unsigned short*)0x4000050 = 0;
}
