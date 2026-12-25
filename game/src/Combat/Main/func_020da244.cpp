#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

struct Struct_020da244_2 {
    unsigned char unknown_0_[8];
    int loadTaskId_8_;
};

struct Struct_020da244 {
    void* pAllocator_0_;
    int pTextureArena_4_;
    unsigned char unknown_8_[0xc - 0x8];
    unsigned char unknown_c_;
    unsigned char flags_d_;
    unsigned char effectKind_e_;
    unsigned char frameCount_f_;
    unsigned char unknown_10_[0x14 - 0x10];
    Struct_020da244_2 effectLoads_14_[4];
};

extern "C" void func_020dabd0(void* arg0);
extern "C" void func_020da2e4(unsigned char* arg0);

// USA: UnloadVehicleEffects_020da244
extern "C" ARM void UnloadVehicleEffects_020da244(Struct_020da244* vehicleEffects) {
    func_020dabd0(vehicleEffects);
    Struct_020da244_2* effectLoad = vehicleEffects->effectLoads_14_;
    int loader = (int)BackgroundLoader::GetInstance();
    if (loader != 0) {
        for (unsigned char i = 0; i < 4; i++, effectLoad++) {
            if (effectLoad->loadTaskId_8_ != -1) {
                ((BackgroundLoader*)(loader))->RemoveTask((int)(effectLoad->loadTaskId_8_ != -1));
                func_020da2e4((unsigned char*)effectLoad);
            }
        }
    }
    if (vehicleEffects->pAllocator_0_ != 0) {
        ((SafeAllocator*)vehicleEffects->pAllocator_0_)->Destroy();
        ((SafeAllocator*)vehicleEffects->pAllocator_0_)->ResetAllocatorPointer();
    }
    vehicleEffects->pAllocator_0_ = 0;
    vehicleEffects->pTextureArena_4_ = 0;
    vehicleEffects->unknown_c_ = 0;
    vehicleEffects->flags_d_ = 0;
    vehicleEffects->effectKind_e_ = 0;
    vehicleEffects->frameCount_f_ = 0;
}
