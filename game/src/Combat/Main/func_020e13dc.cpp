#include <globaldefs.h>
#include "NitroSDK/Cache.h"

void CleanCacheRange(const void* addr, unsigned int size);
extern "C" int GetVRAMAreaBase_020e12c0(void* areaRange);

typedef void (*Type_020e13dc)(int, int, int);
extern Type_020e13dc gVRAMAreaLoaders_020f2bb0[];

struct Struct_020e13dc {
    int sourceOffset_0_;
    int sourceSize_4_;
    unsigned char sourceArea_8_;
    int destinationOffset_c_;
    int destinationSize_10_;
    unsigned char unknown_14_;
};

// USA: RestoreVRAMBackup_020e13dc
extern "C" ARM void RestoreVRAMBackup_020e13dc(Struct_020e13dc* backup) {
    int destinationBase = GetVRAMAreaBase_020e12c0(&backup->destinationOffset_c_);
    if (destinationBase) {
        Type_020e13dc loader = gVRAMAreaLoaders_020f2bb0[backup->sourceArea_8_];
        int destinationOffset = backup->destinationOffset_c_;
        if (loader) {
            CleanInvalidateCacheRange((const void*)((const void*)(destinationBase + destinationOffset)), backup->sourceSize_4_);
            loader(destinationBase + destinationOffset, backup->sourceOffset_0_, backup->destinationSize_10_);
            CleanCacheRange((const void*)(destinationBase + destinationOffset), backup->sourceSize_4_);
        }
    }
}
