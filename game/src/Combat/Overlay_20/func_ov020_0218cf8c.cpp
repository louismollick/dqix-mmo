#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"


extern "C" void WriteBrightnessRegister_020c39a0(short* reg, int brightness);

extern "C" void MapVRAMBanksToMainBG(int);
extern "C" void SetBG1Control_ov020_0218c7bc(int, int, int, int, int);
struct BGLayer_02020cb8;
struct BGLayer_0204b12c;
struct BGLayer_0204af38;
struct BGLayer_02020cb8_5;
extern "C" void MapVRAMBanksToSubBG(int);
extern "C" void func_ov020_0218cd64(int, int, int, int, int);
struct PacEntry_02020cb8_4;
struct PacEntry_02020aec;
struct BGLayer_0204b8d0;
struct BGLayer_02020cb8_2;

extern char gSquareEnixAndVideoCodecLogoBGPath_ov020_0218dcca;

struct Struct_ov020_0218d944 { unsigned int firstEntryIndex_0_, unknown_4_, unknown_8_; };
extern Struct_ov020_0218d944 data_ov020_0218d950;
extern Struct_ov020_0218d944 data_ov020_0218d944;

struct Struct_ov020_0218cf8c {
#if defined(jpn)
    char unknown_0_[0x400];
#else
    char unknown1_0_[0x470];
#endif

    SafeAllocator allocator_470_;
};

