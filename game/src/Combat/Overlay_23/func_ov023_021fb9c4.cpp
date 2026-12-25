#include <globaldefs.h>
#include "Graphics/OBJImage.h"
#include "Memory/SafeAllocator.h"

extern "C" void* func_ov011_021845f8(void* arg0, int arg1);
extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);
extern "C" void* func_ov023_021f6dd8(void* arg0, int arg1);
extern "C" void ReserveOBJVRAMRange_ov023_021f6d14(void* objectList, void* range);

struct Struct_02076080;
extern "C" void func_02076928(struct Struct_02076080* arg0, int arg1);

extern "C" {
    void LoadOBJSPRSprite_02076080(void* sprite, void* allocator, int fileData, int fileSize);
}

// USA: LoadMenuObjectOBJSPRSprite_ov023_021fb9c4
extern "C" ARM void LoadMenuObjectOBJSPRSprite_ov023_021fb9c4(void* object, void* menu, int fileData, int fileSize) {
    if (fileData == 0 || fileSize == 0) return;

    void* heap = func_ov011_021845f8(menu, *(unsigned short*)((char*)object + 0x8));
    if (heap == NULL) return;

    int vramSize = func_02076738((Struct_02075cdc*)((char*)object + 0x20), (const unsigned char*)fileData, fileSize);

    void* objectList = GetMenuObjectList_ov011_021849c8(menu);
    void* vramOffset = func_ov023_021f6dd8(objectList, vramSize);
    *(int*)((char*)object + 0x94) = (int)vramOffset;
    *(int*)((char*)object + 0x98) = (int)((char*)vramOffset + vramSize);
    ReserveOBJVRAMRange_ov023_021f6d14(objectList, (char*)object + 0x94);

    *(void**)((char*)object + 0x58) = vramOffset;

    SafeAllocator* allocator = (SafeAllocator*)((char*)heap + 4);
    allocator->GetSizeWithLargestBlockRemoved();
    LoadOBJSPRSprite_02076080((char*)object + 0x20, (char*)heap + 4, fileData, fileSize);
    func_02076928((struct Struct_02076080*)((char*)object + 0x20), 1);
    allocator->GetSizeWithLargestBlockRemoved();
}
