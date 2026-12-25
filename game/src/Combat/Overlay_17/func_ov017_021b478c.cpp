#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Grotto/Main/ActiveGrottoClass.h"
#include "World/Object3D.h"
#include "std_library_functions.h"
#include "World/GrottoTileGraph.h"

#if defined(jpn)
#define func_02099950 func_0209b684
#endif

#if defined(jpn)
#define func_0201b5b0 func_0201b328
#endif

#if defined(jpn)
#define func_02011584 func_020112f4
#endif

extern "C" Zone3D* GetZone3D_02012fe4(void);
extern "C" void* func_02011584(void* arg0);
extern "C" int func_0201b5b0(int arg0);
extern "C" void ClearZoneMonsterIds_0209bffc(void* monsterIds);
extern "C" void ClearFieldEncounterGroups_0209bc84(void* groups);
struct BattleEncounterGroupList_020287b4_2;
extern "C" void ResetBattleEncounterGroups_0209af34(struct BattleEncounterGroupList_020287b4_2* groups);
extern "C" void ClearMonsterTable_0206efc4(void* monsterTable);
struct FieldMonsterList_020287b4_4;
extern "C" void ResetFieldMonsterList_0206ee60(struct FieldMonsterList_020287b4_4* fieldMonsterList);
extern "C" void ClearMonsterBattleDataOverrides_020a8e88(void* overrides);

extern const char gShortNameZoneNodeGraphFileNameFormat_ov017_021d7afc[];
extern const char gZoneNodeGraphFileNameFormat_ov017_021d7b06[];
extern const char gZoneNodeGraphArchivePath_ov017_021d7b0d[];
extern const char gGrottoEnvironMapPathFormat_ov017_021d7b24[];
extern const char gZoneMonsterIdsScriptPath_ov017_021d7b3a[];

struct Struct_ov017_021b478c_2 {
    unsigned short unknown_0_;
    unsigned char unknown_2_[3];
    char mapName_5_[1];
};

struct Struct_02095924_2;
extern "C" Struct_ov017_021b478c_2* func_02099950(struct Struct_02095924_2* arg0, int arg1);

struct Struct_ov017_021b478c {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    unsigned char unknown_2_[8 - 2];
    Struct_0201a300_4* pActiveZone_8_;
    int loadTaskId_c_;
    unsigned char step_10_;
};

// USA: StartZoneMonsterLoad_ov017_021b478c
extern "C" ARM void StartZoneMonsterLoad_ov017_021b478c(Struct_ov017_021b478c* task) {
#if defined(jpn)
 enum {Enum_ov017_021b478c_9228=0x240c, Enum_ov017_021b478c_68=0x40, Enum_ov017_021b478c_96=0x5c, Enum_ov017_021b478c_292=0x120, Enum_ov017_021b478c_760=0x2f4, Enum_ov017_021b478c_772=0x300, Enum_ov017_021b478c_780=0x308, Enum_ov017_021b478c_1092=0x444};
#else
 enum {Enum_ov017_021b478c_9196=0x23ec, Enum_ov017_021b478c_68=0x44, Enum_ov017_021b478c_96=0x60, Enum_ov017_021b478c_292=0x124, Enum_ov017_021b478c_760=0x2f8, Enum_ov017_021b478c_772=0x304, Enum_ov017_021b478c_780=0x30c, Enum_ov017_021b478c_1060=0x424};
#endif
    GameState* gameState;
    BackgroundLoader* loader;
    struct Struct_02095924_2* zoneList;
    Zone3D* zone;
    int zoneId;
    Struct_ov017_021b478c_2* zoneMap;
    char* activeZoneBytes;
    ActiveGrottoClass* activeGrotto;

    gameState = GameState::GetInstance();
    loader = BackgroundLoader::GetInstance();
    zoneList = (struct Struct_02095924_2*)func_02011584(gameState);
    zone = GetZone3D_02012fe4();
    activeGrotto = &zone->grotto_;
    zoneId = task->pActiveZone_8_->zoneId_0_;
    zoneMap = func_02099950(zoneList, zoneId);

    activeZoneBytes = (char*)task->pActiveZone_8_;
    ClearZoneMonsterIds_0209bffc(activeZoneBytes + Enum_ov017_021b478c_68);
    ClearFieldEncounterGroups_0209bc84(activeZoneBytes + Enum_ov017_021b478c_96);
    ResetBattleEncounterGroups_0209af34((struct BattleEncounterGroupList_020287b4_2*)(activeZoneBytes + Enum_ov017_021b478c_292));
    ClearMonsterTable_0206efc4(activeZoneBytes + Enum_ov017_021b478c_760);
    ResetFieldMonsterList_0206ee60((struct FieldMonsterList_020287b4_4*)(activeZoneBytes + Enum_ov017_021b478c_772));
    ClearMonsterBattleDataOverrides_020a8e88(activeZoneBytes + Enum_ov017_021b478c_780);

    if (task->pActiveZone_8_->zoneId_0_ == 3 || task->pActiveZone_8_->pMonsterAllocator_10_->GetSignedAllocator() == NULL) {
        task->isFinished_1_ = 1;
        return;
    }

    if (!func_0201b5b0(zoneId)) {
        char nodeGraphFileName[0x14];
        char nodeGraphFileNameCopy[0x50];
        if (strlen(zoneMap->mapName_5_) < 6) {
            sprintf(nodeGraphFileName, gShortNameZoneNodeGraphFileNameFormat_ov017_021d7afc, zoneMap->mapName_5_);
        } else {
            sprintf(nodeGraphFileName, gZoneNodeGraphFileNameFormat_ov017_021d7b06, zoneMap->mapName_5_);
        }
        nodeGraphFileName[3] = 'P';
        strcpy(nodeGraphFileNameCopy, nodeGraphFileName);
        task->loadTaskId_c_ = loader->QueueLoadFileInGP2(gZoneNodeGraphArchivePath_ov017_021d7b0d, nodeGraphFileNameCopy, NULL);
        task->step_10_ = 1;
        return;
    }

    if (zoneId != gameState->GetProtagonist()->obj3D_.GetField06()) {
        char environMapPath[0x50];
        sprintf(environMapPath, gGrottoEnvironMapPathFormat_ov017_021d7b24, activeGrotto->GetActiveGrottoEnviron());
        task->loadTaskId_c_ = loader->QueueLoadFile(environMapPath, NULL);
        task->step_10_ = 2;
        return;
    }

    if (func_0201b5b0(zoneId)) {
        int floor = zoneId % 20;
        if (activeGrotto->floorMap_.pMapData == NULL || zone->unknown_424_ != 0) {
            return;
        }
        BuildGrottoNodeGraph_0201a300(zone, floor, task->pActiveZone_8_, 0, 0);
    }
    task->pActiveZone_8_->hasNodeGraph_c_ = 1;
    task->loadTaskId_c_ = loader->QueueLoadFile(gZoneMonsterIdsScriptPath_ov017_021d7b3a, NULL);
    task->step_10_ = 3;
}
