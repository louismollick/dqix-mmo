#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "NitroSDK/Memory.h"
#include "NitroSDK/Graphics2D/Character.h"
#include "NitroSDK/Graphics2D/Palette.h"
#include "Resource/PAC.h"

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif


extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
struct Struct_0205ab78;
extern "C" void func_020c9be0(void);

extern AllocatorUnion gMainHeap_02114e20;
extern const char gLoadingSpritePath_020f290c;
extern const char gLoadingCharacterDataFileName_020f2925;
extern const char gLoadingPaletteFileName_020f2936;

struct Struct_020db0f0 {
    char unknown_0_[0x10];
    unsigned int tileDataSize_10_;
    void* pTileData_14_;
};

struct Struct_020db0f0_2 {
    char unknown_0_[0xc];
    void* pPaletteData_c_;
};

struct Struct_02000c9c_18 {
    SafeAllocator allocator_0_;
    char unknown_14_[0x40 - sizeof(SafeAllocator)];
    void* pCharacterData_40_;
    unsigned int characterDataSize_44_;
    void* pPaletteData_48_;
    unsigned int paletteDataSize_4c_;
};

// USA: LoadLoadingIndicatorGraphics_020db0f0
extern "C" ARM void LoadLoadingIndicatorGraphics_020db0f0(Struct_02000c9c_18* indicator) {
    unsigned int pacSize;
    unsigned int characterFileSize;
    unsigned int paletteFileSize;
    char* characterFile;
    Struct_0205ab78* paletteFile;
    Struct_020db0f0* character;
    Struct_020db0f0_2* palette;
    void* pac;

    indicator->allocator_0_.CreateTypeA(AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x300), 0x300);
    indicator->allocator_0_.Reset();
    BackgroundLoader::AddLockGlobal();

    pac = g_fileScratchSpace;

    pacSize = 0;
    LoadFileIntoMemory(&gLoadingSpritePath_020f290c, pac, &pacSize);

    characterFileSize = 0;
    paletteFileSize = 0;
    characterFile = (char*)(GetFileInPAC((void*)(pac), (const char*)((char*)&gLoadingCharacterDataFileName_020f2925), (unsigned int*)(&characterFileSize)));
    paletteFile = (Struct_0205ab78*)GetFileInPAC((void*)(pac), (const char*)((char*)&gLoadingPaletteFileName_020f2936), (unsigned int*)(&paletteFileSize));

    character = NULL;
    if (!((int)Nitro2D_GetCharacter((void*)(characterFile), (Nitro2DCharacter**)((void**)&character)))) {
        func_020c9be0();
    }

    indicator->characterDataSize_44_ = character->tileDataSize_10_;
    indicator->pCharacterData_40_ = indicator->allocator_0_.Allocate(indicator->characterDataSize_44_);
    VectorizedInvertedMemcpy(character->pTileData_14_, indicator->pCharacterData_40_, indicator->characterDataSize_44_);

    palette = NULL;
    if (!((int)Nitro2D_GetPalette((void*)(paletteFile), (Nitro2DPalette**)((void**)&palette)))) {
        func_020c9be0();
    }

    indicator->paletteDataSize_4c_ = 0x20;
    indicator->pPaletteData_48_ = indicator->allocator_0_.Allocate(indicator->paletteDataSize_4c_);
    VectorizedInvertedMemcpy(palette->pPaletteData_c_, indicator->pPaletteData_48_, indicator->paletteDataSize_4c_);

    BackgroundLoader::RemoveLockGlobal();
}
