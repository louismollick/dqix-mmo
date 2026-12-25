#include <globaldefs.h>
#include "Resource/Script.h"
#include "Resource/GameResources.h"
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Combat/Main/CopyRecord0200fbb4.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


#if defined(jpn)
enum { Enum_ov017_021ab860_1276 = 0x4fc, Enum_ov017_021ab860_1260 = 0x4ec,
       Enum_ov017_021ab860_17582 = 0x41fe, Enum_ov017_021ab860_17584 = 0x4200 };
#define data_ov017_021d83bc data_ov017_021d8c7c
#define data_ov017_021d78a4 data_ov017_021d7e0c
#else
enum { Enum_ov017_021ab860_1804 = 0x70c, Enum_ov017_021ab860_1788 = 0x6fc,
       Enum_ov017_021ab860_17582 = 0x44ae, Enum_ov017_021ab860_17584 = 0x44b0 };
#endif

extern "C" int GetResources_0200fb8c(int* gameState);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" unsigned char* func_0205ec34(void);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" int IsInGrotto_020117f0(GameState* arg0);
struct Struct_ov017_021ab860;
extern "C" void func_ov017_021abb68(struct Struct_ov017_021ab860* arg0, unsigned char arg1);
struct Queue_02046a3c_2;
struct QueueNode_02046a3c;
extern "C" void InsertAfterQueueHead_02046a3c(struct Queue_02046a3c_2* queue, struct QueueNode_02046a3c* node);
extern "C" int SendPartyToTemple_ov017_0219ff58(GameResources* gameResources, int isFieldTravel, int isLoadQueued, int isPartyRestored);
extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" void VectorizedMemset(void* arg0, int arg1, int arg2);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char* task, int isFullReset);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);

struct Struct_ov017_021ab860_2 {
    unsigned short currentZoneID_0_;
    unsigned short unknown_2_;
    unsigned short zoneGroupId_4_;
    char unknown_6_[2];
    int pMapListEntry_8_;
};

struct Struct_ov017_021d83b0_2 {
    int pMapListEntry_0_;
    unsigned short zoneGroupId_4_;
    unsigned short zoneId_6_;
    unsigned short exitZoneId_8_;
    char unknown_a_[2];
    Vector3i exitPosition_c_;
    short exitRotationY_18_;
};
extern Struct_ov017_021d83b0_2 data_ov017_021d83b0;
extern Vector3i data_ov017_021d83bc;
extern char gExitDestinationScriptPath_ov017_021d78c4[];
extern Script::OpcodeLookupEntry data_ov017_021d78a4[];

struct Struct_ov017_021ab860_3 {
    char unknown_0_[0xc];
    int entranceZoneId_c_;
    Vector3i entrancePosition_10_;
};

struct Struct_ov017_021ab860_4 {
    unsigned short zoneId_0_;
    char unknown_2_[2];
    unsigned char unknown_4_;
    char unknown_5_[2];
    unsigned char hasPosition_7_;
    unsigned char unknown_8_;
    unsigned char unknown_9_;
    char unknown_a_;
    signed char unknown_b_;
    unsigned char hasEntrySound_c_;
    char unknown_d_[3];
    Vector3i position_10_;
    short rotationY_1c_;
    short lastScriptedBattleId_1e_;
    int eventId_20_, arrivalEventId_24_, scriptedBattleId_28_, battleZoneId_2c_;
    char unknown_30_[0x6c - 0x30];
    short unknown_6c_;
    char unknown_6e_[2];
};

