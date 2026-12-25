#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/LightingManager.h"
#include "World/Zone3D.h"
#include "World/Zone3DTypes.h"

#if defined(jpn)
#define func_020a1df8 func_020a3b70
#endif

extern "C" void func_020a1df8(int arg0);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" Zone3D* GetZone3D_02012fe4(void);
extern "C" void InitGrottoBossIntroTask_ov004_0216fa08(void* task);
extern "C" void func_ov004_0216fa74(void* arg0, unsigned char arg1);
extern "C" int func_ov004_0216f990(int arg0, int arg1, int arg2);
extern "C" void ResetBattleManager_ov017_021b6f18(void* battleManager);
extern "C" void func_ov017_02196c08(unsigned char* arg0);
extern "C" bool SetTreasureMapBossFlags_ov017_021b6e70(void* request, int monsterIndex);
extern "C" void ApplyBattleRequest_ov017_021b7104(void* battleManager, void* request);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);

struct Struct_ov017_02196e58_2 {
    unsigned char unknown_0_;
    unsigned char protagonistObjectIndex_1_;
    unsigned short monsterIndex_2_;
    unsigned short battleId_4_;
    unsigned short unknown_6_;
    int scriptedBattleId_8_;
    unsigned char isRegularMapBoss_c_;
    unsigned char isLegacyMapBoss_d_;
    unsigned char unknown_e_;
    unsigned char unknown_f_;
    short unknown_10_;
    unsigned char timeOfDayIndex_12_;
    unsigned char unknown_13_;
    int unknown_14_;
};

struct Struct_ov017_02196e58 {
#if defined(jpn)
    unsigned char unknown_0_[0x34a6];
#else
    unsigned char unknown1_0_[0x36b6];
#endif
    unsigned short promptTargetIndex_36b6_;
    unsigned char unknown_36b8_[0x36fc - 0x36b8];
    struct Queue_0201bdac_2* pTaskQueue_36fc_;
    unsigned char unknown_3700_[0x3718 - 0x3700];
    struct QueueNode_0201bdac* pBattleManager_3718_;
#if defined(jpn)
    unsigned char unknown_350c_[0x3954 - 0x350c];
#else
    unsigned char unknown_371c_[0x3b74 - 0x371c];
#endif
    struct QueueNode_0201bdac* pGrottoBossIntroTask_3b74_;
};

// USA: StartGrottoBossBattle_ov017_02196e58
extern "C" ARM void StartGrottoBossBattle_ov017_02196e58(struct Struct_ov017_02196e58* gameResources) {
    GameState* gameState = GameState::GetInstance();
    LightingManager* lightingManager = LightingManager::GetInstance();
    GameObject* monster = gameState->GetMaybeFieldMonsterByIndex(gameResources->promptTargetIndex_36b6_);
    if (monster == NULL) {
        return;
    }
    func_020a1df8(4);
    InitGrottoBossIntroTask_ov004_0216fa08(gameResources->pGrottoBossIntroTask_3b74_);
    *(unsigned short*)((unsigned char*)gameResources->pGrottoBossIntroTask_3b74_ + 8) = gameResources->promptTargetIndex_36b6_;
    func_ov004_0216fa74(gameResources->pGrottoBossIntroTask_3b74_, 1);
    AppendToQueue_020469b4(gameResources->pTaskQueue_36fc_, gameResources->pGrottoBossIntroTask_3b74_);
    ResetBattleManager_ov017_021b6f18(gameResources->pBattleManager_3718_);

    struct Struct_ov017_02196e58_2 request;
    func_ov017_02196c08((unsigned char*)&request);
    request.unknown_0_ = 1;
    request.protagonistObjectIndex_1_ = GetProtagonistObjectIndex_020100a8(gameState);
    request.battleId_4_ = *(unsigned short*)((unsigned char*)monster + 0x16a);
    request.monsterIndex_2_ = gameResources->promptTargetIndex_36b6_;
    request.timeOfDayIndex_12_ = lightingManager->timeOfDayIndex_;

    Zone3D* zone = GetZone3D_02012fe4();
    ActiveGrottoClass* activeGrotto = NULL;
    if (zone != NULL) {
#if defined(jpn)
        activeGrotto = &zone->grotto_;
#else
        activeGrotto = &zone->grotto_;
#endif
    }
    DetailedTreasureMapData* detailedMapData = NULL;
    if (activeGrotto != NULL) {
        detailedMapData = activeGrotto->GetDetailedData();
    }
    SetTreasureMapBossFlags_ov017_021b6e70(&request, request.monsterIndex_2_);
    if (request.isRegularMapBoss_c_) {
        if (detailedMapData != NULL) {
            request.scriptedBattleId_8_ = func_ov004_0216f990(1, detailedMapData->regular_.bossMonsterID_, 0);
        }
    } else if (request.isLegacyMapBoss_d_ && detailedMapData != NULL) {
        request.scriptedBattleId_8_ = func_ov004_0216f990(2, detailedMapData->legacy_.bossID_, detailedMapData->legacy_.stats_.alternateVersion);
    }
    ApplyBattleRequest_ov017_021b7104(gameResources->pBattleManager_3718_, &request);
    AppendToQueue_020469b4(gameResources->pTaskQueue_36fc_, gameResources->pBattleManager_3718_);
}
