#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Grotto/Main/ActiveGrottoClass.h"

#if defined(jpn)
#define func_0201b5b0 func_0201b328
#endif

struct Struct_02013fb4;
struct Struct_0209c08c {
    unsigned short ids_0_[0xc];
    unsigned short count_18_;
};

extern "C" char* GetZone3D_02012fe4(void);
extern "C" int GetStoryChapter_0201079c(char* gameState);
extern "C" int GetStoryStep_020107d0(char* gameState);
extern "C" int func_0201b5b0(int arg0);
extern "C" void RunZoneMonsterIdsScript_0209c008(void* monsterIds, struct Struct_02013fb4* fileData, int fileSize, int zoneId, int storyChapter, int storyStep);
extern "C" void ClearZoneMonsterIds_0209bffc(void* monsterIds);
extern "C" void AddZoneMonsterId_0209c08c(Struct_0209c08c* monsterIds, unsigned short monsterId);

extern const char gFieldEncounterScriptPath_ov017_021d7b5d;

struct Struct_ov017_021b4dc8 {
    unsigned short zoneId_0_;
#if defined(jpn)
    char unknown_2_[0x40 - 0x2];
#else
    char unknown1_2_[0x44 - 0x2];
#endif

    Struct_0209c08c monsterIds_44_;
};

struct Struct_ov017_021b4dc8_2 {
    char unknown_0_[8];
    struct Struct_ov017_021b4dc8* pActiveZone_8_;
    int loadTaskId_c_;
    unsigned char step_10_;
    char unknown_11_;
    unsigned short bossMonsterId_12_;
};

// USA: LoadZoneMonsterIds_ov017_021b4dc8
extern "C" ARM void LoadZoneMonsterIds_ov017_021b4dc8(struct Struct_ov017_021b4dc8_2* task) {
#if defined(jpn)
 enum {Enum_ov017_021b4dc8_9196=0x240c};
#else
 enum {Enum_ov017_021b4dc8_9196=0x23ec};
#endif
    Struct_ov017_021b4dc8* activeZone;
    GameState* gameState = GameState::GetInstance();
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    ActiveGrottoClass* activeGrotto = (ActiveGrottoClass*)((char*)GetZone3D_02012fe4() + Enum_ov017_021b4dc8_9196);
    int zoneId = task->pActiveZone_8_->zoneId_0_;

    if (loader->GetTaskStatus(task->loadTaskId_c_) == 0) {
        return;
    }

    activeZone = task->pActiveZone_8_;
    ClearZoneMonsterIds_0209bffc(&activeZone->monsterIds_44_);
    if (loader->GetDetailedTaskStatus(task->loadTaskId_c_) == BackgroundLoader::TaskStatus_Complete) {
        unsigned int fileSize;
        void* fileData;
        loader->GetLoadedFileByID(task->loadTaskId_c_, &fileData, &fileSize);
        if (fileData != 0) {
            int storyChapter = GetStoryChapter_0201079c((char*)gameState);
            int storyStep = GetStoryStep_020107d0((char*)gameState);
            int scriptZoneId = zoneId;
            if (func_0201b5b0(zoneId)) {
                int monsterRank = activeGrotto->GetFloorMonsterRank(zoneId % 20);
                int environ = activeGrotto->GetActiveGrottoEnviron();
                scriptZoneId = monsterRank + (environ * 100 + 0x9c40);
            }
            RunZoneMonsterIdsScript_0209c008(&activeZone->monsterIds_44_, (struct Struct_02013fb4*)fileData, fileSize, scriptZoneId, storyChapter, storyStep);
        }
    }

    if (task->bossMonsterId_12_ != 0) {
        AddZoneMonsterId_0209c08c(&activeZone->monsterIds_44_, task->bossMonsterId_12_);
    }
    if (func_0201b5b0(zoneId)) {
        AddZoneMonsterId_0209c08c(&activeZone->monsterIds_44_, 0x26);
        AddZoneMonsterId_0209c08c(&activeZone->monsterIds_44_, 0x27);
        AddZoneMonsterId_0209c08c(&activeZone->monsterIds_44_, 0x28);
    }

    loader->RemoveTask(task->loadTaskId_c_);
    task->loadTaskId_c_ = -1;
    task->loadTaskId_c_ = loader->QueueLoadFile(&gFieldEncounterScriptPath_ov017_021d7b5d, 0);
    task->step_10_ = 4;
}
