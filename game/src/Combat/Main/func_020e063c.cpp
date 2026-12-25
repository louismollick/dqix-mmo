#include <globaldefs.h>
#if defined(jpn)
#define IS_JPN 1
#else
#define IS_JPN 0
#endif

#include "Filesystem/BackgroundLoader.h"

extern "C" void RemoveLoadTask_02022b90(void* subScreenDisplay, int* taskId);

struct Struct_020dc3d4 {
    unsigned char unknown_0_[IS_JPN ? 0x919 : 0x9c5];
    unsigned char isMinimapLoadPending_9c5_;
    unsigned char unknown_9c6_[0xa0c - 0x9c6];
    int minimapLoadTaskId_a0c_;
};

// USA: QueueMinimapArchiveLoad_020e063c
extern "C" ARM void QueueMinimapArchiveLoad_020e063c(struct Struct_020dc3d4* subScreenDisplay, int archivePath, int fileName) {
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    subScreenDisplay->isMinimapLoadPending_9c5_ = 1;
    RemoveLoadTask_02022b90(subScreenDisplay, &subScreenDisplay->minimapLoadTaskId_a0c_);
    subScreenDisplay->minimapLoadTaskId_a0c_ = ((BackgroundLoader*)(backgroundLoader))->QueueLoadFileInGP2((const char*)(archivePath), (const char*)(fileName), (SafeAllocator*)(0));
}
