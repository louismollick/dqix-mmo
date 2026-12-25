#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "Resource/Brightness.h"
#include "Resource/GameResources.h"
#include "NitroSDK/OverlayId.h"

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif


#if defined(jpn)
enum { Enum_ov017_021b24d0_261 = 0x125, Enum_ov017_021b24d0_716 = 0x27c };
#else
enum { Enum_ov017_021b24d0_261 = 0x105, Enum_ov017_021b24d0_716 = 0x2cc };
#endif

extern "C" void func_020c9be0(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void LoadOverlay_020a1940(unsigned int overlayId);
extern "C" void PushSubOverlay_020a1ef0(int subOverlayEntry);
extern "C" void func_020a1df8(int arg0);
extern "C" void func_ov011_0218438c(char* arg0);
extern "C" void InitMenuScript_ov011_02184550(char* menu, SafeAllocator* allocator, void* scriptData, unsigned int scriptSize);
extern "C" void CreateMenuHeap_ov011_021845c8(char* menu, void* bufferStart, unsigned int bufferSize);
extern "C" void InitMenuTextureArena_ov011_02184640(char* menu, char* parentArena);
extern "C" void UpdateMenu_ov011_02184694(char* menu);
extern "C" void Set3DClearColorAndDepth_020c5588(int color, int alpha, int depth, int polygonId, int isFogEnabled);

struct Struct_ov017_021b24d0 {
    char unknown_0_[Enum_ov017_021b24d0_261];
    unsigned char unknown_105_;
};

struct Struct_ov017_021b24d0_2 {
    char unknown_0_[0xc40];
    char effectTextureVRAMArea_c40_[1];
};

struct Struct_ov017_021d83f0_6 {
    int unknown_0_;
    char* pCurrentMenu_4_;
};

extern Struct_ov017_021d83f0_6 data_ov017_021d83f0;

struct Struct_ov017_021b24d0_3 {
    char unknown_0_[8];
    int state_8_;
    int loadTaskId_c_;
    SafeAllocator allocator_10_;
    char unknown_24_[0x30 - 0x24];
    void (*setupFunction_30_)(SafeAllocator* allocator, char* scene);
    char unknown_34_[0x38 - 0x34];
    unsigned int unknown_38_0_ : 5;
    unsigned int isFlags04Kept_38_5_ : 1;
};

// USA: CreateMenuWhenLoaded_ov017_021b24d0
extern "C" ARM int CreateMenuWhenLoaded_ov017_021b24d0(Struct_ov017_021b24d0_3* menuTask) {
    GameResources* gameResources = GetGameResources();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    if (IsBrightnessTransitionActive(gameResources)) {
        return menuTask->state_8_;
    }
    if (loader->GetTaskStatus(menuTask->loadTaskId_c_) == 0) {
        return menuTask->state_8_;
    }
    if (loader->GetDetailedTaskStatus(menuTask->loadTaskId_c_) != 2) {
        func_020c9be0();
    }
    Struct_ov017_021b24d0* zone = (Struct_ov017_021b24d0*)GetZone3D_02012fe4();
    if (zone != NULL) {
        zone->unknown_105_ |= 1;
    }
    unsigned int scriptSize;
    void* scriptData;
    loader->GetLoadedFileByID(menuTask->loadTaskId_c_, &scriptData, &scriptSize);
    if (scriptData == NULL || scriptSize == 0) {
        func_020c9be0();
    }
    LoadOverlay_020a1940(OVERLAY_ID(11));
    PushSubOverlay_020a1ef0(1);
    func_020a1df8(4);
    data_ov017_021d83f0.pCurrentMenu_4_ = (char*)menuTask->allocator_10_.Allocate(0x1e0);
    if (data_ov017_021d83f0.pCurrentMenu_4_ == NULL) {
        func_020c9be0();
    }
    func_ov011_0218438c(data_ov017_021d83f0.pCurrentMenu_4_);
    InitMenuScript_ov011_02184550(data_ov017_021d83f0.pCurrentMenu_4_, &menuTask->allocator_10_, scriptData, scriptSize);
    if (menuTask->setupFunction_30_ != NULL) {
        menuTask->setupFunction_30_(&menuTask->allocator_10_, data_ov017_021d83f0.pCurrentMenu_4_);
    }
    unsigned int bufferSize = menuTask->allocator_10_.GetMaxPossibleAllocation();
    CreateMenuHeap_ov011_021845c8(data_ov017_021d83f0.pCurrentMenu_4_, menuTask->allocator_10_.Allocate(bufferSize), bufferSize);
    InitMenuTextureArena_ov011_02184640(data_ov017_021d83f0.pCurrentMenu_4_, ((Struct_ov017_021b24d0_2*)((char*)gameResources + Enum_ov017_021b24d0_716))->effectTextureVRAMArea_c40_);
    loader->RemoveTask(menuTask->loadTaskId_c_);
#if !defined(jpn)
    menuTask->loadTaskId_c_ = -1;
#endif
    UpdateMenu_ov011_02184694(data_ov017_021d83f0.pCurrentMenu_4_);
    if (!menuTask->isFlags04Kept_38_5_) {
        SetFlags04(gameResources, 0x609fe);
    }
    Set3DClearColorAndDepth_020c5588(0, 0, 0x7fff, 0, 0);
    return 2;
}
