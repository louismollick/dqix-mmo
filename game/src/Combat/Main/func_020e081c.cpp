#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Resource/GameResources.h"
#include "NitroSDK/Memory.h"
#include "Resource/Brightness.h"
#include "Graphics/OBJSpriteSet.h"

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif

#if defined(jpn)
#define func_0203be4c func_0203b8a4
#endif

#if defined(jpn)
#define func_0203bd08 func_0203b760
#endif


#if defined(jpn)
enum { Enum_020e081c_1900 = 0x6c0, Enum_020e081c_1904 = 0x6c4, Enum_020e081c_1908 = 0x6c8,
       Enum_020e081c_2498 = 0x916, Enum_020e081c_2499 = 0x917, Enum_020e081c_2556 = 0x950, Enum_020e081c_2568 = 0x95c,
       Enum_020e081c_13312 = 0x2500, Enum_020e081c_600 = 0x200, Enum_020e081c_1288 = 0x608 };
extern const char gTreasureMapSpritePath_jpn_020f2ce8[];
#else
enum { Enum_020e081c_1900 = 0x76c, Enum_020e081c_1904 = 0x770, Enum_020e081c_1908 = 0x774,
       Enum_020e081c_2498 = 0x9c2, Enum_020e081c_2499 = 0x9c3, Enum_020e081c_2556 = 0x9fc, Enum_020e081c_2568 = 0xa08,
       Enum_020e081c_13312 = 0x3400, Enum_020e081c_600 = 0x258, Enum_020e081c_1288 = 0x508 };
extern const char gTreasureMapSpritePath_020f2b90[];
extern const char gTreasureMapSpriteFileName_020f2ba2[];
#endif

struct Sprite_02043368_2 { char unknown_0_[0x28]; };
struct PacEntry_02020aec;
struct Struct_020213fc;
struct Struct_02021410;
struct Struct_020e081c {
    char unknown_0_[0x40];
    Sprite_02043368_2* pMetatiles_40_;
    char unknown_44_[8];
    unsigned short metatileCount_4c_;
    char unknown_4e_[2];
    unsigned char isSubScreen_50_;
    char unknown_51_[3];
};

extern "C" void* GetZone3D_02012fe4();
extern "C" char* func_0203bd08();
extern "C" char* GetBGVRAMManager_0203b628();
extern "C" void SetSubScreenFadeInHeld_020213fc(Struct_020213fc*, int);
extern "C" void FadeOutSubScreen_02021428(void*, int);
extern "C" void SetUpSubScreenBackgrounds_020209d0(void* subScreenDisplay);
extern "C" void ResetBGVRAMManager_0203b66c(char*);
extern "C" void ResetOAMManager_0203bd24(char*);
extern "C" void* GetSpriteTextManager_0203bd14();
extern "C" void* func_0203be4c(char*);
extern "C" void func_020c9be0();
extern "C" void WaitForVBlank_020c9820();
#if defined(jpn)
extern "C" void UploadTreasureMapBG_02020cb8(void*, int);
#else
extern "C" void UploadTreasureMapBG_02020cb8(void*, int*);
#endif
extern "C" void RemoveLoadTask_02022b90(void*, int*);
extern "C" void func_02021410(Struct_02021410*, int, int);
extern const char gTreasureMapBGPath_020f2b78[];

static inline SafeAllocator* inline_02021578(GameResources* arg0, int arg1) {
    return &arg0->allocator_array_38[arg1];
}

