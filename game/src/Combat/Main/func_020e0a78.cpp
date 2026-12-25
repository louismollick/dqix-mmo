#include <globaldefs.h>

#include "Memory/SafeAllocator.h"
#include "NitroSDK/Cache.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_02046708 func_02047528
#endif

struct GlobalFlags_02012de8;

struct Struct_020e0a78 {
#if defined(jpn)
    unsigned char unknown_0_[0x6c0];
#else
    unsigned char unknown1_0_[0x76c];
#endif
    SafeAllocator *pAllocator_76c_;
    void *pBaseCharacterData_770_;
    unsigned int characterDataSize_774_;
};

extern "C" void *func_020d6c00();
extern "C" int func_02046708(GlobalFlags_02012de8 *arg0, unsigned int arg1);
extern "C" void VectorizedInvertedMemcpy(void *arg0, void *arg1, unsigned int arg2);
extern "C" void DrawTreasureMapTitle_020e0df8(void*, int, int, int);
extern "C" void DrawTreasureMapDiscoveredAndClearedBy_020e0cfc(void*, int, int, int);
extern "C" void DrawTreasureMapTreasureList_020e0b4c(void *display, void *characterData, int characterDataOffset, int characterDataSize);
extern "C" void func_020e0ec4(void *arg0, void *arg1, int arg2, int arg3);
extern "C" void WaitForVBlank_020c9820();
extern "C" int LoadToSubObjVRAM(void *dst, int mode, unsigned int size);

// JPN: func_020e26ac
// USA: DrawTreasureMapInfo_020e0a78
extern "C" ARM int DrawTreasureMapInfo_020e0a78(void *display) {
    Struct_020e0a78 *subScreenDisplay = static_cast<Struct_020e0a78 *>(display);

    if (subScreenDisplay->pAllocator_76c_ == 0) {
        return 0;
    }
    if (func_02046708(static_cast<GlobalFlags_02012de8 *>(func_020d6c00()), 0x41)) {
        return 0;
    }

    void *characterData = subScreenDisplay->pAllocator_76c_->Allocate(subScreenDisplay->characterDataSize_774_);
    VectorizedInvertedMemcpy(subScreenDisplay->pBaseCharacterData_770_, characterData, subScreenDisplay->characterDataSize_774_);
#if defined(jpn)
    DrawTreasureMapTitle_020e0df8(display, (int)characterData, 0, 0x720);
    DrawTreasureMapTreasureList_020e0b4c(display, characterData, 0x720, 0xfc0);
    DrawTreasureMapDiscoveredAndClearedBy_020e0cfc(display, (int)characterData, 0x1c60, 0x680);
    func_020e0ec4(display, characterData, 0x16e0, 0x580);
#else
    DrawTreasureMapTitle_020e0df8(display, (int)characterData, 0, 0x700);
    DrawTreasureMapTreasureList_020e0b4c(display, characterData, 0x700, 0xfc0);
    func_020e0ec4(display, characterData, 0x16c0, 0x9c0);
    DrawTreasureMapDiscoveredAndClearedBy_020e0cfc(display, (int)characterData, 0x2080, 0xd00);
#endif
    WaitForVBlank_020c9820();
    CleanInvalidateCacheRange((const void*)(characterData), subScreenDisplay->characterDataSize_774_);
    LoadToSubObjVRAM(characterData, 0, subScreenDisplay->characterDataSize_774_);
    subScreenDisplay->pAllocator_76c_->Free(characterData);

    return 1;
}
