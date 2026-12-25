#pragma opt_vectorize_loops off
#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"
#include "Filesystem/FileIO.h"


extern "C" void WriteBrightnessRegister_020c39a0(short* reg, int brightness);

extern "C" void MapVRAMBanksToMainBG(int);
extern "C" void SetBG1Control_ov020_0218c7bc(int, int, int, int, int);
struct BGLayer_02020cb8;
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
struct BGLayer_02020cb8_5;
extern "C" int DisableSubObjVRAMBanks();
extern "C" int DisableSubBGVRAMBanks();
extern "C" void SetSubBGMode_020c3984(unsigned int);
extern "C" void MapVRAMBanksToSubObj(unsigned short value);
extern "C" void MapVRAMBanksToSubBG(int);
extern "C" void func_ov020_0218cd64(int, int, int, int, int);
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_02020cb8_6;
struct BGLayer_02020cb8_2;
struct BGLayer_02020cb8_3;
extern "C" void ColorEffect_ConfigureAlphaBlend(unsigned int* out, unsigned char a, unsigned char b, unsigned char c, int d);

extern char data_ov020_0218dce2;
extern char gLevelFiveLogoBGPath_ov020_0218dcf8;

struct Struct_ov020_0218d32c {
    unsigned char unknown_0_[0x1c];
    unsigned char isSubScreen_1c_0_ : 4;
    unsigned char bgIndex_1c_4_ : 4;
    unsigned char unknown_1d_[3];
};

struct Struct_ov020_0218d32c_2 {
#if defined(jpn)
    char unknown_0_[0x400];
#else
    char unknown1_0_[0x470];
#endif

    SafeAllocator allocator_470_;
};

// USA: LoadCompanyLogo_ov020_0218d32c
extern "C" ARM void LoadCompanyLogo_ov020_0218d32c(struct Struct_ov020_0218d32c_2* scene, int isSquareEnixLogo) {
#if defined(jpn)
 enum {Enum_ov020_0218d32c_156=0x2c};
#else
 enum {Enum_ov020_0218d32c_156=0x9c};
#endif
    unsigned char* sceneBytes = (unsigned char*)scene;
    unsigned int pacSize;
    void* filename;
    char* volatile entryFiles[3];
    int entrySizes[3];
    unsigned char subBGLayer[0x20];

    scene->allocator_470_.Reset();
    WriteBrightnessRegister_020c39a0((short*)0x400006c, -16);
    WriteBrightnessRegister_020c39a0((short*)0x400106c, -16);
    MapVRAMBanksToMainBG(8);
    SetBG1Control_ov020_0218c7bc(0, 1, 1, 1, 0);

    ((BGLayer*)((BGLayer_02020cb8*)(sceneBytes + Enum_ov020_0218d32c_156 + 0x400)))->Reset();
    ((BGLayer*)((unsigned char*)(sceneBytes + Enum_ov020_0218d32c_156 + 0x400)))->ConfigureTextMode(0);
    struct Struct_ov020_0218d32c* mainBGLayer = (struct Struct_ov020_0218d32c*)(sceneBytes + Enum_ov020_0218d32c_156 + 0x400);
    mainBGLayer->isSubScreen_1c_0_ = 0;
    mainBGLayer->bgIndex_1c_4_ = 1;
    ((BGLayer*)(mainBGLayer))->SetPriority(1);
    ((BGLayer*)((BGLayer_0204b12c*)(sceneBytes + Enum_ov020_0218d32c_156 + 0x400)))->AllocateIndexBuffer((SafeAllocator*)((SafeAllocator*)&scene->allocator_470_));
    ((BGLayer*)((BGLayer_0204af38*)(sceneBytes + Enum_ov020_0218d32c_156 + 0x400)))->AllocateSprites(1, (SafeAllocator*)((SafeAllocator*)&scene->allocator_470_));
    ((BGLayer*)((BGLayer_02020cb8_5*)(sceneBytes + Enum_ov020_0218d32c_156 + 0x400)))->SetOffset(0, 0);

    DisableSubObjVRAMBanks();
    DisableSubBGVRAMBanks();
    SetSubBGMode_020c3984(0);

    *(volatile unsigned int*)0x4001000 = (*(volatile unsigned int*)0x4001000 & ~0x1f00) | 0x100;
    MapVRAMBanksToSubObj(0x100);

    *(volatile unsigned int*)0x4001000 = (*(volatile unsigned int*)0x4001000 & 0xffcfffef) | 0x10;
    MapVRAMBanksToSubBG(0x80);

    func_ov020_0218cd64(0, 0, 0xe, 0, 0);
    func_ov020_0218cd64(0, 0, 0xf, 0, 0);

    volatile unsigned short* subBGControl = (volatile unsigned short*)0x4001008;
    subBGControl[0] = (subBGControl[0] & ~3) | 1;
    subBGControl[1] = (subBGControl[1] & ~3) | 2;
    subBGControl[2] = subBGControl[2] & ~3;
    subBGControl[3] = (subBGControl[3] & ~3) | 3;

    BackgroundLoader::AddLockGlobal();

    if (isSquareEnixLogo == 1) {
        LoadFileIntoMemory((const char*)&data_ov020_0218dce2, (void*)&g_fileScratchSpace, &pacSize);
    } else {
        LoadFileIntoMemory((const char*)&gLevelFiveLogoBGPath_ov020_0218dcf8, (void*)&g_fileScratchSpace, &pacSize);
    }

    int entryCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)&g_fileScratchSpace));

    for (int i = 0; i < entryCount; i++) {
        entryFiles[i] = (char*)GetFileInPACByIndex((void*)((PacEntry_02020aec*)&g_fileScratchSpace), i, (const char**)(&filename), (unsigned int*)(&entrySizes[i]));
    }

    ((BGLayer*)((BGLayer_02020cb8*)subBGLayer))->Reset();
    subBGLayer[0x1c] = (subBGLayer[0x1c] & ~0xf) | 1;
    subBGLayer[0x1c] = subBGLayer[0x1c] & ~0xf0;
    ((BGLayer*)(subBGLayer))->SetPriority(3);
    ((BGLayer*)((unsigned char*)subBGLayer))->ConfigureTextMode(0);
    ((BGLayer*)((BGLayer_02020cb8_5*)subBGLayer))->SetOffset(0, 0);

    for (int i = 0; i < 3; i++) {
        ((BGLayer*)(subBGLayer))->ProcessGraphicsFileMetadata((const void*)(entryFiles[i]));
        ((BGLayer*)((BGLayer_02020cb8_6*)subBGLayer))->StageGraphicsFileBuffer((const void*)(entryFiles[i]));
    }

    ((BGLayer*)((BGLayer_02020cb8_2*)subBGLayer))->CleanCacheAndUploadIndexBuffer((const void*)((void*)0));
    ((BGLayer*)((BGLayer_02020cb8_3*)subBGLayer))->MaybeDestroy();
    BackgroundLoader::RemoveLockGlobal();

    *(volatile unsigned short*)0x4000050 = 0;
    *(volatile unsigned short*)0x4001050 = 0;
    ColorEffect_ConfigureAlphaBlend((unsigned int*)0x4000050, 1, 2, 0xf, 0x1f);

    volatile unsigned int* mainDisplayControl = (volatile unsigned int*)0x4000000;
    *mainDisplayControl = (*mainDisplayControl & ~0x1f00) | 0x1300;

    WriteBrightnessRegister_020c39a0((short*)0x400006c, -16);
    WriteBrightnessRegister_020c39a0((short*)0x400106c, -16);
}
