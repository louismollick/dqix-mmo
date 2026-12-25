#if defined(jpn)
#define REGION(j,u) (j)
#define data_ov020_0218d95c data_ov020_0218e1ac
#define data_ov020_0218d968 data_ov020_0218e1b8
#define data_ov020_0218dc9d data_ov020_0218e55b
#else
#define REGION(j,u) (u)
#endif
#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/BGLayer.h"
#include "Resource/PAC.h"


extern "C" void MapVRAMBanksToMainBG(int v);
extern "C" void MapVRAMBanksToSubBG(int v);
extern "C" void SetBG1Control_ov020_0218c7bc(int screenSize, int colorMode, int screenBase, int characterBase, int extPaletteSlot);
extern "C" void func_ov020_0218cd64(int arg0, int arg1, int arg2, int arg3, int arg4);

struct BGLayer_0204af38;

struct BGLayer_02020cb8;


struct BGLayer_0204b12c;


struct BGLayer_02020cb8_5;

struct PacEntry_02020cb8_4;

struct PacEntry_02020aec;

struct BGLayer_0204b8d0;

struct BGLayer_02020cb8_2;

extern "C" void ColorEffect_ConfigureAlphaBlend(unsigned int* out, unsigned char a, unsigned char b, unsigned char c, int d);

extern "C" void WriteBrightnessRegister_020c39a0(short* reg, int brightness);

extern int data_ov020_0218d95c;
extern int data_ov020_0218d968;
extern int data_ov020_0218dc9d;

struct Struct_ov020_0218c98c {
    int unknown_0_, unknown_4_, unknown_8_;
};

struct Struct_ov020_0218c98c_2 {
    char unknown_0_[REGION(0x448, 0x4b8)];
    unsigned char isSubScreen_4b8_0_ : 4;
    unsigned char bgIndex_4b8_4_ : 4;
    char unknown_4b9_[REGION(0x468, 0x4d8) - REGION(0x449, 0x4b9)];
    unsigned char isSubScreen_4d8_0_ : 4;
    unsigned char bgIndex_4d8_4_ : 4;
};