// KEEP-NAME: LoadTreasureMapInfoDisplay_020e081c is the shared regional export.
// USA: LoadTreasureMapInfoDisplay_020e081c
extern "C" ARM void LoadTreasureMapInfoDisplay_020e081c(char* subScreenDisplay) {
    GameState::GetInstance();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    GetZone3D_02012fe4();
    GameResources* gameResources = GetGameResources();
    char* oamManager = func_0203bd08();
    char* bgVRAMManager = GetBGVRAMManager_0203b628();
    SafeAllocator* allocator = inline_02021578(gameResources, 12);
    if (*(signed char*)(subScreenDisplay + Enum_020e081c_2498) == 0) {
        SetSubScreenFadeInHeld_020213fc((Struct_020213fc*)subScreenDisplay, 0);
        FadeOutSubScreen_02021428(subScreenDisplay, 0x19);
        SetUpSubScreenBackgrounds_020209d0(subScreenDisplay);
        allocator->Reset();
        ResetBGVRAMManager_0203b66c(bgVRAMManager);
        ResetOAMManager_0203bd24(oamManager);
        for (int i = 0; i < 28; ++i)
            ((OBJSpriteSet::Metatile*)(&((Sprite_02043368_2*)(subScreenDisplay + 0xe8))[i]))->Reset();
        ((OBJSpriteSet*)(subScreenDisplay + 0x94))->Reset();
        Struct_020e081c* spriteSet = (Struct_020e081c*)(subScreenDisplay + 0x94);
        spriteSet->isSubScreen_50_ = 1;
        spriteSet->pMetatiles_40_ = (Sprite_02043368_2*)(subScreenDisplay + 0xe8);
        spriteSet->metatileCount_4c_ = 5;
        loader->AddFence();
        *(int*)(subScreenDisplay + Enum_020e081c_2556) = loader->QueueLoadFile(gTreasureMapBGPath_020f2b78, 0);
#if defined(jpn)
        *(int*)(subScreenDisplay + Enum_020e081c_2568) = loader->QueueLoadFile(gTreasureMapSpritePath_jpn_020f2ce8, 0);
#else
        *(int*)(subScreenDisplay + Enum_020e081c_2568) = loader->QueueLoadFileInGP2(gTreasureMapSpritePath_020f2b90, gTreasureMapSpriteFileName_020f2ba2, 0);
#endif
        ++*(signed char*)(subScreenDisplay + Enum_020e081c_2498);
    } else if (*(signed char*)(subScreenDisplay + Enum_020e081c_2498) == 1) {
        if (!loader->GetTaskStatus(*(int*)(subScreenDisplay + Enum_020e081c_2556))) return;
        if (!loader->GetTaskStatus(*(int*)(subScreenDisplay + Enum_020e081c_2568))) return;
        FadeOutSubScreen_02021428(subScreenDisplay, 0x19);
        if (IsBrightnessWithinValidRange((GameResources*)gameResources, true)) return;
        void* fileData = 0;
        unsigned int fileSize = 0;
        loader->GetLoadedFileByID(*(int*)(subScreenDisplay + Enum_020e081c_2568), &fileData, &fileSize);
        ((OBJSpriteSet*)(subScreenDisplay + 0x94))->LoadFromPAC((void*)((PacEntry_02020aec*)fileData), fileSize, (SafeAllocator*)(allocator));
        *(int*)((char*)GetSpriteTextManager_0203bd14() + Enum_020e081c_1288) = 0x2800;
        void* subOAMEntries = (char*)func_0203be4c(func_0203bd08()) + Enum_020e081c_600;
        *(void**)GetSpriteTextManager_0203bd14() = subOAMEntries;
        if (!*(SafeAllocator**)(subScreenDisplay + Enum_020e081c_1900)) func_020c9be0();
        if (*(SafeAllocator**)(subScreenDisplay + Enum_020e081c_1900) && *(void**)(subScreenDisplay + Enum_020e081c_1904))
            (*(SafeAllocator**)(subScreenDisplay + Enum_020e081c_1900))->Free(*(void**)(subScreenDisplay + Enum_020e081c_1904));
        *(unsigned int*)(subScreenDisplay + Enum_020e081c_1908) = Enum_020e081c_13312;
        *(void**)(subScreenDisplay + Enum_020e081c_1904) = (*(SafeAllocator**)(subScreenDisplay + Enum_020e081c_1900))->Allocate(*(unsigned int*)(subScreenDisplay + Enum_020e081c_1908));
        VectorizedInvertedMemcpy((const void*)0x06600000, *(void**)(subScreenDisplay + Enum_020e081c_1904), *(unsigned int*)(subScreenDisplay + Enum_020e081c_1908));
        WaitForVBlank_020c9820();
#if defined(jpn)
        UploadTreasureMapBG_02020cb8(subScreenDisplay, *(int*)(subScreenDisplay + Enum_020e081c_2556));
#else
        UploadTreasureMapBG_02020cb8(subScreenDisplay, (int*)(subScreenDisplay + Enum_020e081c_2556));
#endif
        RemoveLoadTask_02022b90(subScreenDisplay, (int*)(subScreenDisplay + Enum_020e081c_2568));
        func_02021410((Struct_02021410*)subScreenDisplay, 1, 3);
        *(unsigned char*)(subScreenDisplay + Enum_020e081c_2499) = 0;
        ++*(signed char*)(subScreenDisplay + Enum_020e081c_2498);
    }
}