// USA: StartEvac_ov017_021ab860
extern "C" ARM int StartEvac_ov017_021ab860(int userObjectIndex, unsigned char isWholeParty) {
    GameState* gameState = GameState::GetInstance();
    GetResources_0200fb8c((int*)gameState);
    data_ov017_021d83b0.pMapListEntry_0_ = ((Struct_ov017_021ab860_2*)GetZone3D_02012fe4())->pMapListEntry_8_;
    data_ov017_021d83b0.zoneGroupId_4_ = 0;
    data_ov017_021d83b0.zoneId_6_ = 0;
    data_ov017_021d83b0.exitZoneId_8_ = 0;
    memset(&data_ov017_021d83bc, 0, sizeof(Vector3i));
    data_ov017_021d83b0.exitRotationY_18_ = 0;
    unsigned char* flagManager = func_0205ec34();
    if (func_0206dfb0((int)flagManager, flagManager + 0x8c, 0x113a) != 0) {
        return 1;
    }
    if (IsInGrotto_020117f0(gameState) != 0) {
        int grottoExitResult;
        GameState* gameState = GameState::GetInstance();
        Struct_ov017_021ab860_2* zone = (Struct_ov017_021ab860_2*)GetZone3D_02012fe4();
        Struct_ov017_021ab860_3* grotto = (Struct_ov017_021ab860_3*)gameState->GetGrottoStruct();
        if (grotto == NULL) {
            grottoExitResult = 0;
        } else {
            data_ov017_021d83b0.zoneGroupId_4_ = zone->zoneGroupId_4_;
            data_ov017_021d83b0.zoneId_6_ = zone->currentZoneID_0_;
            data_ov017_021d83b0.exitZoneId_8_ = grotto->entranceZoneId_c_;
            data_ov017_021d83b0.exitRotationY_18_ = 0;
            data_ov017_021d83bc = grotto->entrancePosition_10_;
            data_ov017_021d83b0.exitPosition_c_.z += 0x2000;
            grottoExitResult = 4;
        }
        if (grottoExitResult == 0) {
            return 0;
        }
    } else {
        int scriptResult;
        int loadTaskId;
        BackgroundLoader* loader = BackgroundLoader::GetInstance();
        loader->MaybeFreeAllocations();
        loadTaskId = loader->QueueLoadFile(gExitDestinationScriptPath_ov017_021d78c4, NULL);
        if (loadTaskId < 0) {
            scriptResult = 0;
        } else {
            while (loader->GetTaskStatus(loadTaskId) == 0) {
                loader->RemoveAllLocks();
            }
            if (loader->GetDetailedTaskStatus(loadTaskId) != 2) {
                loader->RemoveTask(loadTaskId);
                scriptResult = 0;
            } else {
                unsigned int scriptSize;
                void* scriptData;
                loader->GetLoadedFileByID(loadTaskId, &scriptData, &scriptSize);
                Script runner;
                runner.Initialize();
                runner.SetOpcodeLookup(data_ov017_021d78a4);
                runner.Load(scriptData, scriptSize);
                runner.Execute();
                loader->RemoveTask(loadTaskId);
                scriptResult = 4;
            }
        }
        if (scriptResult == 0) {
            return 0;
        }
    }
    if (data_ov017_021d83b0.exitZoneId_8_ != 0) {
        GameResources* gameResources = GetGameResources();
        func_ov017_021abb68((struct Struct_ov017_021ab860*)gameResources->unknown_ptr_array_3afc[6], isWholeParty);
        InsertAfterQueueHead_02046a3c((struct Queue_02046a3c_2*)gameResources->unknown_ptr_array_36fc[0],
                            (struct QueueNode_02046a3c*)gameResources->unknown_ptr_array_3afc[6]);
        int isSentToTemple = SendPartyToTemple_ov017_0219ff58(gameResources, 1, 0, 0);
        if (isSentToTemple != 0) {
            return 3;
        }
        if (isSentToTemple == 0) {
            Struct_ov017_021ab860_4* zoneEntry = (Struct_ov017_021ab860_4*)GetZoneEntry_0200fd0c(gameState);
            VectorizedMemset(zoneEntry, 0, sizeof(Struct_ov017_021ab860_4));
            zoneEntry->unknown_4_ = 1;
            zoneEntry->unknown_8_ = 1;
            zoneEntry->unknown_9_ = 1;
            zoneEntry->unknown_b_ = -1;
            zoneEntry->eventId_20_ = -1;
            zoneEntry->arrivalEventId_24_ = -1;
            zoneEntry->scriptedBattleId_28_ = -1;
            zoneEntry->battleZoneId_2c_ = -1;
            zoneEntry->lastScriptedBattleId_1e_ = -1;
            zoneEntry->hasEntrySound_c_ = 0;
            zoneEntry->unknown_6c_ = -1;
            zoneEntry->zoneId_0_ = data_ov017_021d83b0.exitZoneId_8_;
            zoneEntry->position_10_ = data_ov017_021d83bc;
            zoneEntry->rotationY_1c_ = data_ov017_021d83b0.exitRotationY_18_;
            zoneEntry->hasPosition_7_ = 1;
            SetZoneEntry_0200fcfc(gameState, zoneEntry);
        }
        struct Queue_0201bdac_2* queue;
        unsigned char* zoneLoadTask = (unsigned char*)gameResources->unknown_ptr_array_36fc[4];
        queue = (struct Queue_0201bdac_2*)gameResources->unknown_ptr_array_36fc[0];
        ResetZoneLoadTask_ov017_0219e310(zoneLoadTask, 0);
        AppendToQueue_020469b4(queue, (struct QueueNode_0201bdac*)zoneLoadTask);
        *(short*)((unsigned char*)gameResources + Enum_ov017_021ab860_17582) = 0;
        *(short*)((unsigned char*)gameResources + Enum_ov017_021ab860_17584) = 0;
        return 3;
    }
    return 0;
}
