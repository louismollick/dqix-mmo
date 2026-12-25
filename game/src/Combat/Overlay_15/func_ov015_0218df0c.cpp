#if defined(jpn)
#define R(j,u) (j)
#define func_ov008_021889f8 func_ov008_0218973c
#define data_ov005_0215cd20 data_ov005_0215e100
#define data_ov014_021894b8 data_ov014_0218a2f8
#define data_ov015_02193cfc data_ov015_0219482c
#define data_ov015_02194078 data_ov015_02194bb8
#define func_ov008_02188730 func_ov008_02189444
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "std_library_functions.h"
#include "Filesystem/BackgroundLoader.h"
#include "World/Object3D.h"
#include "Graphics/TextureArena.h"
extern unsigned char g_fileScratchSpace[0x30000];

extern "C" void* __clear(void* arg0, int arg1);
void* LoadFileIntoMemory(const char* path, void* buf, unsigned int* outLen);

struct TextureVRAMArea_0203d028;
struct Vector3i;

struct ObjectArchiveLoadInfo_0203d028_11;
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(struct ObjectArchiveLoadInfo_0203d028_11* loadInfo);

struct Struct_ov015_02193cfc { unsigned int unknown_0_[3]; };

extern char gNPCModelPathFormat_ov015_02194129;
extern struct Struct_ov015_02193cfc data_ov015_02193cfc;

// USA: LoadViewerNPCModel_ov015_0218df0c
extern "C" ARM int LoadViewerNPCModel_ov015_0218df0c(void* model, int* menuEntry) {
    if (menuEntry[1] == 0) {
        return 0;
    }

    char chrPath[0x20];
    __clear(chrPath, 0x20);

    ((SafeAllocator*)(*(void**)((char*)model + 8)))->Reset();

    int isLoaded = 1;
    struct TextureVRAMArea_0203d028* textureArena = *(struct TextureVRAMArea_0203d028**)*(void**)((char*)model + 4);
    ((TextureArena*)(textureArena))->Reset();
    ((TextureArena*)((char*)textureArena))->Restore();

    sprintf(chrPath, &gNPCModelPathFormat_ov015_02194129, menuEntry[1]);

    BackgroundLoader::AddLockGlobal();

    unsigned int chrFileSize = 0;
    void* loadedFile = LoadFileIntoMemory(chrPath, &g_fileScratchSpace, &chrFileSize);

    if (loadedFile == 0) {
        isLoaded = 0;
    } else {
        ObjectArchiveLoadInfo loadInfo;
        ClearObjectArchiveLoadInfo_0203dafc((struct ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
        SafeAllocator* modelAllocator = *(SafeAllocator**)((char*)model + 8);
        unsigned int fileSize = chrFileSize;
        void* chrFileData = &g_fileScratchSpace;
        int isCopiedToAllocator = isLoaded;
        loadInfo.fileData = chrFileData;
        loadInfo.unk_8 = fileSize;
        loadInfo.allocator = modelAllocator;
        loadInfo.unk_10 = isCopiedToAllocator;
        ((Object3D*)(*(void**)((char*)model + 0x24)))->LoadFromCCHROrCMOTArchive(&loadInfo, 0);

        struct Struct_ov015_02193cfc scale = data_ov015_02193cfc;
        ((Object3D*)((unsigned char*)*(void**)((char*)model + 0x24)))->SetScale((Vector3i const*)&scale);

        ((Object3D*)(*(void**)((char*)model + 0x24)))->MaybeSetBCFGAnimation(0, *(int*)((char*)model + 0x44));
    }

    BackgroundLoader::RemoveLockGlobal();
    ((TextureArena*)((char*)textureArena))->Save();

    int isSuccess;
    if (isLoaded == 0) {
        isSuccess = 0;
    } else {
        *(int*)((char*)model + 0xc) = menuEntry[0];
        isSuccess = 1;
    }
    return isSuccess;
}
