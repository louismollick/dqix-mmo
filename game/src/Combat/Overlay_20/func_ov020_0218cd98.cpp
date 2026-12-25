#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"
#include "Filesystem/FileIO.h"


extern "C" void WriteBrightnessRegister_020c39a0(short* reg, int brightness);

extern "C" void MapVRAMBanksToSubBG(int);
extern "C" void func_ov020_0218cd64(int, int, int, int, int);
struct BGLayer_02020cb8;
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
struct BGLayer_02020cb8_5;
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_0204b8d0;
struct BGLayer_02020cb8_2;

extern char gNintendoLogoBGPath_ov020_0218dcb3;

struct Struct_ov020_0218cd98 {
    char unknown_0_[0x470];
    SafeAllocator allocator_470_;
};

// USA: LoadNintendoLogo_ov020_0218cd98
extern "C" ARM void LoadNintendoLogo_ov020_0218cd98(struct Struct_ov020_0218cd98* scene) {
    unsigned char* sceneBytes = (unsigned char*)scene;

    WriteBrightnessRegister_020c39a0((short*)0x400106c, -16);
    scene->allocator_470_.Reset();
    MapVRAMBanksToSubBG(4);
    func_ov020_0218cd64(0, 1, 1, 1, 0);

    ((BGLayer*)((BGLayer_02020cb8*)(sceneBytes + 0xbc + 0x400)))->Reset();
    ((BGLayer*)((unsigned char*)(sceneBytes + 0xbc + 0x400)))->ConfigureTextMode(0);

    BGLayer* subBGLayer = (BGLayer*)(sceneBytes + 0xbc + 0x400);
    subBGLayer->engine_ = 1;
    subBGLayer->bgIndex_ = 0;
    subBGLayer->SetPriority(0);

    ((BGLayer*)((BGLayer_0204b12c*)(sceneBytes + 0xbc + 0x400)))->AllocateIndexBuffer((SafeAllocator*)((SafeAllocator*)&scene->allocator_470_));
    ((BGLayer*)((BGLayer_0204af38*)(sceneBytes + 0xbc + 0x400)))->AllocateSprites(1, (SafeAllocator*)((SafeAllocator*)&scene->allocator_470_));
    ((BGLayer*)((BGLayer_02020cb8_5*)(sceneBytes + 0xbc + 0x400)))->SetOffset(0, 0);
    BackgroundLoader::AddLockGlobal();

    unsigned int pacSize = 0;
    LoadFileIntoMemory((const char*)&gNintendoLogoBGPath_ov020_0218dcb3, (void*)&g_fileScratchSpace, &pacSize);
    int entryCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)&g_fileScratchSpace));

    for (int i = 0; i < entryCount; i++) {
        int entryLength;
        void* filename;
        void* fileData = GetFileInPACByIndex((void*)((PacEntry_02020aec*)&g_fileScratchSpace), i, (const char**)(&filename), (unsigned int*)(&entryLength));
        if (fileData != 0) {
            ((BGLayer*)(sceneBytes + 0xbc + 0x400))->ProcessGraphicsFile((const void*)fileData, (SafeAllocator*)(&scene->allocator_470_), entryLength);
        }
    }

    ((BGLayer*)((BGLayer_0204b8d0*)(sceneBytes + 0xbc + 0x400)))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x18, 0xffff);
    ((BGLayer*)((BGLayer_02020cb8_2*)(sceneBytes + 0xbc + 0x400)))->CleanCacheAndUploadIndexBuffer((const void*)((void*)0));
    BackgroundLoader::RemoveLockGlobal();

    *(volatile unsigned short*)0x4000050 = 0;
    *(volatile unsigned short*)0x4001050 = 0;
    *(volatile unsigned int*)0x4000000 = (*(volatile unsigned int*)0x4000000 & ~0x1f00) | 0x1300;
    *(volatile unsigned int*)0x4001000 = (*(volatile unsigned int*)0x4001000 & ~0x1f00) | 0x100;

    WriteBrightnessRegister_020c39a0((short*)0x400006c, -16);
    WriteBrightnessRegister_020c39a0((short*)0x400106c, -16);
}
