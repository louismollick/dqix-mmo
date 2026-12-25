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
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Filesystem/FileIO.h"

struct Struct_ov001_0215bcc0;

extern "C" void* __clear(void* arg0, int arg1);
void* LoadFileIntoMemory(const char* path, void* buf, unsigned int* outLen);

struct ObjectArchiveLoadInfo_0203d028_11;
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(struct ObjectArchiveLoadInfo_0203d028_11* loadInfo);

extern char data_ov015_02194078;

// USA: LoadViewerExtraMotion_ov015_0218cb2c
extern "C" ARM void LoadViewerExtraMotion_ov015_0218cb2c(void* model, int motionFileName) {
    unsigned char* viewerModel = (unsigned char*)model;
    ((Object3D*)((struct Struct_ov001_0215bcc0*)*(void**)(viewerModel + 0x24)))->RemoveAnimationPackageByID(3);
    if (motionFileName != 0) {
        SafeAllocator animationAllocator;
        animationAllocator.CreateTypeA(*(void**)(viewerModel + 0x14), *(unsigned int*)(viewerModel + 0x18));
        animationAllocator.Reset();

        char chrPath[0x80];
        __clear(chrPath, 0x80);

        BackgroundLoader::AddLockGlobal();

        unsigned int chrFileSize = 0;
        sprintf(chrPath, &data_ov015_02194078, motionFileName);
        void* chrFileData = LoadFileIntoMemory(chrPath, &g_fileScratchSpace, &chrFileSize);

        if (chrFileData != 0) {
            ObjectArchiveLoadInfo loadInfo;
            ClearObjectArchiveLoadInfo_0203dafc((struct ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
            loadInfo.allocator = &animationAllocator;
            loadInfo.fileData = &g_fileScratchSpace;
            loadInfo.unk_8 = chrFileSize;
            loadInfo.unk_10 = 1;
            loadInfo.packageID = 3;
            ((Object3D*)(*(void**)(viewerModel + 0x24)))->LoadFromCCHROrCMOTArchive(&loadInfo, 0);
        }

        BackgroundLoader::RemoveLockGlobal();
        animationAllocator.Destroy();
    }
    ((Object3D*)(*(unsigned char**)(viewerModel + 0x24)))->StopCurrentAnimation();
    ((Object3D*)(*(void**)(viewerModel + 0x24)))->MaybeSetBCFGAnimation(0, *(int*)(viewerModel + 0x44));
}
