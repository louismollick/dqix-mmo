#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Filesystem/FileIO.h"

struct Struct_02013fb4;

struct Struct_0209c0c0 {
    unsigned short ids_0_[12];
    unsigned short count_18_;
};

struct Struct_ov017_021b5070 {
    char unknown_0_[0x10];
    int monsterAllocator_10_;
    SafeAllocator* pStringAllocator_14_;
#if defined(jpn)
    char unknown_18_[0x40 - 0x18];
#else
    char unknown1_18_[0x44 - 0x18];
#endif

    Struct_0209c0c0 monsterIds_44_;
    char unknown_5e_[0x60 - 0x5e];
    char fieldEncounterGroups_60_[0x124 - 0x60];
    char battleEncounterGroups_124_[1];
};

struct Struct_ov017_021b5070_2 {
    char unknown_0_[8];
    Struct_ov017_021b5070* pActiveZone_8_;
    int loadTaskId_c_;
    unsigned char step_10_;
    char unknown_11_[3];
    unsigned char* pPaddingSizes_14_;
};

extern "C" void __clear(void* arg0, int arg1);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" unsigned short CopyZoneMonsterIds_0209c0c0(Struct_0209c0c0* source, Struct_0209c0c0* destination);
extern "C" void RunBattleEncounterScript_0209af58(void* battleEncounterGroups, Struct_02013fb4* fileData, int fileSize, int monsterAllocator, int fieldEncounterGroups);

void* LoadFileIntoMemory(const char* path, void* buffer, unsigned int* outLength);

extern unsigned char g_fileScratchSpace[0x30000] __attribute__((aligned(4)));
extern char gMonsterPaddingSizeTablePath_ov017_021d7b85[];
extern char gMonsterDataPath_ov017_021d7b9b[];
extern char gMonsterDataFileName_ov017_021d7bb1[];
#if defined(jpn)
extern char gMonsterDataPath_ov017_jpn_021d82c5[];
#endif

// USA: LoadBattleEncounterGroups_ov017_021b5070
extern "C" ARM void LoadBattleEncounterGroups_ov017_021b5070(Struct_ov017_021b5070_2* task) {
    GameState::GetInstance();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    if (!loader->GetTaskStatus(task->loadTaskId_c_)) return;
    if (loader->GetDetailedTaskStatus(task->loadTaskId_c_) == 2) {
        unsigned int fileSize;
        void* fileData;
        loader->GetLoadedFileByID(task->loadTaskId_c_, &fileData, &fileSize);
        if (fileData != NULL) {
            Struct_ov017_021b5070* activeZone = task->pActiveZone_8_;
#if defined(jpn)
            RunBattleEncounterScript_0209af58(activeZone->battleEncounterGroups_124_, (Struct_02013fb4*)fileData, fileSize, activeZone->monsterAllocator_10_, (int)activeZone->fieldEncounterGroups_60_);
#else
            RunBattleEncounterScript_0209af58(activeZone->battleEncounterGroups_124_, (Struct_02013fb4*)fileData, fileSize, task->pActiveZone_8_->monsterAllocator_10_, (int)activeZone->fieldEncounterGroups_60_);
#endif

        }
    }
    loader->RemoveTask(task->loadTaskId_c_);
    task->loadTaskId_c_ = -1;
#if defined(jpn)
    task->loadTaskId_c_ = loader->QueueLoadFile(gMonsterDataPath_ov017_jpn_021d82c5, NULL);

#else
    Struct_ov017_021b5070* monsterIdsZone = task->pActiveZone_8_;
    unsigned short monsterIds[12];
    __clear(monsterIds, sizeof(monsterIds));
    short monsterCount = CopyZoneMonsterIds_0209c0c0(&monsterIdsZone->monsterIds_44_, (Struct_0209c0c0*)monsterIds);
    SafeAllocator* stringAllocator = task->pActiveZone_8_->pStringAllocator_14_;
    unsigned char* paddingSizes;
    if (stringAllocator == NULL) {
        paddingSizes = NULL;
    } else if ((unsigned short)monsterCount == 0) {
        paddingSizes = NULL;
    } else {
        unsigned int tableFileSize;
        BackgroundLoader::AddLockGlobal();
        BackgroundLoader::FreeAllocationsGlobal();
        short* paddingSizeTable = (short*)LoadFileIntoMemory(gMonsterPaddingSizeTablePath_ov017_021d7b85, g_fileScratchSpace, &tableFileSize);
        BackgroundLoader::RemoveLockGlobal();
        if (paddingSizeTable == NULL) {
            paddingSizes = NULL;
        } else if (tableFileSize == 0) {
            paddingSizes = NULL;
        } else {
            unsigned char* tablePaddingSizes;
            int tableMonsterCount;
            int tableIndex;
            int i;
            tableMonsterCount = paddingSizeTable[0];
            tablePaddingSizes = (unsigned char*)paddingSizeTable + (tableMonsterCount * 2 + 2);
            paddingSizes = (unsigned char*)stringAllocator->Allocate(0xc);
            memset(paddingSizes, 0, 0xc);
            for (i = 0; i < (unsigned short)monsterCount; i++) {
                short monsterId = monsterIds[i];
                short* tableMonsterId = paddingSizeTable + 1;
                for (tableIndex = 0; tableIndex < tableMonsterCount; tableIndex++) {
                    if (*tableMonsterId++ == monsterId) break;
                }
                if (tableIndex >= 0 && tableIndex < tableMonsterCount) {
                    paddingSizes[i] = tablePaddingSizes[tableIndex];
                }
            }
        }
    }
    task->pPaddingSizes_14_ = paddingSizes;
    task->loadTaskId_c_ = loader->QueueLoadFileInGP2(gMonsterDataPath_ov017_021d7b9b, gMonsterDataFileName_ov017_021d7bb1, NULL);

#endif
    task->step_10_ = 6;
}