// USA: LoadSquareEnixAndMobiclipLogos_ov020_0218cf8c
extern "C" ARM void LoadSquareEnixAndMobiclipLogos_ov020_0218cf8c(struct Struct_ov020_0218cf8c* scene) {
#if defined(jpn)
 enum {Enum_ov020_0218cf8c_156=0x2c, Enum_ov020_0218cf8c_1208=0x448, Enum_ov020_0218cf8c_1240=0x468, Enum_ov020_0218cf8c_188=0x4c};
#else
 enum {Enum_ov020_0218cf8c_156=0x9c, Enum_ov020_0218cf8c_1208=0x4b8, Enum_ov020_0218cf8c_1240=0x4d8, Enum_ov020_0218cf8c_188=0xbc};
#endif
    unsigned char* sceneBytes = (unsigned char*)scene;

    scene->allocator_470_.Reset();
    MapVRAMBanksToMainBG(8);
    SetBG1Control_ov020_0218c7bc(0, 0, 0x1f, 2, 0);

    ((BGLayer*)((BGLayer_02020cb8*)(sceneBytes + Enum_ov020_0218cf8c_156 + 0x400)))->Reset();
    ((BGLayer*)((unsigned char*)(sceneBytes + Enum_ov020_0218cf8c_156 + 0x400)))->ConfigureTextMode(0);
    sceneBytes[Enum_ov020_0218cf8c_1208] = sceneBytes[Enum_ov020_0218cf8c_1208] & ~0xf;
    sceneBytes[Enum_ov020_0218cf8c_1208] = (sceneBytes[Enum_ov020_0218cf8c_1208] & ~0xf0) | 0x10;
    ((BGLayer*)(sceneBytes + Enum_ov020_0218cf8c_156 + 0x400))->SetPriority(0);
    ((BGLayer*)((BGLayer_0204b12c*)(sceneBytes + Enum_ov020_0218cf8c_156 + 0x400)))->AllocateIndexBuffer((SafeAllocator*)((SafeAllocator*)&scene->allocator_470_));
    ((BGLayer*)((BGLayer_0204af38*)(sceneBytes + Enum_ov020_0218cf8c_156 + 0x400)))->AllocateSprites(1, (SafeAllocator*)((SafeAllocator*)&scene->allocator_470_));
    ((BGLayer*)((BGLayer_02020cb8_5*)(sceneBytes + Enum_ov020_0218cf8c_156 + 0x400)))->SetOffset(0, 0);

    MapVRAMBanksToSubBG(4);
    func_ov020_0218cd64(0, 0, 1, 1, 0);

    ((BGLayer*)((BGLayer_02020cb8*)(sceneBytes + Enum_ov020_0218cf8c_188 + 0x400)))->Reset();
    ((BGLayer*)((unsigned char*)(sceneBytes + Enum_ov020_0218cf8c_188 + 0x400)))->ConfigureTextMode(0);
    sceneBytes[Enum_ov020_0218cf8c_1240] = (sceneBytes[Enum_ov020_0218cf8c_1240] & ~0xf) | 1;
    sceneBytes[Enum_ov020_0218cf8c_1240] = sceneBytes[Enum_ov020_0218cf8c_1240] & ~0xf0;
    ((BGLayer*)(sceneBytes + Enum_ov020_0218cf8c_188 + 0x400))->SetPriority(0);
    ((BGLayer*)((BGLayer_0204b12c*)(sceneBytes + Enum_ov020_0218cf8c_188 + 0x400)))->AllocateIndexBuffer((SafeAllocator*)((SafeAllocator*)&scene->allocator_470_));
    ((BGLayer*)((BGLayer_0204af38*)(sceneBytes + Enum_ov020_0218cf8c_188 + 0x400)))->AllocateSprites(1, (SafeAllocator*)((SafeAllocator*)&scene->allocator_470_));
    ((BGLayer*)((BGLayer_02020cb8_5*)(sceneBytes + Enum_ov020_0218cf8c_188 + 0x400)))->SetOffset(0, 0);

    int taskID;
    void* backgroundLoader = BackgroundLoader::GetInstance();
    ((BackgroundLoader*)backgroundLoader)->MaybeReset();
    taskID = ((BackgroundLoader*)backgroundLoader)->QueueLoadFile(&gSquareEnixAndVideoCodecLogoBGPath_ov020_0218dcca, (SafeAllocator*)0);

  retryLoop:
    if (((BackgroundLoader*)backgroundLoader)->GetTaskStatus(taskID) == 0) goto waitForLoad;

    void* filename;
    void* pac;
    unsigned int pacSize;
    ((BackgroundLoader*)backgroundLoader)->GetLoadedFileByID(taskID, &pac, &pacSize);
    int entryCount = GetNumFilesInPAC((const void*)((PacEntry_02020cb8_4*)pac));

    void* entryFiles[6];
    int entrySizes[6];
    for (int i = 0; i < entryCount; i++) {
        entryFiles[i] = GetFileInPACByIndex((void*)((PacEntry_02020aec*)pac), i, (const char**)(&filename), (unsigned int*)(&entrySizes[i]));
    }

    Struct_ov020_0218d944 mainEntryIndices = data_ov020_0218d950;
    Struct_ov020_0218d944 subEntryIndices = data_ov020_0218d944;

    int loadedMainEntryCount = 0;
    int loadedSubEntryCount = 0;

    for (int i = 0; i < entryCount; i++) {
        if (i == (&mainEntryIndices.firstEntryIndex_0_)[loadedMainEntryCount]) {
            ((BGLayer*)(sceneBytes + Enum_ov020_0218cf8c_156 + 0x400))->ProcessGraphicsFile((const void*)entryFiles[i], (SafeAllocator*)(&scene->allocator_470_), entrySizes[i]);
            loadedMainEntryCount++;
        }
        if (i == (&subEntryIndices.firstEntryIndex_0_)[loadedSubEntryCount]) {
            ((BGLayer*)(sceneBytes + Enum_ov020_0218cf8c_188 + 0x400))->ProcessGraphicsFile((const void*)entryFiles[i], (SafeAllocator*)(&scene->allocator_470_), entrySizes[i]);
            loadedSubEntryCount++;
        }
    }

    ((BackgroundLoader*)backgroundLoader)->RemoveTask(taskID);

    ((BGLayer*)((BGLayer_0204b8d0*)(sceneBytes + Enum_ov020_0218cf8c_156 + 0x400)))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x19, 0);
    ((BGLayer*)((BGLayer_0204b8d0*)(sceneBytes + Enum_ov020_0218cf8c_188 + 0x400)))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x19, 0);
    ((BGLayer*)((BGLayer_02020cb8_2*)(sceneBytes + Enum_ov020_0218cf8c_156 + 0x400)))->CleanCacheAndUploadIndexBuffer((const void*)((void*)0));
    ((BGLayer*)((BGLayer_02020cb8_2*)(sceneBytes + Enum_ov020_0218cf8c_188 + 0x400)))->CleanCacheAndUploadIndexBuffer((const void*)((void*)0));
    goto afterLoop;
  waitForLoad:
    ((BackgroundLoader*)backgroundLoader)->RemoveAllLocks();
    goto retryLoop;
  afterLoop:

    *(volatile unsigned short*)0x4000050 = 0;
    *(volatile unsigned short*)0x4001050 = 0;
    volatile unsigned int* mainDisplayControl = (volatile unsigned int*)0x4000000;
    *mainDisplayControl = (*mainDisplayControl & ~0x1f00) | 0x200;
    volatile unsigned int* subDisplayControl = (volatile unsigned int*)0x4001000;
    *subDisplayControl = (*subDisplayControl & ~0x1f00) | 0x100;

    WriteBrightnessRegister_020c39a0((short*)0x400006c, -16);
    WriteBrightnessRegister_020c39a0((short*)0x400106c, -16);
}
