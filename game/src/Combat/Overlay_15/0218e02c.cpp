#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "NitroSDK/Matrix.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "NitroSDK/Filesystem/NarcHandle.h"
#include "NitroSDK/Filesystem/NitroVM.h"
#include "NitroSDK/Filesystem/LowNitroHandle.h"
#include "NitroSDK/Filesystem/FileAccessor.h"
#include "Graphics/TextureArena.h"

extern "C" void* __clear(void* arg0, int arg1);

struct TextureVRAMArea_0203d028;

struct ObjectArchiveLoadInfo_0203d028_11;
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(struct ObjectArchiveLoadInfo_0203d028_11* loadInfo);

struct Struct_02055718;
extern "C" int func_02055718(struct Struct_02055718* arg0, int arg1, int arg2);

extern "C" void InitBeffResource_02054f80(void* beffResource);
extern "C" int LoadBeffResource_02055180(void* beffResource, void* allocator, void* beffFile, void* beffFileSize);

struct Struct_ov015_0218e02c {
    unsigned int unknown_0_[3];
    void* pBeffResource_c_;
};

struct Struct_02053634 {
    int unknown_0_;
    void* pFileData_4_;
    unsigned int fileSize_8_;
    void* pAllocator_c_;
    int isCopiedToAllocator_10_;
    int unknown_14_;
    int unknown_18_;
    int packageID_1c_;
};

extern char gEffectCHRPathFormat_ov015_0219413f[];
extern char gArchiveMountName_ov015_02194152[];
extern char gBeffExtension_ov015_02194156[];
extern Vector3i data_ov015_02193d08;

// USA: LoadViewerEffectModel_ov015_0218e02c
extern "C" ARM int LoadViewerEffectModel_ov015_0218e02c(void* model, int* menuEntry) {
    if (menuEntry[1] == 0) {
        return 0;
    }

    NarcHandle narc;
    NitroVM machine;
    char filePath[0x50];
    char chrPath[0x20];

    __clear(chrPath, 0x20);

    (*(SafeAllocator**)((char*)model + 8))->Reset();

    int isLoaded = 1;
    struct TextureVRAMArea_0203d028* textureArena = *(struct TextureVRAMArea_0203d028**)*(void**)((char*)model + 4);
    ((TextureArena*)(textureArena))->Reset();
    ((TextureArena*)((char*)textureArena))->Restore();

    sprintf(chrPath, gEffectCHRPathFormat_ov015_0219413f, menuEntry[1]);

    BackgroundLoader::AddLockGlobal();

    unsigned int chrFileSize = 0;
    if (LoadFileIntoMemory(chrPath, g_fileScratchSpace, &chrFileSize) != 0) {
        if (narc.Initialize(gArchiveMountName_ov015_02194152, g_fileScratchSpace)) {
            NitroVM_Initialize(&machine);
            for (unsigned int i = 0; PrepareReadFileInNARCByID(&machine, &narc, i); ++i) {
                __clear(filePath, 0x50);
                NitroVM_WriteOutFilePath(&machine, filePath, 0x50);
                if (strstr(filePath, gBeffExtension_ov015_02194156) != 0) {
                    const void* archivedBeffFile = narc.GetFileByIndex(i);
                    unsigned int beffFileSize = machine.fileInfo.endOffset - machine.fileInfo.startOffset;
                    unsigned int bufferSize = chrFileSize;
                    if (bufferSize & 3) {
                        bufferSize += 4 - (bufferSize & 3);
                    }
                    void* beffFile = (*(SafeAllocator**)((char*)model + 8))->Allocate(bufferSize);
                    if (beffFile == 0) {
                        NitroVM_FinishRead(&machine);
                        narc.Destroy();
                        isLoaded = 0;
                    } else {
                        memcpy(beffFile, archivedBeffFile, bufferSize);
                        (*(struct Struct_ov015_0218e02c**)((char*)model + 0x28))->pBeffResource_c_ =
                            (*(SafeAllocator**)((char*)model + 8))->Allocate(0x128);
                        InitBeffResource_02054f80((*(struct Struct_ov015_0218e02c**)((char*)model + 0x28))->pBeffResource_c_);
                        if (LoadBeffResource_02055180((*(struct Struct_ov015_0218e02c**)((char*)model + 0x28))->pBeffResource_c_,
                                          (*(SafeAllocator**)((char*)model + 8)),
                                          beffFile, (void*)beffFileSize) == 0) {
                            isLoaded = 0;
                        }
                    }
                    NitroVM_FinishRead(&machine);
                    break;
                }
                NitroVM_FinishRead(&machine);
            }
        }
        narc.Destroy();

        Struct_02053634 loadInfo;
        ClearObjectArchiveLoadInfo_0203dafc((struct ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
        void* modelAllocator = *(void**)((char*)model + 8);
        void* chrFileData = &g_fileScratchSpace;
        unsigned int fileSize = chrFileSize;
        int isCopiedToAllocator = 1;
        loadInfo.pAllocator_c_ = modelAllocator;
        loadInfo.pFileData_4_ = chrFileData;
        loadInfo.fileSize_8_ = fileSize;
        loadInfo.isCopiedToAllocator_10_ = isCopiedToAllocator;
        (*(Object3D**)((char*)model + 0x24))->LoadFromCHRArchive((ObjectArchiveLoadInfo*)&loadInfo);

        func_02055718(*(struct Struct_02055718**)((char*)model + 0x28),
                                    *(int*)((char*)model + 0x24), *(int*)((char*)model + 8));

        Vector3i scale = data_ov015_02193d08;
        (*(Object3D**)((char*)model + 0x24))->SetScale(&scale);
        (*(Object3D**)((char*)model + 0x24))->MaybeSetBCFGAnimation(0, *(int*)((char*)model + 0x44));
    } else {
        isLoaded = 0;
    }

    BackgroundLoader::RemoveLockGlobal();
    ((TextureArena*)((char*)textureArena))->Save();

    if (isLoaded == 0) {
        return 0;
    }
    *(int*)((char*)model + 0xc) = menuEntry[0];
    return 1;
}
