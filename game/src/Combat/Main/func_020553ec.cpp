#include <globaldefs.h>

#include "World/Object3D.h"
#include "NitroSDK/Filesystem/NarcHandle.h"
#include "NitroSDK/Filesystem/FileAccessor.h"
#include "NitroSDK/Filesystem/LowNitroHandle.h"
#include "Resource/ResourceMutex.h"
#include "std_library_functions.h"

struct EffectResource_020553ac {
    int id_0_;
    int pAllocator_4_;
    int pTextureArena_8_;
    int pFileData_c_;
    int fileSize_10_;
    Object3D unknown_14_;
    char beffResource_c0_[0x1e8 - 0xc0];
    int hasBeffFile_1e8_;
    int pNext_1ec_;
};

extern "C" void InitBeffResource_02054f80(void* beffResource);
extern "C" ARM int LoadBeffResource_02055180(void* beffResource, void* allocator, void* beffFile, void* beffFileSize);

extern const char data_020f04b4[];
extern const char gBeffExtension_020f04b8[];

// USA: LoadEffectResourceArchive_020553ec
extern "C" ARM int LoadEffectResourceArchive_020553ec(void* effect, int effectId, void* allocator, void* fileData, unsigned int fileSize) {
    EffectResource_020553ac* resource = (EffectResource_020553ac*)effect;

    ObjectArchiveLoadInfo loadInfo;
    NarcHandle narc;
    NitroVM machine;
    char filePath[0x50];

    resource->id_0_ = effectId;
    resource->hasBeffFile_1e8_ = 0;
    resource->unknown_14_.Initialize();
    InitBeffResource_02054f80(&resource->beffResource_c0_);
    if (allocator != 0) {
        resource->pAllocator_4_ = (int)allocator;
    }

    loadInfo.unk_0 = 0;
    loadInfo.unk_10 = 0;
    loadInfo.unk_14 = 0;
    loadInfo.unk_18 = 0;
    loadInfo.packageID = 0;
    loadInfo.fileData = fileData;
    loadInfo.unk_8 = (int)fileSize;
    loadInfo.allocator = (SafeAllocator*)allocator;
    resource->unknown_14_.LoadFromCHRArchive(&loadInfo);

    LockResourceMutex();
    if (narc.Initialize(data_020f04b4, (const unsigned char*)fileData)) {
        NitroVM_Initialize(&machine);
        unsigned int fileIndex;
        for (fileIndex = 0; PrepareReadFileInNARCByID(&machine, &narc, fileIndex); fileIndex++) {
            NitroVM_WriteOutFilePath(&machine, filePath, sizeof(filePath));
            if (strstr(filePath, gBeffExtension_020f04b8)) {
                const void* beffFile = narc.GetFileByIndex(fileIndex);
                unsigned int beffFileSize = machine.fileInfo.endOffset - machine.fileInfo.startOffset;
                unsigned int var8 = beffFileSize;
                LoadBeffResource_02055180((void*)&resource->beffResource_c0_, allocator, (void*)beffFile, (void*)var8);
                resource->hasBeffFile_1e8_ = 1;
                NitroVM_FinishRead(&machine);
                break;
            }
            NitroVM_FinishRead(&machine);
        }
        narc.Destroy();
    }
    UnlockResourceMutex();
    if (resource->hasBeffFile_1e8_ == 0) {
        resource->unknown_14_.MaybeSetBCFGAnimation(0, 0);
    }
    return 1;
}
