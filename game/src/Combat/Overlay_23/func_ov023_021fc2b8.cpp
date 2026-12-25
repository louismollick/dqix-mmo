#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" int GetMenuLoadTaskId_ov023_021f6bb8(void*);
extern "C" void SetMenuLoadTaskId_ov023_021f6bb0(void*, int);

extern char gItemSortListPath_ov023_021ff480;
extern char gItemSortListFileName_ov023_021ff496;

struct Struct_ov023_021fc2b8 { char unknown_0_[0x1c]; int unknown_1c_; };

// USA: func_ov023_021fc2b8
extern "C" ARM int func_ov023_021fc2b8(struct Struct_ov023_021fc2b8* arg0, void* arg1) {
    void* var4 = GetMenuObjectList_ov011_021849c8(arg1);
    int var5 = GetMenuLoadTaskId_ov023_021f6bb8(var4);
    if (var5 >= 0) {
        return arg0->unknown_1c_;
    }
    int var6 = (int)BackgroundLoader::GetInstance();
    int var7 = ((BackgroundLoader*)(var6))->QueueLoadFileInGP2((const char*)((int)&gItemSortListPath_ov023_021ff480), (const char*)((int)&gItemSortListFileName_ov023_021ff496), (SafeAllocator*)(0));
    SetMenuLoadTaskId_ov023_021f6bb0(var4, var7);
    return 1;
}
