#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Filesystem/GPC.h"
extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
#include "Filesystem/FileIO.h"
#include "Filesystem/BackgroundLoader.h"
#include "Graphics/TextureArena.h"

struct Struct_0206f01c_2;
struct Struct_02070b6c_3;
struct TextureVRAMArea_0203d028;
struct ObjectArchiveLoadInfo_0203d028_11;

extern "C" void* FindMonsterData_0206f4f0(Struct_0206f01c_2*, int);
extern "C" void* FindMonsterBattleData_02070fd0(Struct_02070b6c_3*, int);
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(struct ObjectArchiveLoadInfo_0203d028_11*);

extern "C" void* __clear(void* arg0, int arg1);
extern "C" void InitGPCReadPair_02079a3c(void*);
extern "C" void _ZN8Object3D10SetField7aEt(Object3D*, unsigned int);
extern "C" void LoadExtraSoundSet_0205ebc0(void*, int, int);

struct Struct_ov015_0218dbec_4 {
    int pName_0_;
    int pModelName_4_;
    char unknown_8_[0x14 - 8];
    unsigned int soundSets_14_;
};

struct Struct_ov015_0218dbec {
    char unknown_0_[8];
    short monsterId_8_;
};

struct Struct_ov015_0218dbec_2 {
    char unknown_0_[0x64];
    char monsterTable_64_[0xc];
    char monsterBattleDataTable_70_[0x1a1 - 0x70];
    unsigned char isFieldMonster_1a1_;
};

struct Struct_ov015_02193cf0 { unsigned int unknown_0_[3]; };

struct Struct_ov015_0218dbec_3 {
    Struct_ov015_0218dbec_2* pScene_0_;
    char** pTextureArenaSlot_4_;
    SafeAllocator* pModelAllocators_8_;
    int pName_c_;
    Struct_ov015_0218dbec_4* pMonsterData_10_;
    char unknown_14_[0x24 - 0x14];
    Object3D* pModelObjects_24_;
    char unknown_28_[0x44 - 0x28];
    int animationFlags_44_;
};

extern char gFieldMonsterFileNameFormat_ov015_021940f5;
extern char gMonsterFileNameFormat_ov015_021940fe;
extern char gEnemyModelArchivePath_ov015_02194105;
extern char gCCHRExtension_ov015_0219411d;
extern char gCMOTExtension_ov015_02194123;
extern struct Struct_ov015_02193cf0 data_ov015_02193cf0;
extern int gSoundEffectManager_02108760;

