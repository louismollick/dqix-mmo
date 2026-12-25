#if defined(jpn)
enum { Enum_ov017_021b4f48_9196 = 0x240c, Enum_ov017_021b4f48_96 = 0x5c };
#else
enum { Enum_ov017_021b4f48_9196 = 0x23ec, Enum_ov017_021b4f48_96 = 0x60 };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Grotto/Main/ActiveGrottoClass.h"

#if defined(jpn)
#define func_0201b5b0 func_0201b328
#endif

struct Struct_02013fb4;

extern "C" char* GetZone3D_02012fe4(void);
extern "C" int GetStoryChapter_0201079c(char* gameState);
extern "C" int GetStoryStep_020107d0(char* gameState);
extern "C" int func_0201b5b0(int arg0);
extern "C" void RunFieldEncounterScript_0209bc98(
    void* groups, struct Struct_02013fb4* fileData, int fileSize, int monsterAllocator,
    int zoneId, int storyChapter, int storyStep);

extern const char gBattleEncounterScriptPath_ov017_021d7b71;

struct Struct_ov017_021b4f48 {
    unsigned short zoneId_0_;
    char unknown_2_[0x10 - 0x2];
    int monsterAllocator_10_;
};

struct Struct_ov017_021b4f48_2 {
    char unknown_0_[8];
    struct Struct_ov017_021b4f48* pActiveZone_8_;
    int loadTaskId_c_;
    unsigned char step_10_;
};

// USA: LoadFieldEncounterGroups_ov017_021b4f48
extern "C" ARM void LoadFieldEncounterGroups_ov017_021b4f48(struct Struct_ov017_021b4f48_2* task) {
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    ActiveGrottoClass* activeGrotto = (ActiveGrottoClass*)((char*)GetZone3D_02012fe4() + Enum_ov017_021b4f48_9196);

    if (loader->GetTaskStatus(task->loadTaskId_c_) == 0) {
        return;
    }
    if (loader->GetDetailedTaskStatus(task->loadTaskId_c_) == BackgroundLoader::TaskStatus_Complete) {
        unsigned int fileSize;
        void* fileData;
        loader->GetLoadedFileByID(task->loadTaskId_c_, &fileData, &fileSize);
        if (fileData != 0) {
            int scriptZoneId = task->pActiveZone_8_->zoneId_0_;
            int storyChapter = GetStoryChapter_0201079c((char*)gameState);
            int storyStep = GetStoryStep_020107d0((char*)gameState);
            if (func_0201b5b0(scriptZoneId)) {
                int monsterRank = activeGrotto->GetFloorMonsterRank(scriptZoneId % 20);
                int environ = activeGrotto->GetActiveGrottoEnviron();
                scriptZoneId = monsterRank + (environ * 100 + 0x9c40);
            }
            RunFieldEncounterScript_0209bc98(
                (char*)task->pActiveZone_8_ + Enum_ov017_021b4f48_96, (struct Struct_02013fb4*)fileData, fileSize,
                task->pActiveZone_8_->monsterAllocator_10_, scriptZoneId, storyChapter, storyStep);
        }
    }
    loader->RemoveTask(task->loadTaskId_c_);
    task->loadTaskId_c_ = -1;
    task->loadTaskId_c_ = loader->QueueLoadFile(&gBattleEncounterScriptPath_ov017_021d7b71, 0);
    task->step_10_ = BackgroundLoader::TaskStatus_Fence;
}
