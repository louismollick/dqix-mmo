#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "NitroSDK/Cache.h"

#if defined(jpn)
enum { Enum_ov003_0215c800_128 = 0x98 };
enum { Enum_ov003_0215c800_152 = 0xb0 };
enum { Enum_ov003_0215c800_124 = 0x94 };
enum { Enum_ov003_0215c800_1009 = 0x409 };
enum { Enum_ov003_0215c800_728 = 0x228 };
enum { Enum_ov003_0215c800_732 = 0x22c };
enum { Enum_ov003_0215c800_736 = 0x230 };
enum { Enum_ov003_0215c800_948 = 0x3cc };
enum { Enum_ov003_0215c800_852 = 0x36c };
#else
enum { Enum_ov003_0215c800_128 = 0x80 };
enum { Enum_ov003_0215c800_152 = 0x98 };
enum { Enum_ov003_0215c800_124 = 0x7c };
enum { Enum_ov003_0215c800_1009 = 0x3f1 };
enum { Enum_ov003_0215c800_728 = 0x2d8 };
enum { Enum_ov003_0215c800_732 = 0x2dc };
enum { Enum_ov003_0215c800_736 = 0x2e0 };
enum { Enum_ov003_0215c800_948 = 0x3b4 };
enum { Enum_ov003_0215c800_852 = 0x354 };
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

// USA: CloseInn_ov003_0215c800
extern "C" ARM void CloseInn_ov003_0215c800(char* inn) {
    GetFontLoader_02094a00();
    CancelFontLoad_02094ab0();

    int* mainDisplayControl = (int*)0x4000000;
    *mainDisplayControl = (*mainDisplayControl & ~0x1f00) | 0x100;
    *(short*)((char*)mainDisplayControl + 0x50) = 0;
    RestoreMainBGControl_02074bd0((struct BGControlSave_02074bd0*)(inn + Enum_ov003_0215c800_128));

    ClearTextWindowManagerBGScreenData_0205d1e0((TextWindowManager_0205d1e0*)(inn + Enum_ov003_0215c800_152));
    FlushTextWindowManagerBGScreenData_0205d274((TextWindowManager_0205d274*)(inn + Enum_ov003_0215c800_152));
    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc*)(inn + Enum_ov003_0215c800_152));
    ResetTextWindowManager_0205d048(inn + Enum_ov003_0215c800_152);

    memset(*(void**)(inn + Enum_ov003_0215c800_124), 0, 0x20);
    CleanInvalidateCacheRange((const void*)(*(void**)(inn + Enum_ov003_0215c800_124)), 0x20);
    LoadToMainBG1CharacterData((int)*(void**)(inn + Enum_ov003_0215c800_124), 0, 0x20);

    void* messageWindow = (void*)GetMessageWindow_020421a0();
    CloseMessageWindow_02043124(messageWindow);
    ResetMessageWindow_02043204((char*)messageWindow);

    if (*(unsigned char*)(inn + Enum_ov003_0215c800_1009) == 0) {
        *(int*)((char*)messageWindow + Enum_ov003_0215c800_728) = 0;
        *(int*)((char*)messageWindow + Enum_ov003_0215c800_732) = 0;
        *(int*)((char*)messageWindow + Enum_ov003_0215c800_736) = 0;
    }

    SafeAllocator* allocators[6];
    __clear(allocators, sizeof(allocators));
    allocators[0] = (SafeAllocator*)(inn + 0x50);
    allocators[1] = (SafeAllocator*)(inn + 0x3c);
    allocators[2] = (SafeAllocator*)(inn + 0x28);
    allocators[3] = (SafeAllocator*)(inn + 0x14);
    allocators[4] = (SafeAllocator*)inn;

    for (int i = 0; allocators[i] != NULL; i++) {
        if (allocators[i]->GetSignedAllocator() != NULL) {
            allocators[i]->Destroy();
        }
    }

    *(int*)(inn + Enum_ov003_0215c800_948) = 0;
    *(int*)(inn + Enum_ov003_0215c800_852) = 0;
}
