#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Cache.h"
#include "std_library_functions.h"

extern "C" int GetFontLoader_02094a00(void);
extern "C" void CancelFontLoad_02094ab0(void);
struct YesNoWindow_020e28dc;
extern "C" int IsYesNoWindowOpen_020e28dc(struct YesNoWindow_020e28dc* yesNoWindow);
struct YesNoWindow_020e25e8;
extern "C" void CloseYesNoWindow_020e25e8(struct YesNoWindow_020e25e8* yesNoWindow);
struct BGControlSave_02074bd0;
extern "C" void RestoreMainBGControl_02074bd0(struct BGControlSave_02074bd0* save);
struct TextWindowManager_0205d1e0;
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(struct TextWindowManager_0205d1e0* windowManager);
struct TextWindowManager_0205d274;
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(struct TextWindowManager_0205d274* windowManager);
struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(struct TextWindowManager_0205d2bc* windowManager);
extern "C" void ResetTextWindowManager_0205d048(void* windowManager);
extern "C" int LoadToMainBG1CharacterData(int src, int offset, unsigned int size);
extern "C" int LoadToMainBG1ScreenData(int src, int offset, unsigned int size);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void CloseMessageWindow_02043124(void* window);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void* __clear(void* arg0, int arg1);

struct Struct_ov003_02158d4c {
    SafeAllocator stringAllocator_0_;
    SafeAllocator bgAllocator_14_;
    SafeAllocator characterDataAllocator_28_;
    SafeAllocator spriteAllocator_3c_;
    char unknown_50_[0x7c - 0x50];
    int pTextBuffer_7c_;
    char bgControlSave_80_[0xf4 - 0x80];
    char windowManager_f4_[0x570 - 0xf4];
    struct YesNoWindow_020e25e8* pYesNoWindow_570_;
    char unknown_574_[0x57c - 0x574];
    int pCharacterData_57c_;
};

// USA: CloseChurch_ov003_02158d4c
extern "C" ARM void CloseChurch_ov003_02158d4c(Struct_ov003_02158d4c* church) {
    GetFontLoader_02094a00();
    CancelFontLoad_02094ab0();

    if (church->pYesNoWindow_570_ != NULL && IsYesNoWindowOpen_020e28dc((struct YesNoWindow_020e28dc*)church->pYesNoWindow_570_)) {
        CloseYesNoWindow_020e25e8(church->pYesNoWindow_570_);
    }

    unsigned int* mainDisplayControl = (unsigned int*)0x4000000;
    *mainDisplayControl = (*mainDisplayControl & ~0x1f00) | 0x100;
    *(unsigned short*)0x4000050 = 0;
    RestoreMainBGControl_02074bd0((struct BGControlSave_02074bd0*)church->bgControlSave_80_);

    ClearTextWindowManagerBGScreenData_0205d1e0((struct TextWindowManager_0205d1e0*)church->windowManager_f4_);
    FlushTextWindowManagerBGScreenData_0205d274((struct TextWindowManager_0205d274*)church->windowManager_f4_);
    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((struct TextWindowManager_0205d2bc*)church->windowManager_f4_);
    ResetTextWindowManager_0205d048(church->windowManager_f4_);

    church->characterDataAllocator_28_.Reset();
    void* blankScreenData = church->characterDataAllocator_28_.Allocate(0x800);
    memset(blankScreenData, 0, 0x800);
    CleanInvalidateCacheRange((const void*)(blankScreenData), 0x20);
    LoadToMainBG1CharacterData((int)blankScreenData, 0, 0x20);
    LoadToMainBG1ScreenData((int)blankScreenData, 0, 0x800);

    void* messageWindow = (void*)GetMessageWindow_020421a0();
    CloseMessageWindow_02043124(messageWindow);
    ResetMessageWindow_02043204((char*)messageWindow);

    church->pTextBuffer_7c_ = 0;
    church->pCharacterData_57c_ = 0;

    SafeAllocator* allocators[5];
    __clear(allocators, sizeof(allocators));
    allocators[0] = &church->spriteAllocator_3c_;
    allocators[1] = &church->characterDataAllocator_28_;
    allocators[2] = &church->bgAllocator_14_;
    allocators[3] = &church->stringAllocator_0_;

    for (int i = 0; allocators[i] != NULL; i++) {
        if (allocators[i]->GetSignedAllocator() != NULL) {
            allocators[i]->Destroy();
        }
    }
}
