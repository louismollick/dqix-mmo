#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "NitroSDK/Cache.h"

#if defined(jpn)
enum { Enum_ov003_02168324_204 = 0xc8 };
enum { Enum_ov003_02168324_228 = 0xe0 };
enum { Enum_ov003_02168324_728 = 0x228 };
enum { Enum_ov003_02168324_732 = 0x22c };
enum { Enum_ov003_02168324_736 = 0x230 };
enum { Enum_ov003_02168324_1252 = 0x4e0 };
#else
enum { Enum_ov003_02168324_204 = 0xcc };
enum { Enum_ov003_02168324_228 = 0xe4 };
enum { Enum_ov003_02168324_728 = 0x2d8 };
enum { Enum_ov003_02168324_732 = 0x2dc };
enum { Enum_ov003_02168324_736 = 0x2e0 };
enum { Enum_ov003_02168324_1252 = 0x4e4 };
#endif

extern "C" int GetFontLoader_02094a00(void);
extern "C" void CancelFontLoad_02094ab0(void);
struct BGControlSave_02074bd0;
extern "C" void RestoreMainBGControl_02074bd0(struct BGControlSave_02074bd0* save);
struct TextWindowManager_0205d1e0;
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(TextWindowManager_0205d1e0*);
struct TextWindowManager_0205d274;
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(TextWindowManager_0205d274*);
struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(TextWindowManager_0205d2bc*);
extern "C" void ResetTextWindowManager_0205d048(void* windowManager);
extern "C" int LoadToMainBG1CharacterData(int arg0, int arg1, unsigned int arg2);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void CloseMessageWindow_02043124(void* window);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void* __clear(void* arg0, int arg1);

// USA: CloseBank_ov003_02168324
extern "C" ARM void CloseBank_ov003_02168324(char* bank) {
    GetFontLoader_02094a00();
    CancelFontLoad_02094ab0();

    int* displayControl = (int*)0x4000000;
    *displayControl = (*displayControl & ~0x1f00) | 0x100;
    *(short*)((char*)displayControl + 0x50) = 0;
    RestoreMainBGControl_02074bd0((struct BGControlSave_02074bd0*)(bank + Enum_ov003_02168324_204));

    ClearTextWindowManagerBGScreenData_0205d1e0((TextWindowManager_0205d1e0*)(bank + Enum_ov003_02168324_228));
    FlushTextWindowManagerBGScreenData_0205d274((TextWindowManager_0205d274*)(bank + Enum_ov003_02168324_228));
    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc*)(bank + Enum_ov003_02168324_228));
    ResetTextWindowManager_0205d048(bank + Enum_ov003_02168324_228);

    memset(*(void**)(bank + 0x7c), 0, 0x20);
    CleanInvalidateCacheRange((const void*)(*(void**)(bank + 0x7c)), 0x20);
    LoadToMainBG1CharacterData((int)*(void**)(bank + 0x7c), 0, 0x20);

    void* messageWindow = (void*)GetMessageWindow_020421a0();
    CloseMessageWindow_02043124(messageWindow);
    ResetMessageWindow_02043204((char*)messageWindow);
    *(int*)((char*)messageWindow + Enum_ov003_02168324_728) = 0;
    *(int*)((char*)messageWindow + Enum_ov003_02168324_732) = 0;
    *(int*)((char*)messageWindow + Enum_ov003_02168324_736) = 0;
    *(int*)(bank + Enum_ov003_02168324_1252) = 0;

    SafeAllocator* allocators[6];
    __clear(allocators, sizeof(allocators));
    allocators[0] = (SafeAllocator*)(bank + 0x50);
    allocators[1] = (SafeAllocator*)(bank + 0x3c);
    allocators[2] = (SafeAllocator*)(bank + 0x28);
    allocators[3] = (SafeAllocator*)(bank + 0x14);
    allocators[4] = (SafeAllocator*)bank;

    for (int i = 0; allocators[i] != NULL; i++) {
        if (allocators[i]->GetSignedAllocator() != NULL) {
            allocators[i]->Destroy();
        }
    }
}
