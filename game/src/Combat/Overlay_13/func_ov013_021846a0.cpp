#include <globaldefs.h>

#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "NitroSDK/Graphics.h"
#include "NitroSDK/Cache.h"

struct Struct_ov013_021846a0 {
#if defined(jpn)
    char unknown_0_[0x17ee];
#else
    char unknown1_0_[0x19be];
#endif
    unsigned char unknown_19be_;
};

struct Struct_ov013_021846a0_2 {
    SafeAllocator unknown_0_;
#if defined(jpn)
    char unknown_14_[0x1e - 0x14];
    char unknown_20_[0x12];
#else
    char unknown1_14_[0x20 - 0x14];
    char unknown_20_[0x12];
    char unknown_32_[2];
#endif
    int unknown_34_;
    char unknown_38_[0xbc];
#if defined(jpn)
    char unknown_f0_[0x598 - 0xf0];
#else
    char unknown_f4_[0x60c - 0xf4];
#endif
    SafeAllocator unknown_60c_;
    char stringList_620_[0x18];
    unsigned char unknown_638_[4];
    unsigned char state_63c_;
    unsigned char unknown_63d_;
    unsigned char unknown_63e_;
    bool unknown_63f_;
    bool unknown_640_;
    unsigned int unknown_644_;
    int cursorChange_648_;
#if !defined(jpn)
    int unknown_64c_;
#endif
    int unknown_650_;
    void* unknown_654_;
};

extern "C" Struct_ov013_021846a0* GetMessageWindow_020421a0(void);

struct BGControlSave_02074bf4;
extern "C" void RestoreSubBGControl_02074bf4(struct BGControlSave_02074bf4*);
struct BGControlSave_02074bd0;
extern "C" void RestoreMainBGControl_02074bd0(struct BGControlSave_02074bd0*);

struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(struct TextWindowManager_0205d6a0*, int);
struct TextWindowManager_0205d1e0;
extern "C" void ClearTextWindowManagerBGScreenData_0205d1e0(struct TextWindowManager_0205d1e0*);
struct TextWindowManager_0205d274;
extern "C" void FlushTextWindowManagerBGScreenData_0205d274(struct TextWindowManager_0205d274*);
struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(struct TextWindowManager_0205d2bc*);
extern "C" void ResetTextWindowManager_0205d048(void*);

extern "C" int LoadToMainBG1CharacterData(const void*, int, unsigned int);

// USA: DestroySkillPointAllocationWindows_ov013_021846a0
extern "C" ARM void DestroySkillPointAllocationWindows_ov013_021846a0(Struct_ov013_021846a0_2* allocationWindows) {
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    if (allocationWindows->unknown_650_ >= 0) {
        loader->RemoveTask(allocationWindows->unknown_650_);
        allocationWindows->unknown_650_ = -1;
    }

    GetMessageWindow_020421a0()->unknown_19be_ = 0;

    if (allocationWindows->unknown_640_) {
        RestoreSubBGControl_02074bf4((struct BGControlSave_02074bf4*)allocationWindows->unknown_20_);
        CloseTextWindows_0205d6a0((struct TextWindowManager_0205d6a0*)allocationWindows->unknown_38_, 1);
        ClearTextWindowManagerBGScreenData_0205d1e0((struct TextWindowManager_0205d1e0*)allocationWindows->unknown_38_);
        FlushTextWindowManagerBGScreenData_0205d274((struct TextWindowManager_0205d274*)allocationWindows->unknown_38_);
        CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((struct TextWindowManager_0205d2bc*)allocationWindows->unknown_38_);
    } else {
        RestoreMainBGControl_02074bd0((struct BGControlSave_02074bd0*)allocationWindows->unknown_20_);
        ClearTextWindowManagerBGScreenData_0205d1e0((struct TextWindowManager_0205d1e0*)allocationWindows->unknown_38_);
        FlushTextWindowManagerBGScreenData_0205d274((struct TextWindowManager_0205d274*)allocationWindows->unknown_38_);
        CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((struct TextWindowManager_0205d2bc*)allocationWindows->unknown_38_);
        ResetTextWindowManager_0205d048(allocationWindows->unknown_38_);

        if (allocationWindows->unknown_654_) {
            memset(allocationWindows->unknown_654_, 0, 0x20);
            CleanInvalidateCacheRange((const void*)(allocationWindows->unknown_654_), 0x20);
            LoadToMainBG1CharacterData(allocationWindows->unknown_654_, 0, 0x20);
        }

        DISPCNT = (DISPCNT & ~0x1f00) | (allocationWindows->unknown_34_ << 8);
    }

    if (allocationWindows->unknown_60c_.GetSignedAllocator()) {
        allocationWindows->unknown_60c_.Destroy();
    }
    if (allocationWindows->unknown_0_.GetSignedAllocator()) {
        allocationWindows->unknown_0_.Destroy();
    }

    allocationWindows->state_63c_ = 6;
}
