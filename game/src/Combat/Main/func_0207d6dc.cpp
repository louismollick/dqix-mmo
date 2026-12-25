#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_020de848 func_020e01c4
#endif

extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_020de848(void* arg0);

extern "C" void* LoadItemTableByIds_020de9a4(void* itemTable, void* allocator, void* fileData, unsigned int fileSize, int itemIds, unsigned int itemIdCount);

#if defined(jpn)
extern "C" void func_020e0484(void*, SafeAllocator*, char*, int, unsigned int, int);
#endif
extern AllocatorUnion gMainHeap_02114e20;
extern char* gItemDataPath_020f2a38;
extern char* data_020f2a30;

// USA: LoadItemContextItemTable_0207d6dc
extern "C" ARM void* LoadItemContextItemTable_0207d6dc(SafeAllocator* itemContext, int itemIds, int itemIdCount) {
    unsigned int blockSize = (unsigned int)itemIdCount << 8;
    void* block = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, blockSize);
    itemContext->CreateTypeA(block, blockSize);
    itemContext->Reset();
    func_020de848((char*)itemContext + 0x14);
#if defined(jpn)
    func_020e0484((char*)itemContext + 0x14, itemContext, gItemDataPath_020f2a38, itemIds, (unsigned int)itemIdCount & 0xffff, 1);
#else
    BackgroundLoader::AddLockGlobal();
    unsigned int fileSize = 0;
    void* fileData = ExtractFileFromGP2((const char*)(gItemDataPath_020f2a38), (const char*)(data_020f2a30), (unsigned int*)(&fileSize));
    if (fileData != NULL) {
        LoadItemTableByIds_020de9a4((char*)itemContext + 0x14, itemContext, fileData, fileSize, itemIds, (unsigned int)itemIdCount & 0xffff);
    }
    BackgroundLoader::RemoveLockGlobal();
#endif
    *(void**)((char*)itemContext + 0x2c) = (char*)itemContext + 0x14;
    return (char*)itemContext + 0x14;
}