// USA: LoadViewerMonsterModel_ov015_0218dbec
extern "C" ARM int LoadViewerMonsterModel_ov015_0218dbec(Struct_ov015_0218dbec_3* model, Struct_ov015_0218dbec* menuEntry) {
    model->pMonsterData_10_ = (Struct_ov015_0218dbec_4*)FindMonsterData_0206f4f0((Struct_0206f01c_2*)(model->pScene_0_->monsterTable_64_), menuEntry->monsterId_8_);
    if (model->pMonsterData_10_ == 0) {
        return 0;
    }

    char filename[0x10];
    __clear(filename, 0x10);
    model->pModelAllocators_8_->Reset();

    int isLoaded = 1;
    char* textureArena = *model->pTextureArenaSlot_4_;
    ((TextureArena*)((TextureVRAMArea_0203d028*)textureArena))->Reset();
    ((TextureArena*)(textureArena))->Restore();

    if (model->pScene_0_->isFieldMonster_1a1_ != 0) {
        sprintf(filename, &gFieldMonsterFileNameFormat_ov015_021940f5, model->pMonsterData_10_->pModelName_4_);
    } else {
        sprintf(filename, &gMonsterFileNameFormat_ov015_021940fe, model->pMonsterData_10_->pModelName_4_);
    }

    BackgroundLoader::AddLockGlobal();
    BackgroundLoader::FreeAllocationsGlobal();

    GPCReadPair gpcReadPair;
    InitGPCReadPair_02079a3c(&gpcReadPair);
    unsigned int headerDecompressedLength;
    if (LoadAndDecompressGPCHeaderAndInnerFileInfo(&gpcReadPair.pGPCFile, &gpcReadPair.machine, &gEnemyModelArchivePath_ov015_02194105, g_fileScratchSpace, &headerDecompressedLength, 0x30000, false, 0)) {
        unsigned int decompressedLength;
        char* outputBuffer = (char*)g_fileScratchSpace + headerDecompressedLength;
        if (DecompressFileFromGPCByName(&gpcReadPair.pGPCFile, &gpcReadPair.machine, outputBuffer, &decompressedLength, 0x30000 - headerDecompressedLength, filename)) {
            const void* fileData = 0;
            unsigned int fileSize = 0;
            unsigned int cchrFileSize = 0;
            unsigned int cmotFileSize = 0;
            void* cchrFileData = 0;
            void* cmotFileData = 0;
            if (FindFilesInNarcBySubstring(outputBuffer, &gCCHRExtension_ov015_0219411d, &fileData, &fileSize, 1)) {
                cchrFileData = DecompressLZ77FileIntoAllocatedSpace(&(*model->pModelAllocators_8_), fileData, &cchrFileSize);
            }
            if (FindFilesInNarcBySubstring(outputBuffer, &gCMOTExtension_ov015_02194123, &fileData, &fileSize, 1)) {
                cmotFileData = DecompressLZ77FileIntoAllocatedSpace(&(*model->pModelAllocators_8_), fileData, &cmotFileSize);
            }
            ObjectArchiveLoadInfo loadInfo;
            if (cchrFileData != 0) {
                ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
                loadInfo.allocator = model->pModelAllocators_8_;
                loadInfo.unk_8 = cchrFileSize;
                loadInfo.fileData = cchrFileData;
                loadInfo.unk_10 = 1;
                model->pModelObjects_24_->LoadFromCCHROrCMOTArchive(&loadInfo, 0);
            }
            if (cmotFileData != 0) {
                ClearObjectArchiveLoadInfo_0203dafc((ObjectArchiveLoadInfo_0203d028_11*)&loadInfo);
                loadInfo.allocator = model->pModelAllocators_8_;
                loadInfo.unk_8 = cmotFileSize;
                loadInfo.fileData = cmotFileData;
                loadInfo.unk_10 = 1;
                model->pModelObjects_24_->LoadFromCCHROrCMOTArchive(&loadInfo, 0);
            }
            Struct_ov015_02193cf0 scale = data_ov015_02193cf0;
            model->pModelObjects_24_->SetScale((const Vector3fix*)&scale);
            model->pModelObjects_24_->MaybeSetBCFGAnimation(0, model->animationFlags_44_);
        } else {
            isLoaded = 0;
        }
        gpcReadPair.Reset();
    } else {
        isLoaded = 0;
    }

    BackgroundLoader::RemoveLockGlobal();
    ((TextureArena*)(textureArena))->Save();

    int isSuccess;
    if (isLoaded == 0) {
        isSuccess = 0;
        gpcReadPair.Reset();
        ZeroDestroyGPCPointer(&gpcReadPair.pGPCFile);
        return isSuccess;
    } else {
        Struct_ov015_0218dbec_4* monsterBattleData = (Struct_ov015_0218dbec_4*)FindMonsterBattleData_02070fd0((Struct_02070b6c_3*)(model->pScene_0_->monsterBattleDataTable_70_), (unsigned short)menuEntry->monsterId_8_);
        if (monsterBattleData != 0) {
            model->pModelObjects_24_->SetField78(monsterBattleData->soundSets_14_ & 0xffff);
            _ZN8Object3D10SetField7aEt(model->pModelObjects_24_, monsterBattleData->soundSets_14_ >> 16);
            LoadExtraSoundSet_0205ebc0(&gSoundEffectManager_02108760, monsterBattleData->soundSets_14_ & 0xffff, monsterBattleData->soundSets_14_ >> 16);
        }
        model->pName_c_ = model->pMonsterData_10_->pName_0_;
        isSuccess = 1;
        gpcReadPair.Reset();
        ZeroDestroyGPCPointer(&gpcReadPair.pGPCFile);
        return isSuccess;
    }
}
