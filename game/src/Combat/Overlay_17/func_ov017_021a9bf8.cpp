#include <globaldefs.h>
#include "Resource/FontBankLoader.h"
#include "GameState/GameState.h"
#include "Grotto/Main/TreasureMapMetadata.h"
#include "Grotto/Main/DetailedTreasureMapData.h"
#include "NitroSDK/Memory.h"
#include "std_library_functions.h"
#include "Resource/GameStrings.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


struct Struct_02018300_3;
struct Struct_02046574_2;
struct Struct_02011818 {
    unsigned char mapType_0_;
    unsigned char qualityOrLegacyBossID_1_;
    unsigned char legacyBossLevel_2_;
    char unknown_3_;
    unsigned short seedOrMinTurns_4_;
    unsigned char unknown_6_;
    signed char discoveredBy_7_;
    char unknown_8_[0xb];
    signed char clearedBy_13_;
    char unknown_14_[0xc];
    unsigned int location_20_;
    unsigned char treasureDiscoveryFlags_24_;
    char unknown_25_;
    unsigned short legacyMinTurns_26_;
};
struct Struct_ov017_021a9bf8_2 { unsigned char count_0_; unsigned char unknown_1_; TreasureMapMetadata maps_2_[99]; };
#if defined(jpn)
enum { Enum_ov017_021a9bf8_96 = 0x2c, Enum_ov017_021a9bf8_712 = 0x218, Enum_ov017_021a9bf8_2456 = 0x868, Enum_ov017_021a9bf8_6578 = 0x17e2 };
extern const char data_ov017_021d7c96[];
extern const char gPageAddTag_ov017_jpn_021d7cbf[];
extern const char gEndTag_ov017_jpn_021d7ccb[];
extern const char data_ov017_021d7cd1[];
#else
enum { Enum_ov017_021a9bf8_96 = 0x60, Enum_ov017_021a9bf8_712 = 0x2c8, Enum_ov017_021a9bf8_2456 = 0x998, Enum_ov017_021a9bf8_6578 = 0x19b2 };
#endif
struct Struct_ov017_021a9bf8 {
    unsigned char unknown_0_;
    unsigned char isFinished_1_;
    char unknown_2_[6];
    unsigned char step_8_;
    char unknown_9_;
    TreasureMapMetadata mapMetadata_a_;
    DetailedTreasureMapData unknown_28_;
#if defined(jpn)
    char mapNameParts_20c_[4][0x20];
    char fullMapName_28c_[0x80];
#else
    char mapName_1ec_[0x40];
    char fullMapName_22c_[0x40];
#endif
    unsigned char isMapListFull_26c_;
    unsigned char mapType_26d_;
    unsigned char qualityOrLegacyBossID_26e_;
    char unknown_26f_;
    unsigned short seedOrLegacyBossLevel_270_;
};
extern "C" unsigned char* GetFollowCamera_020100f8(char*);
extern "C" int IsLocalWirelessHostDisconnected_ov017_021959b4();
extern "C" void func_ov017_021a9f58(int);
extern "C" void DisableCameraTurning_020a27b8(unsigned char*);
extern "C" void DisablePlayerControl_020397cc(Struct_02018300_3*, int);
extern "C" void func_020e11a4();
extern "C" char* GetMessageWindow_020421a0();
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
extern "C" unsigned char GetTreasureMapCount_02011804(GameState* gameState);
extern "C" void GetTreasureMaps_020ac760(void*);
extern "C" void SetTreasureMaps_020ac734(void*);
extern "C" void StartMessage_0204500c(char*, char*, int
#if !defined(jpn)
    , int
#endif
);
extern "C" int GetMessageChoice_020457e0(char*);
extern "C" void SetTreasureMapRequest_02011818(void*, Struct_02011818*);
extern "C" void func_02011ab8(char*);
extern "C" void SetTreasureMapRequestName_02011a74(char*, unsigned int, const char*);
extern "C" void func_ov017_021a9ff0(int);
extern "C" void* func_0205ec34();
extern "C" int RunTrigger_020649b0(void*, int, void*);
extern "C" void RunDeferredTriggerActions_0206f81c(void*);
extern "C" void EnablePlayerControl_020397c0(void*);
extern "C" void func_ov017_021a9fa0(Struct_ov017_021a9bf8*);
extern const char gPageAddTag_ov017_021d781f[];
extern const char gEndTag_ov017_021d782b[];

