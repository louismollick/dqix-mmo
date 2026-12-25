extern unsigned char g_fileScratchSpace[0x30000];
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/GPC.h"
#include "Memory/SafeAllocator.h"
#include "Resource/GameResources.h"
#include "Filesystem/FileIO.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

struct Struct_ov025_021e771c {
    unsigned char unknown_0_[0xc];
};

struct Struct_ov025_021e771c_2 {
    char unknown_0_[0x678];
    Struct_ov025_021e771c monsterTable_678_;
    Struct_ov025_021e771c monsterBattleDataTable_684_;
};

struct Struct_ov025_021e771c_3 {
    char unknown_0_[0x44 - sizeof(SafeAllocator)];
    SafeAllocator unknown_30_[2];
    SafeAllocator* inline_ov025_021e771c(int arg0) { return &unknown_30_[arg0]; }
};

extern "C" Struct_ov025_021e771c_2* func_ov017_021b8478(void* arg0);
extern "C" Struct_ov025_021e771c_3* GetBattleScene_ov000_02160130(void);
extern "C" void func_ov000_02166804(Struct_ov025_021e771c_3* arg0);
void* LoadFileIntoMemory(const char* path, void* dst, unsigned int* outSize);
extern "C" void* ClearMonsterBattleDataTable_020709d8(void* table);
extern "C" void* ClearMonsterTable_0206efc4(void* monsterTable);
extern "C" void BuildMonsterBattleDataTable_02070b6c(void* table, void* allocator, void* fileData, unsigned int fileSize, int monsterIds, int monsterIdCount);
#if defined(jpn)
extern "C" void func_0206f230(void* arg0, void* arg1, void* arg2, unsigned int arg3, int arg4, int arg5);
#else
extern "C" void func_0206f230(void* arg0, void* arg1, void* arg2, unsigned int arg3, int arg4, int arg5, int arg6, int arg7);
#endif

extern "C" unsigned int LoadEnemyModelArchiveHeader_ov000_02166008(void* battleScene, GPCReadPair* reader, int isLoaderLockTaken);
extern "C" void LoadEnemyModel_ov000_02166070(Struct_ov025_021e771c_3* battleScene, GPCReadPair* reader, int modelIndex, int monsterId, int isLockReleasedOnFailure, unsigned int bufferOffset);
extern "C" void func_ov000_0216638c(void* arg0, GPCReadPair* arg1, int arg2);

#if defined(jpn)
extern char gMonsterBattleDataPath_ov025_jpn_021efb1e[];
extern char gMonsterDataPath_ov025_jpn_021efb3a[];
#endif
extern char gMonsterBattleDataPath_ov025_021ef83e[];
extern char gMonsterDataPath_ov025_021ef857[];
extern char gMonsterDataFileName_ov025_021ef86d[];

// USA: ReloadBattleMonsters_ov025_021e771c
extern "C" ARM int ReloadBattleMonsters_ov025_021e771c(short* modelMonsterIds, int modelMonsterCount, int monsterIds, int monsterIdCount) {
    GameResources* gameResources = GetGameResources();
    GameState::GetInstance();
    Struct_ov025_021e771c_2* battleSetup = func_ov017_021b8478(gameResources->unknown_ptr_3718);
    Struct_ov025_021e771c_3* battleScene = GetBattleScene_ov000_02160130();
    func_ov000_02166804(battleScene);
    Struct_ov025_021e771c* monsterTable = &battleSetup->monsterTable_678_;
    Struct_ov025_021e771c* monsterBattleDataTable = &battleSetup->monsterBattleDataTable_684_;
    SafeAllocator* enemyAllocator = battleScene->inline_ov025_021e771c(1);
    BackgroundLoader::AddLockGlobal();
    unsigned int fileSize;
#if defined(jpn)
    void* battleDataFile = LoadFileIntoMemory(gMonsterBattleDataPath_ov025_jpn_021efb1e, g_fileScratchSpace, &fileSize);
#else
    void* battleDataFile = LoadFileIntoMemory(gMonsterBattleDataPath_ov025_021ef83e, g_fileScratchSpace, &fileSize);
#endif

    if (battleDataFile != 0) {
        ClearMonsterBattleDataTable_020709d8(monsterBattleDataTable);
        BuildMonsterBattleDataTable_02070b6c(monsterBattleDataTable, enemyAllocator, battleDataFile, fileSize, monsterIds, monsterIdCount);
#if defined(jpn)
        void* monsterTableFile = LoadFileIntoMemory(gMonsterDataPath_ov025_jpn_021efb3a, g_fileScratchSpace, &fileSize);
#else
        void* monsterTableFile = ExtractFileFromGP2((const char*)(gMonsterDataPath_ov025_021ef857), (const char*)(gMonsterDataFileName_ov025_021ef86d), (unsigned int*)(&fileSize));
#endif

        if (monsterTableFile != 0) {
            ClearMonsterTable_0206efc4(monsterTable);
#if defined(jpn)
            func_0206f230(monsterTable, enemyAllocator, monsterTableFile, fileSize, monsterIds, monsterIdCount);
#else
            func_0206f230(monsterTable, enemyAllocator, monsterTableFile, fileSize, monsterIds, monsterIdCount, 0, 0);
#endif

            GPCReadPair reader;
            GPCReadPair* readerEnd = &reader;
            readerEnd++;
            ZeroInitGPCPointer(&(readerEnd - 1)->pGPCFile);
            (readerEnd - 1)->ZeroInitializeMachine();
            unsigned int bufferOffset = LoadEnemyModelArchiveHeader_ov000_02166008(battleScene, &reader, 0);
            for (int i = 0; i < modelMonsterCount; i++) {
                LoadEnemyModel_ov000_02166070(battleScene, &reader, i, modelMonsterIds[i], 0, bufferOffset);
            }
            func_ov000_0216638c(battleScene, &reader, 0);
            reader.Reset();
            ZeroDestroyGPCPointer(&reader.pGPCFile);
        }
    }
    BackgroundLoader::RemoveLockGlobal();
    return 1;
}
