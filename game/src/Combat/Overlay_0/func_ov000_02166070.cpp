#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/GPC.h"
extern unsigned char g_fileScratchSpace[0x30000];
#include "Filesystem/FileIO.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"
#include "Resource/MonsterDefinition.h"
#include "Graphics/TextureArena.h"


extern char gMonsterFileNameFormat_ov000_02183a47[];
extern char gCCHRExtension_ov000_02183a4e[];
extern char gCMOTExtension_ov000_02183a54[];
extern char data_ov000_021839e2[];
extern char gStringFormat_020ef078[];

struct Struct_02013fb4;
struct Struct_02070b6c_3 { unsigned char unknown_0_[0xc]; };
struct ObjectArchiveLoadInfo_0203d028_11 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
    SafeAllocator* unknown_c_;
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
    int unknown_1c_;
};
struct TextureVRAMArea_0203d028;

struct Struct_ov000_02166070_3 { int pName_0_; const char* pModelName_4_; };
struct Struct_ov000_02166070_4 {
    unsigned char unknown_0_[0x14]; unsigned int soundSets_14_; unsigned char unknown_18_[0x14]; char name_2c_[1]; };
struct Struct_020484f8_2 { Struct_ov000_02166070_3* unknown_0_; Struct_ov000_02166070_4* unknown_4_; int unknown_8_; };

struct Struct_ov000_02166070 {
    unsigned char unknown_0_[0x678];
    Struct_0206ef48 monsterTable_678_;
    Struct_02070b6c_3 monsterBattleDataTable_684_;
};
struct Struct_ov000_02166070_2 {
    unsigned char unknown_0_[0x44];
    SafeAllocator enemyAllocator_44_;
#if defined(jpn)
    unsigned char unknown_58_[0x138 - 0x44 - sizeof(SafeAllocator)];
    char textureArena_14c_[0x70];
    char enemyTextureArena_1bc_[0x21c - 0x1a8];
    Struct_ov000_02166070* pBattleSetup_2a0_;
    unsigned char unknown_220_[0xe34 - 0x220];
#else
    unsigned char unknown1_58_[0x14c - 0x44 - sizeof(SafeAllocator)];
    char textureArena_14c_[0x70];
    char enemyTextureArena_1bc_[0x2a0 - 0x1bc];
    Struct_ov000_02166070* pBattleSetup_2a0_;
    unsigned char unknown_2a4_[0xeb8 - 0x2a4];
#endif
    Object3D* pEnemyModels_eb8_[4];
};

extern "C" Struct_ov000_02166070_3* FindMonsterData_0206f4f0(Struct_0206f01c_2*, int);
extern "C" void InitEnemyModel_020484d0(void*);
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(struct ObjectArchiveLoadInfo_0203d028_11*);
extern "C" Struct_ov000_02166070_4* FindMonsterBattleData_02070fd0(struct Struct_02070b6c_3*, int);
extern "C" void ParseBACTData_ov000_0216d1c4(int, struct Struct_02013fb4*, int, int*);
extern "C" void func_020484f8(Object3D*, Struct_020484f8_2*);
extern "C" void _ZN8Object3D10SetField78Et(Object3D*, unsigned int);
extern "C" void _ZN8Object3D10SetField7aEt(Object3D*, unsigned int);