// USA: UpdateTreasureMapRewardTask_ov017_021a9bf8
extern "C" ARM void UpdateTreasureMapRewardTask_ov017_021a9bf8(Struct_ov017_021a9bf8* task) {
    GameState* gameState = GameState::GetInstance();
    unsigned char* followCamera = GetFollowCamera_020100f8((char*)gameState);
    Struct_ov017_021a9bf8_2 treasureMaps;
    Struct_02011818 mapRequest;
    unsigned char triggerResult[0x34];
    if (IsLocalWirelessHostDisconnected_ov017_021959b4()) { func_ov017_021a9f58((int)task); return; }
    GameObject* currentLeader = gameState->GetUnknownGameObject();
    if (!currentLeader) { task->isFinished_1_ = 1; return; }
    if (task->step_8_ == 0) {
        FontLoader_0208cb08* fontLoader = GetFontLoader_02094a00();
        CancelFontLoad_02094ab0(fontLoader);
        ClearLoadedFontSetForSize_02094b3c(fontLoader, 12);
        RequestSingleFontLoad_02094b30(fontLoader, 0x203, 0);
        DisableCameraTurning_020a27b8(followCamera);
        task->step_8_ = 1;
    } else if (task->step_8_ == 1) {
        if (!UpdateFontLoad_02094b4c(GetFontLoader_02094a00())) return;
        DisablePlayerControl_020397cc((Struct_02018300_3*)currentLeader, 1);
        func_020e11a4();
        char* messageWindow = GetMessageWindow_020421a0();
        char* textBuffer = (*reinterpret_cast<char**>(messageWindow + Enum_ov017_021a9bf8_96));
#if defined(jpn)
        char* leaderName = gameState->GetUnknownGameObject()->baseStats_->unk;
        sprintf(textBuffer, data_ov017_021d7c96, leaderName, task->fullMapName_28c_);
#else
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 1, task->fullMapName_22c_);
        sprintf(textBuffer, GetGameString((eGameString)(0x40)));
#endif
        if (GetTreasureMapCount_02011804(gameState) >= 99) {
            task->isMapListFull_26c_ = 1;
#if defined(jpn)
            strcat(textBuffer, gPageAddTag_ov017_jpn_021d7cbf);
#else
            strcat(textBuffer, gPageAddTag_ov017_021d781f);
#endif
            task->step_8_ = 2;
        } else {
            GetTreasureMaps_020ac760(&treasureMaps);
            VectorizedMemset(&treasureMaps.maps_2_[treasureMaps.count_0_], 0, 0x1c);
            VectorizedInvertedMemcpy(&task->mapMetadata_a_, &treasureMaps.maps_2_[treasureMaps.count_0_], 0x1c);
            treasureMaps.count_0_++;
            SetTreasureMaps_020ac734(&treasureMaps);
#if defined(jpn)
            strcat(textBuffer, gEndTag_ov017_jpn_021d7ccb);
#else
            strcat(textBuffer, gEndTag_ov017_021d782b);
#endif
            task->step_8_ = 4;
        }
        StartMessage_0204500c(messageWindow, textBuffer, 0
#if !defined(jpn)
            , 0xe3
#endif
        );
        (*reinterpret_cast<int*>(messageWindow + Enum_ov017_021a9bf8_2456)) = 1;
        (*reinterpret_cast<unsigned char*>(messageWindow + Enum_ov017_021a9bf8_6578)) = 0;
    } else if (task->step_8_ == 2) {
        char* messageWindow = GetMessageWindow_020421a0();
        if ((*reinterpret_cast<int*>(messageWindow + Enum_ov017_021a9bf8_2456))) return;
        char* textBuffer = (*reinterpret_cast<char**>(messageWindow + Enum_ov017_021a9bf8_96));
#if defined(jpn)
        char* leaderName = gameState->GetUnknownGameObject()->baseStats_->unk;
        sprintf(textBuffer, data_ov017_021d7cd1, task->fullMapName_28c_, leaderName, task->fullMapName_28c_);
#else
        SetMessageString_02046574((Struct_02046574_2*)messageWindow, 0, task->fullMapName_22c_);
        sprintf(textBuffer, GetGameString((eGameString)(0x41)));
#endif
        (*reinterpret_cast<int*>(messageWindow + Enum_ov017_021a9bf8_712)) = 1;
        StartMessage_0204500c(messageWindow, textBuffer, 0
#if !defined(jpn)
            , 0xe3
#endif
        );
        (*reinterpret_cast<int*>(messageWindow + Enum_ov017_021a9bf8_2456)) = 1;
        (*reinterpret_cast<unsigned char*>(messageWindow + Enum_ov017_021a9bf8_6578)) = 1;
        task->step_8_ = 3;
    } else if (task->step_8_ == 3) {
        char* messageWindow = GetMessageWindow_020421a0();
        if ((*reinterpret_cast<int*>(messageWindow + Enum_ov017_021a9bf8_2456))) return;
        int choice = GetMessageChoice_020457e0(messageWindow);
        if (choice == 0) task->step_8_ = 4;
        else if (choice == 1) {
            VectorizedMemset(&mapRequest, 0, 0x28);
            mapRequest.discoveredBy_7_ = 0;
            mapRequest.clearedBy_13_ = 0;
            mapRequest.unknown_6_ = 0;
            mapRequest.location_20_ = -1;
            mapRequest.mapType_0_ = task->mapType_26d_;
            mapRequest.qualityOrLegacyBossID_1_ = task->qualityOrLegacyBossID_26e_;
            mapRequest.legacyBossLevel_2_ = task->seedOrLegacyBossLevel_270_;
            mapRequest.seedOrMinTurns_4_ = task->seedOrLegacyBossLevel_270_;
            mapRequest.unknown_6_ = 0;
            mapRequest.location_20_ = task->mapMetadata_a_.Location;
            SetTreasureMapRequest_02011818(gameState, &mapRequest);
            func_02011ab8((char*)gameState);
#if defined(jpn)
            SetTreasureMapRequestName_02011a74((char*)gameState, 0, task->mapNameParts_20c_[0]);
            SetTreasureMapRequestName_02011a74((char*)gameState, 1, task->mapNameParts_20c_[1]);
            SetTreasureMapRequestName_02011a74((char*)gameState, 2, task->mapNameParts_20c_[2]);
            SetTreasureMapRequestName_02011a74((char*)gameState, 3, task->mapNameParts_20c_[3]);
#else
            SetTreasureMapRequestName_02011a74((char*)gameState, 0, task->mapName_1ec_);
#endif
            func_ov017_021a9ff0(0);
            task->step_8_ = 5;
        }
    } else if (task->step_8_ == 4) {
        if ((*reinterpret_cast<int*>(GetMessageWindow_020421a0() + Enum_ov017_021a9bf8_2456))) return;
        CancelFontLoad_02094ab0(GetFontLoader_02094a00());
        if (RunTrigger_020649b0(func_0205ec34(), 0x1b, triggerResult)) RunDeferredTriggerActions_0206f81c(triggerResult);
        task->step_8_ = 5;
    }
    if (task->step_8_ == 5) {
        EnablePlayerControl_020397c0(gameState->GetUnknownGameObject());
        func_ov017_021a9fa0(task);
    }
}
