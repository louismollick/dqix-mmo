#include <globaldefs.h>
#if defined(jpn)
#define data_ov015_02194052 data_ov015_02194b92
#define data_ov015_02194078 data_ov015_02194bb8
#endif
#include "std_library_functions.h"
#include "Filesystem/GPC.h"
#include "Filesystem/FileIO.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Combat/Overlay15ViewerContext.h"

extern "C" void* __clear(void* arg0, int arg1);
extern "C" void InitGPCReadPair_02079a3c(void* readPair);

struct ObjectArchiveLoadInfo_0203d028_11;
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(struct ObjectArchiveLoadInfo_0203d028_11* loadInfo);

extern char gCharacterAnimationArchivePath_ov015_02194020[27] __attribute__((aligned(4)));
extern char gCharacterAnimationFileNameFormat_ov015_0219403b[7];
extern char gViewerAttackAnimationFileNameFormat_ov015_02194042[8];
extern char gViewerMagicAnimationFileNameFormat_ov015_0219404a[8];
extern char data_ov015_02194052[17];
extern char gViewerGestureAnimationPathFormat_ov015_02194064[20];
extern char data_ov015_02194078[22];
extern char gStandAnimationName_ov015_0219408e[6];

// USA: LoadViewerPCAnimations_ov015_0218c538
extern "C" ARM void LoadViewerPCAnimations_ov015_0218c538(Struct_ov015_0218bcb0* model, char* motionFileName) {
    model->pModelObjects_24_[0].RemoveAllAnimationPackages();
    model->pModelObjects_24_[1].RemoveAllAnimationPackages();

    SafeAllocator animationAllocator;
    animationAllocator.CreateTypeA(model->pAnimationBuffer_14_, model->animationBufferSize_18_);
    animationAllocator.Reset();

    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();

    char animationBaseName[0x80];
    char filePath[0x80];
    __clear(animationBaseName, 0x80);
    __clear(filePath, 0x80);

    unsigned int fileSize = 0;
    unsigned char* outputBuffer = g_fileScratchSpace;
    unsigned int outputCapacity = 0x30000;
    GPCReadPair gpcReadPair;
    InitGPCReadPair_02079a3c(&gpcReadPair);

    if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&gpcReadPair.pGPCFile, &gpcReadPair.machine, gCharacterAnimationArchivePath_ov015_02194020, outputBuffer, &fileSize, outputCapacity, false, 0)) {
        outputBuffer += fileSize;
        outputCapacity -= fileSize;

        func_ov015_0218c274(model, animationBaseName, 0);
        sprintf(filePath, gCharacterAnimationFileNameFormat_ov015_0219403b, animationBaseName);
        if (DecompressFileFromGPCByName(&gpcReadPair.pGPCFile, &gpcReadPair.machine, outputBuffer, &fileSize, outputCapacity, filePath)) {
            ObjectArchiveLoadInfo loadInfo;
            ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
            loadInfo.allocator = &animationAllocator;
            loadInfo.unk_8 = fileSize;
            loadInfo.fileData = outputBuffer;
            loadInfo.unk_10 = 1;
            model->pModelObjects_24_[0].LoadFromCCHROrCMOTArchive(&loadInfo, 0);
            outputBuffer += fileSize;
            outputCapacity -= fileSize;
        }

        if (model->isBattleMotionSet_48_ == 1) {
            sprintf(filePath, gViewerAttackAnimationFileNameFormat_ov015_02194042, animationBaseName);
            if (DecompressFileFromGPCByName(&gpcReadPair.pGPCFile, &gpcReadPair.machine, outputBuffer, &fileSize, outputCapacity, filePath)) {
                ObjectArchiveLoadInfo attackLoadInfo;
                ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&attackLoadInfo);
attackLoadInfo.allocator = &animationAllocator;
            attackLoadInfo.unk_8 = fileSize;
            attackLoadInfo.fileData = outputBuffer;
            attackLoadInfo.unk_10 = 1;
                model->pModelObjects_24_[0].LoadFromCCHROrCMOTArchive(&attackLoadInfo, 0);
                outputBuffer += fileSize;
                outputCapacity -= fileSize;
            }
            sprintf(filePath, gViewerMagicAnimationFileNameFormat_ov015_0219404a, animationBaseName);
            if (DecompressFileFromGPCByName(&gpcReadPair.pGPCFile, &gpcReadPair.machine, outputBuffer, &fileSize, outputCapacity, filePath)) {
                ObjectArchiveLoadInfo magicLoadInfo;
                ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&magicLoadInfo);
magicLoadInfo.allocator = &animationAllocator;
            magicLoadInfo.unk_8 = fileSize;
            magicLoadInfo.fileData = outputBuffer;
            magicLoadInfo.unk_10 = 1;
                model->pModelObjects_24_[0].LoadFromCCHROrCMOTArchive(&magicLoadInfo, 0);
                outputBuffer += fileSize;
                outputCapacity -= fileSize;
            }
        }

        func_ov015_0218c274(model, animationBaseName, 1);
        if (model->isBattleMotionSet_48_ == 0) {
            sprintf(filePath, gViewerAttackAnimationFileNameFormat_ov015_02194042, animationBaseName);
        } else {
            sprintf(filePath, gCharacterAnimationFileNameFormat_ov015_0219403b, animationBaseName);
        }
        if (DecompressFileFromGPCByName(&gpcReadPair.pGPCFile, &gpcReadPair.machine, outputBuffer, &fileSize, outputCapacity, filePath)) {
            ObjectArchiveLoadInfo extraLoadInfo;
            ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&extraLoadInfo);
            extraLoadInfo.allocator = &animationAllocator;
            extraLoadInfo.unk_8 = fileSize;
            extraLoadInfo.fileData = outputBuffer;
            extraLoadInfo.unk_10 = 1;
            model->pModelObjects_24_[0].LoadFromCCHROrCMOTArchive(&extraLoadInfo, 0);
        }

        gpcReadPair.Reset();
    }

    if (motionFileName != 0) {
        char genderLetter = 'w';
        if (model->gender_3b_ == 0)
            genderLetter = 'm';
        if (*(int*)((char*)model->pScene_0_ + 0x1a4) == 0x1f) {
            sprintf(filePath, data_ov015_02194052, motionFileName);
        } else if (*(int*)((char*)model->pScene_0_ + 0x1a4) == 0x20) {
            sprintf(filePath, gViewerGestureAnimationPathFormat_ov015_02194064, motionFileName, genderLetter);
        } else {
            sprintf(filePath, data_ov015_02194078, motionFileName);
        }
        if (LoadFileIntoMemory(filePath, g_fileScratchSpace, &fileSize)) {
            ObjectArchiveLoadInfo motionLoadInfo;
            ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&motionLoadInfo);
            motionLoadInfo.allocator = &animationAllocator;
            motionLoadInfo.fileData = g_fileScratchSpace;
            motionLoadInfo.unk_8 = fileSize;
            motionLoadInfo.unk_10 = 1;
            motionLoadInfo.packageID = 4;
            model->pModelObjects_24_[0].LoadFromCCHROrCMOTArchive(&motionLoadInfo, 0);
        }
    }

    animationAllocator.Destroy();
    BackgroundLoader::RemoveLockGlobal();
    model->pModelObjects_24_[0].StopCurrentAnimation();
    model->pModelObjects_24_[0].MaybeSetRegularAnimation(gStandAnimationName_ov015_0219408e, 0);
    gpcReadPair.Reset();
    ZeroDestroyGPCPointer(&gpcReadPair.pGPCFile);
}