// USA: LoadBootMenuBackgrounds_ov020_0218c98c
extern "C" ARM void LoadBootMenuBackgrounds_ov020_0218c98c(void* scene) {
    char* sceneBytes = (char*)scene;

    ((SafeAllocator*)(sceneBytes + REGION(0x400, 0x470)))->Reset();
    MapVRAMBanksToMainBG(8);
    SetBG1Control_ov020_0218c7bc(0, 1, 1, 1, 0);

    ((BGLayer*)((struct BGLayer_02020cb8*)(sceneBytes + REGION(0x42c, 0x49c))))->Reset();
    ((BGLayer*)((unsigned char*)(sceneBytes + REGION(0x42c, 0x49c))))->ConfigureTextMode(0);
    ((struct Struct_ov020_0218c98c_2*)scene)->isSubScreen_4b8_0_ = 0;
    ((struct Struct_ov020_0218c98c_2*)scene)->bgIndex_4b8_4_ = 1;
    ((BGLayer*)(sceneBytes + REGION(0x42c, 0x49c)))->SetPriority(1);
    ((BGLayer*)((struct BGLayer_0204b12c*)(sceneBytes + REGION(0x42c, 0x49c))))->AllocateIndexBuffer((SafeAllocator*)((SafeAllocator*)(sceneBytes + REGION(0x400, 0x470))));
    ((BGLayer*)((struct BGLayer_0204af38*)(sceneBytes + REGION(0x42c, 0x49c))))->AllocateSprites(1, (SafeAllocator*)((SafeAllocator*)(sceneBytes + REGION(0x400, 0x470))));
    ((BGLayer*)((struct BGLayer_02020cb8_5*)(sceneBytes + REGION(0x42c, 0x49c))))->SetOffset(0, 0);

    MapVRAMBanksToSubBG(4);
    func_ov020_0218cd64(0, 1, 1, 1, 0);

    ((BGLayer*)((struct BGLayer_02020cb8*)(sceneBytes + REGION(0x44c, 0x4bc))))->Reset();
    ((BGLayer*)((unsigned char*)(sceneBytes + REGION(0x44c, 0x4bc))))->ConfigureTextMode(0);
    ((struct Struct_ov020_0218c98c_2*)scene)->isSubScreen_4d8_0_ = 1;
    ((struct Struct_ov020_0218c98c_2*)scene)->bgIndex_4d8_4_ = 0;
    ((BGLayer*)(sceneBytes + REGION(0x44c, 0x4bc)))->SetPriority(0);
    ((BGLayer*)((struct BGLayer_0204b12c*)(sceneBytes + REGION(0x44c, 0x4bc))))->AllocateIndexBuffer((SafeAllocator*)((SafeAllocator*)(sceneBytes + REGION(0x400, 0x470))));
    ((BGLayer*)((struct BGLayer_0204af38*)(sceneBytes + REGION(0x44c, 0x4bc))))->AllocateSprites(1, (SafeAllocator*)((SafeAllocator*)(sceneBytes + REGION(0x400, 0x470))));
    ((BGLayer*)((struct BGLayer_02020cb8_5*)(sceneBytes + REGION(0x44c, 0x4bc))))->SetOffset(0, 0);

    int taskID;
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    backgroundLoader->MaybeReset();
    taskID = backgroundLoader->QueueLoadFile((char const*)((int)&data_ov020_0218dc9d), (SafeAllocator*)0);

    for (;;) {
        if (backgroundLoader->GetTaskStatus(taskID)) {
            void* filename;
            int pac, pacSize;
            backgroundLoader->GetLoadedFileByID(taskID, (void**)&pac, (unsigned int*)&pacSize);
            int entryCount = GetNumFilesInPAC((const void*)((struct PacEntry_02020cb8_4*)pac));
            void* entryFiles[5];
            int entrySizes[5];
            for (int i = 0; i < entryCount; i++) {
                entryFiles[i] = GetFileInPACByIndex((void*)((struct PacEntry_02020aec*)pac), i, (const char**)(&filename), (unsigned int*)(&entrySizes[i]));
            }

            int loadedMainEntryCount = 0;
            struct Struct_ov020_0218c98c mainEntryIndices = *(struct Struct_ov020_0218c98c*)&data_ov020_0218d95c;
            struct Struct_ov020_0218c98c subEntryIndices = *(struct Struct_ov020_0218c98c*)&data_ov020_0218d968;
            int loadedSubEntryCount = 0;
            for (int i = 0; i < entryCount; i++) {
                if (i == ((int*)&mainEntryIndices)[loadedMainEntryCount]) {
                    ((BGLayer*)((struct BGLayer_0204af38*)(sceneBytes + REGION(0x2c, 0x9c) + 0x400)))->ProcessGraphicsFile((const void*)entryFiles[i], (SafeAllocator*)((SafeAllocator*)(sceneBytes + REGION(0x400, 0x470))), entrySizes[i]);
                    loadedMainEntryCount++;
                }
                if (i == ((int*)&subEntryIndices)[loadedSubEntryCount]) {
                    ((BGLayer*)((struct BGLayer_0204af38*)(sceneBytes + REGION(0x4c, 0xbc) + 0x400)))->ProcessGraphicsFile((const void*)entryFiles[i], (SafeAllocator*)((SafeAllocator*)(sceneBytes + REGION(0x400, 0x470))), entrySizes[i]);
                    loadedSubEntryCount++;
                }
            }

            backgroundLoader->RemoveTask(taskID);

            ((BGLayer*)((struct BGLayer_0204b8d0*)(sceneBytes + REGION(0x42c, 0x49c))))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((struct BGLayer_0204b8d0*)(sceneBytes + REGION(0x44c, 0x4bc))))->BlitSpriteByIndex(0, 0, 0, 0, 0, 0x20, 0x19, 0);
            ((BGLayer*)((struct BGLayer_02020cb8_2*)(sceneBytes + REGION(0x42c, 0x49c))))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            ((BGLayer*)((struct BGLayer_02020cb8_2*)(sceneBytes + REGION(0x44c, 0x4bc))))->CleanCacheAndUploadIndexBuffer((const void*)(0));
            break;
        }
        backgroundLoader->RemoveAllLocks();
    }

    *(short*)0x4000050 = 0;
    *(short*)0x4001050 = 0;
    ColorEffect_ConfigureAlphaBlend((unsigned int*)0x4000050, 1, 2, 0xf, 0x1f);
    ColorEffect_ConfigureAlphaBlend((unsigned int*)0x4001050, 1, 2, 0x1f, 0);

    *(unsigned int*)0x4000000 = (*(unsigned int*)0x4000000 & ~0x1f00) | 0x300;
    *(unsigned int*)0x4001000 = (*(unsigned int*)0x4001000 & ~0x1f00) | 0x100;
    WriteBrightnessRegister_020c39a0((short*)0x400006c, 0);
    WriteBrightnessRegister_020c39a0((short*)0x400106c, 0);
}
