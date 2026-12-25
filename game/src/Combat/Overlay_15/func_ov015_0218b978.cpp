#include <globaldefs.h>
#include "NitroSDK/Memory/AllocatorUnion.h"

struct Struct_ov015_0218b5a0 { void* pEntries_0_; int unknown_4_; int entryCount_8_; };

extern "C" void FreeViewerMenuTables_ov015_0218b828(struct Struct_ov015_0218b5a0* menuTables, int arg1);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern AllocatorUnion gMainHeap_02114e20;

// USA: func_ov015_0218b978
extern "C" ARM void func_ov015_0218b978(struct Struct_ov015_0218b5a0* arg0, int arg1) {
    FreeViewerMenuTables_ov015_0218b828(arg0, arg1);
    arg0->pEntries_0_ = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, arg1 * 0xc);
    arg0->entryCount_8_ = 0;
}
