#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void ClearMonsterBattleDataOverrides_020a8e88(void* overrides);
extern "C" void func_020a8fd0(void* arg0, void* arg1, void* arg2, unsigned int arg3, short* arg4, int arg5);
extern "C" void FinishZoneMonsterLoad_ov017_021b5648(void* task);

struct Struct_ov017_021b5458_2 {
    unsigned int monsterId_0_0_ : 12;
    int unknown_4_;
};

struct Struct_ov017_021b5458_3 {
    unsigned int monsterId_0_0_ : 12;
};

struct Struct_0209ad40_3 {
    unsigned char unknown_0_[2];
    unsigned char fieldMonsterCount_2_;
    unsigned char extraMonsterCount_3_;
    struct Struct_ov017_021b5458_2 fieldMonsters_4_[6];
    struct Struct_ov017_021b5458_3 extraMonsters_34_[6];
};

extern "C" struct Struct_0209ad40_3* GetBattleEncounterGroupByIndex_0209b9c0(struct Struct_0209ad40_3* groups, int index);

struct Struct_ov017_021b5458_4 {
    char unknown_0_[0x10];
    void* pMonsterAllocator_10_;
#if defined(jpn)
    char unknown_14_[0x120 - 0x14];
#else
    char unknown1_14_[0x124 - 0x14];
#endif

    struct Struct_0209ad40_3 battleEncounterGroups_124_[6];
    char unknown_2ec_[0x30c - 0x2ec];
    unsigned char monsterBattleDataOverrides_30c_[0xc];
};

struct Struct_ov017_021b5458 {
    char unknown_0_[8];
    struct Struct_ov017_021b5458_4* pActiveZone_8_;
    int loadTaskId_c_;
};

// USA: LoadMonsterBattleDataOverrides_ov017_021b5458
extern "C" ARM void LoadMonsterBattleDataOverrides_ov017_021b5458(struct Struct_ov017_021b5458* task) {
    struct Struct_ov017_021b5458_4* activeZone;
    GameState::GetInstance();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    func_0202ae18();
    if (!loader->GetTaskStatus(task->loadTaskId_c_)) {
        return;
    }

    if (loader->GetDetailedTaskStatus(task->loadTaskId_c_) == 2) {
        unsigned int fileSize;
        void* fileData;
        loader->GetLoadedFileByID(task->loadTaskId_c_, &fileData, &fileSize);
        if (fileData != 0) {
            short monsterIds[64];
            __clear(monsterIds, 0x80);
            short monsterCount = 0;
            activeZone = task->pActiveZone_8_;
            for (int i = 0; i < 6; i++) {
                struct Struct_0209ad40_3* group = GetBattleEncounterGroupByIndex_0209b9c0(activeZone->battleEncounterGroups_124_, i);
                if (group == 0) {
                    continue;
                }
                for (int j = 0; j < group->fieldMonsterCount_2_; j++) {
                    unsigned int monsterId = group->fieldMonsters_4_[j].monsterId_0_0_;
                    int isNewMonsterId = 1;
                    for (int k = 0; k < monsterCount; k++) {
                        if (monsterId == monsterIds[k]) {
                            isNewMonsterId = 0;
                            break;
                        }
                    }
                    if (isNewMonsterId) {
                        monsterIds[monsterCount++] = monsterId;
                    }
                }
                for (int j = 0; j < group->extraMonsterCount_3_; j++) {
                    unsigned int monsterId = group->extraMonsters_34_[j].monsterId_0_0_;
                    int isNewMonsterId = 1;
                    for (int k = 0; k < monsterCount; k++) {
                        if (monsterId == monsterIds[k]) {
                            isNewMonsterId = 0;
                            break;
                        }
                    }
                    if (isNewMonsterId) {
                        monsterIds[monsterCount++] = monsterId;
                    }
                }
            }
            activeZone = task->pActiveZone_8_;
            ClearMonsterBattleDataOverrides_020a8e88(activeZone->monsterBattleDataOverrides_30c_);
            func_020a8fd0(activeZone->monsterBattleDataOverrides_30c_, task->pActiveZone_8_->pMonsterAllocator_10_, fileData, fileSize, monsterIds, monsterCount);
        }
    }

    loader->RemoveTask(task->loadTaskId_c_);
    task->loadTaskId_c_ = -1;
    FinishZoneMonsterLoad_ov017_021b5648(task);
}
