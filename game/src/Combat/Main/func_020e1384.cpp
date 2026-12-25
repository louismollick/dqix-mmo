#include <globaldefs.h>
#include "NitroSDK/Cache.h"

void CleanCacheRange(const void* addr, unsigned int size);
extern "C" int GetVRAMAreaBase_020e12c0(void*);

typedef void (*Type_020e1384)(int, int, int);
extern Type_020e1384 gVRAMAreaLoaders_020f2bb0[];

struct Struct_020e1384 {
    int sourceOffset_0_;
    int sourceSize_4_;
    char unknown_8_[4];
    int destinationOffset_c_;
    char unknown_10_[4];
    unsigned char destinationArea_14_;
};

// USA: SaveVRAMBackup_020e1384
extern "C" ARM void SaveVRAMBackup_020e1384(struct Struct_020e1384* backup) {
    int sourceBase = GetVRAMAreaBase_020e12c0(backup);
    if (sourceBase == 0) {
        return;
    }
    unsigned char destinationArea = backup->destinationArea_14_;
    int sourceOffset = backup->sourceOffset_0_;
    Type_020e1384 loader = gVRAMAreaLoaders_020f2bb0[destinationArea];
    if (loader == NULL) {
        return;
    }
    int sourceAddress = sourceBase + sourceOffset;
    CleanInvalidateCacheRange((const void*)((const void*)(sourceAddress)), backup->sourceSize_4_);
    loader(sourceAddress, backup->destinationOffset_c_, backup->sourceSize_4_);
    CleanCacheRange((const void*)(sourceAddress), backup->sourceSize_4_);
}