// USA: LoadEnemyModel_ov000_02166070
extern "C" ARM void LoadEnemyModel_ov000_02166070(Struct_ov000_02166070_2* battleScene, GPCReadPair* reader, int modelIndex, int monsterId, int isLockReleasedOnFailure, unsigned int bufferOffset) {
    Struct_ov000_02166070* battleSetup = battleScene->pBattleSetup_2a0_;
    Struct_0206f01c_2* monsterTable = &battleSetup->monsterTable_678_.table_0_;
    SafeAllocator* enemyAllocator = &battleScene->enemyAllocator_44_;
    Struct_02070b6c_3* monsterBattleDataTable = &battleSetup->monsterBattleDataTable_684_;
    char filename[0x10];
    struct ObjectArchiveLoadInfo_0203d028_11 loadInfo;
    Struct_020484f8_2 enemyData;
    unsigned int monsterFileSize;
    const void* fileData;
    unsigned int fileSize;
    unsigned int cchrFileSize;
    unsigned int cmotFileSize;
    const void* modelBACTData;
    unsigned int modelBACTSize;
    Struct_ov000_02166070_3* monsterData = FindMonsterData_0206f4f0(monsterTable, (short)monsterId);
    if (monsterData == 0) return;
    sprintf(filename, gMonsterFileNameFormat_ov000_02183a47, monsterData->pModelName_4_);
    if (!DecompressFileFromGPCByName(&reader->pGPCFile, &reader->machine, g_fileScratchSpace + bufferOffset, &monsterFileSize, 0x30000 - bufferOffset, filename)) {
        reader->Reset();
        if (isLockReleasedOnFailure) BackgroundLoader::RemoveLockGlobal();
        return;
    }
    if (!FindFilesInNarcBySubstring(g_fileScratchSpace + bufferOffset, gCCHRExtension_ov000_02183a4e, &fileData, &fileSize, 1)) {
        reader->Reset();
        if (isLockReleasedOnFailure) BackgroundLoader::RemoveLockGlobal();
        return;
    }
    void* cchrFileData = DecompressLZ77FileIntoAllocatedSpace(&(*enemyAllocator), fileData, &cchrFileSize);
    if (!FindFilesInNarcBySubstring(g_fileScratchSpace + bufferOffset, gCMOTExtension_ov000_02183a54, &fileData, &fileSize, 1)) {
        reader->Reset();
        if (isLockReleasedOnFailure) BackgroundLoader::RemoveLockGlobal();
        return;
    }
    void* cmotFileData = DecompressLZ77FileIntoAllocatedSpace(&(*enemyAllocator), fileData, &cmotFileSize);
    if (!FindFilesInNarcBySubstring(g_fileScratchSpace + bufferOffset, data_ov000_021839e2, &modelBACTData, &modelBACTSize, 1)) {
        modelBACTData = 0;
        modelBACTSize = 0;
    }
    Object3D* enemyModel = (Object3D*)enemyAllocator->Allocate(0xb8);
    if (enemyModel == 0) {
        reader->Reset();
        if (isLockReleasedOnFailure) BackgroundLoader::RemoveLockGlobal();
        return;
    }
    InitEnemyModel_020484d0(enemyModel);
    enemyModel->unknown_2_ = monsterId;
    ((TextureArena*)(battleScene->enemyTextureArena_1bc_))->Restore();
    ClearObjectArchiveLoadInfo_0203dafc(&loadInfo);
    loadInfo.unknown_4_ = (int)cchrFileData;
    loadInfo.unknown_8_ = cchrFileSize;
    loadInfo.unknown_c_ = enemyAllocator;
    enemyModel->LoadFromCCHROrCMOTArchive((ObjectArchiveLoadInfo*)&loadInfo, 0);
    ((TextureArena*)(battleScene->enemyTextureArena_1bc_))->Save();
    ClearObjectArchiveLoadInfo_0203dafc(&loadInfo);
    loadInfo.unknown_4_ = (int)cmotFileData;
    loadInfo.unknown_8_ = cmotFileSize;
    loadInfo.unknown_c_ = enemyAllocator;
    enemyModel->LoadFromCCHROrCMOTArchive((ObjectArchiveLoadInfo*)&loadInfo, 0);
    enemyData.unknown_4_ = FindMonsterBattleData_02070fd0(monsterBattleDataTable, monsterId);
    enemyData.unknown_0_ = FindMonsterData_0206f4f0(monsterTable, monsterId << 16 >> 16);
    sprintf(enemyData.unknown_4_->name_2c_, gStringFormat_020ef078, enemyData.unknown_0_->pName_0_);
    if (modelBACTData == 0) {
        enemyData.unknown_8_ = 0;
    } else {
        ParseBACTData_ov000_0216d1c4((int)enemyAllocator, (Struct_02013fb4*)modelBACTData, modelBACTSize, &enemyData.unknown_8_);
    }
    func_020484f8(enemyModel, &enemyData);
    unsigned int soundSetToLoad = (unsigned short)enemyData.unknown_4_->soundSets_14_;
    unsigned int soundSet;
    _ZN8Object3D10SetField78Et(enemyModel, (soundSet = enemyData.unknown_4_->soundSets_14_ >> 16, soundSetToLoad));
    _ZN8Object3D10SetField7aEt(enemyModel, soundSet);
    battleScene->pEnemyModels_eb8_[modelIndex] = enemyModel;
    if (monsterId == 0x13f || monsterId == 0x13d || monsterId == 0x321) {
        ((TextureArena*)((struct TextureVRAMArea_0203d028*)battleScene->textureArena_14c_))->Reset();
        ((TextureArena*)(battleScene->textureArena_14c_))->Restore();
        ((TextureArena*)(battleScene->textureArena_14c_))->Initialize(0x800, 0);
        ((TextureArena*)(battleScene->textureArena_14c_))->Initialize(0xb800, 0x400);
    }
}
