#include <globaldefs.h>
#include "Filesystem/GPC.h"
#include "Filesystem/FileIO.h"
#include "Combat/Overlay15ViewerContext.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "std_library_functions.h"

extern "C" void* InitGPCReadPair_02079a3c(void* readPair);
extern "C" void* __clear(void* arg0, int arg1);
extern char gCharacterModelArchivePath_ov015_02194094[27] __attribute__((aligned(4)));
extern char gViewerAnimationFileNameFormat_ov015_021940af[9];
extern char gViewerAnimationConfigFileNameFormat_ov015_021940b8[8];
extern char gStandAnimationName_ov015_0219408e[6];

// USA: LoadViewerDollAnimations_ov015_0218c920
extern "C" ARM void LoadViewerDollAnimations_ov015_0218c920(void* model, int arg1) {
    Struct_ov015_0218bcb0* viewerModel = static_cast<Struct_ov015_0218bcb0*>(model);
    SafeAllocator animationAllocator;
    animationAllocator.CreateTypeA(viewerModel->pAnimationBuffer_14_, viewerModel->animationBufferSize_18_);
    animationAllocator.Reset();
    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();
    unsigned int decompressedLength = 0;
    unsigned char* outputBuffer = g_fileScratchSpace;
    unsigned int outputCapacity = 0x30000;
    GPCReadPair gpcReadPair;
    InitGPCReadPair_02079a3c(&gpcReadPair);
    if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&gpcReadPair.pGPCFile, &gpcReadPair.machine, gCharacterModelArchivePath_ov015_02194094, outputBuffer, &decompressedLength, outputCapacity, false, 0)) {
        outputBuffer += decompressedLength;
        outputCapacity -= decompressedLength;
        viewerModel->pModelObjects_24_[0].RemoveAllAnimationPackages();
        viewerModel->pModelObjects_24_[2].RemoveAllAnimationPackages();
        viewerModel->pModelObjects_24_[3].RemoveAllAnimationPackages();
        viewerModel->pModelObjects_24_[7].RemoveAllAnimationPackages();
        viewerModel->pModelObjects_24_[8].RemoveAllAnimationPackages();
        viewerModel->pModelObjects_24_[9].RemoveAllAnimationPackages();
        viewerModel->pModelObjects_24_[6].RemoveAllAnimationPackages();
        viewerModel->pModelObjects_24_[5].RemoveAllAnimationPackages();
        viewerModel->pModelObjects_24_[1].RemoveAllAnimationPackages();
        char animationBaseName[0x80];
        char filename[0x80];
        __clear(animationBaseName, 0x80);
        __clear(filename, 0x80);
        func_ov015_0218c274(viewerModel, animationBaseName, 0);
        sprintf(filename, gViewerAnimationFileNameFormat_ov015_021940af, animationBaseName);
        DecompressFileFromGPCByName(&gpcReadPair.pGPCFile, &gpcReadPair.machine, outputBuffer, &decompressedLength, outputCapacity, filename);
        viewerModel->pModelObjects_24_[0].LoadType0AnimationFromFileInMemory(0, &animationAllocator, outputBuffer, decompressedLength);
        unsigned int animationFileSize = decompressedLength;
        outputCapacity -= animationFileSize;
        sprintf(filename, gViewerAnimationConfigFileNameFormat_ov015_021940b8, animationBaseName);
        DecompressFileFromGPCByName(&gpcReadPair.pGPCFile, &gpcReadPair.machine, outputBuffer + animationFileSize, &decompressedLength, outputCapacity, filename);
        viewerModel->pModelObjects_24_[0].LoadType0AnimationPackageFromBCFGScript(&animationAllocator, outputBuffer + animationFileSize, decompressedLength);
        animationAllocator.Destroy();
        viewerModel->pModelObjects_24_[0].StopCurrentAnimation();
        viewerModel->pModelObjects_24_[0].MaybeSetRegularAnimation(gStandAnimationName_ov015_0219408e, 0);
    }
    BackgroundLoader::RemoveLockGlobal();
    gpcReadPair.Reset();
    ZeroDestroyGPCPointer(&gpcReadPair.pGPCFile);
}
