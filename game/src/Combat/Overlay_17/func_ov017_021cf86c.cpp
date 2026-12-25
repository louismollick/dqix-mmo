#include <globaldefs.h>
#include "GameState/GameState.h"

struct LocalWireless_0202c1a4;
struct Queue_02038598_5;
struct QueueNode_02015438;
struct Struct_020113e0;
struct Struct_ov017_021cf730_2 {
    char unknown_0_[4]; unsigned short unknown_4_; unsigned char unknown_6_;
    union {
        unsigned char unknown_0_;
        struct { unsigned char unknown_0_0_ : 1; unsigned char unknown_0_1_ : 1; unsigned char unknown_0_2_ : 1; signed char unknown_0_3_ : 5; } unknown1_0_;
    } unknown_7_;
    unsigned char unknown_8_; unsigned char unknown_9_; unsigned short unknown_a_;
    unsigned short unknown_c_; unsigned short unknown_e_; unsigned short entranceZ_10_; unsigned char floorZoneSetIndex_12_;
    union { unsigned char unknown_0_; struct { unsigned char unknown_0_0_ : 4; unsigned char unknown_0_4_ : 4; } unknown1_0_; } grottoRankAndEnviron_13_;
};
struct Struct_ov017_021cf86c_4 {
    char unknown_0_[0x39]; unsigned char hasPendingGrotto_39_;
    unsigned short pendingEntranceZoneId_3a_; unsigned char pendingDiscoveryStateAndMapTypeAndUnknown_3c_; unsigned char pendingGrottoFlags_3d_;
    unsigned char pendingQualityOrLegacyBossID_3e_; unsigned char pendingLegacyBossLevel_3f_; unsigned short pendingSeedOrMinTurns_40_;
    short pendingEntranceX_42_; short pendingEntranceY_44_; short pendingEntranceZ_46_; unsigned char pendingFloorZoneSetIndex_48_; unsigned char pendingGrottoRankAndEnviron_49_;
};
struct Struct_ov017_021cf86c {
#if defined(jpn)
    char unknown_0_[0x34ec]; Queue_02038598_5* pTaskQueue_36fc_;
#else
    char unknown1_0_[0x36fc]; Queue_02038598_5* pTaskQueue_36fc_;
#endif
#if defined(jpn)
    char unknown_34f0_[0x3a84 - 0x34f0]; Struct_ov017_021cf86c_4* pGuestGrottoExitTask_3ca4_;
#else
    char unknown_3700_[0x3ca4 - 0x3700]; Struct_ov017_021cf86c_4* pGuestGrottoExitTask_3ca4_;
#endif
};
#if defined(jpn)
struct Struct_ov017_021cf86c_2 { char unknown_0_[0x26a4]; char grottoEntrance_2664_[4]; };
#else
struct Struct_ov017_021cf86c_2 { char unknown_0_[0x2664]; char grottoEntrance_2664_[4]; };
#endif
struct Struct_ov017_021cf86c_3 { char unknown_0_[0xc]; int entranceZoneId_c_; };
extern "C" int GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4*);
extern "C" Struct_ov017_021cf86c_2* GetZone3D_02012fe4();
extern "C" void* GetZoneEntry_0200fd0c(GameState*);
extern "C" int IsTypeInQueue_02046b60(Queue_02038598_5*, int);
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438**);
extern "C" void ShowGrottoEntrance_0208f748(void*, int);
extern "C" void func_020113e0(Struct_020113e0*);
extern "C" int func_0201b588(int);

// USA: HandleGrottoInfoPacket_ov017_021cf86c
extern "C" ARM void HandleGrottoInfoPacket_ov017_021cf86c(void*, Struct_ov017_021cf730_2* packet, GameState* gameState, Struct_ov017_021cf86c* gameResources, LocalWireless_0202c1a4* wireless) {
    if (packet->unknown_7_.unknown1_0_.unknown_0_3_ >= 0 && GetOwnProtagonistObjectIndex_0202c1a4(wireless) != packet->unknown_7_.unknown1_0_.unknown_0_3_) return;
    Struct_ov017_021cf86c_2* zone = GetZone3D_02012fe4();
    GrottoStruct* grotto;
    Queue_02038598_5* taskQueue = gameResources->pTaskQueue_36fc_;
    GetZoneEntry_0200fd0c(gameState);
    grotto = gameState->GetGrottoStruct();
    if (IsTypeInQueue_02046b60(taskQueue, 0x4e)) {
        Struct_ov017_021cf86c_4* guestGrottoExitTask = gameResources->pGuestGrottoExitTask_3ca4_;
        guestGrottoExitTask->pendingEntranceZoneId_3a_ = packet->unknown_4_;
        guestGrottoExitTask->pendingDiscoveryStateAndMapTypeAndUnknown_3c_ = packet->unknown_6_;
        guestGrottoExitTask->pendingGrottoFlags_3d_ = packet->unknown_7_.unknown_0_;
        guestGrottoExitTask->pendingQualityOrLegacyBossID_3e_ = packet->unknown_8_;
        guestGrottoExitTask->pendingLegacyBossLevel_3f_ = packet->unknown_9_;
        guestGrottoExitTask->pendingSeedOrMinTurns_40_ = packet->unknown_a_;
        guestGrottoExitTask->pendingEntranceX_42_ = packet->unknown_c_;
        guestGrottoExitTask->pendingEntranceY_44_ = packet->unknown_e_;
        guestGrottoExitTask->pendingEntranceZ_46_ = packet->entranceZ_10_;
        guestGrottoExitTask->pendingFloorZoneSetIndex_48_ = packet->floorZoneSetIndex_12_;
        guestGrottoExitTask->pendingGrottoRankAndEnviron_49_ = packet->grottoRankAndEnviron_13_.unknown_0_;
        guestGrottoExitTask->hasPendingGrotto_39_ = 1;
    } else {
        ((Struct_ov017_021cf86c_3*)grotto)->entranceZoneId_c_ = packet->unknown_4_;
        grotto->activeMapData.DiscoveryStateAndMapTypeAndUnknown = packet->unknown_6_;
        grotto->unknown_0[0] = packet->unknown_7_.unknown1_0_.unknown_0_0_ != 0;
        grotto->entranceX = (short)packet->unknown_c_ << 7;
        grotto->entranceY = (short)packet->unknown_e_ << 7;
        grotto->entranceZ = (short)packet->entranceZ_10_ << 7;
        grotto->activeMapData.QualityOrLegacyBossID = packet->unknown_8_;
        grotto->activeMapData.LegacyBossLevel = packet->unknown_9_;
        grotto->activeMapData.SeedOrMinTurns = packet->unknown_a_;
        grotto->activeStartingMonsterRank = packet->grottoRankAndEnviron_13_.unknown1_0_.unknown_0_0_;
        grotto->activeEnviron = packet->grottoRankAndEnviron_13_.unknown1_0_.unknown_0_4_;
        grotto->unknown_8 = packet->floorZoneSetIndex_12_;
        grotto->unknown_0[1] = 0;
    }
    if (grotto->unknown_0[0] && (grotto->activeMapData.GetDiscoveryState() == 2 || grotto->activeMapData.GetDiscoveryState() == 3)) {
        if (((Struct_ov017_021cf86c_3*)grotto)->entranceZoneId_c_ == gameState->GetProtagonist()->obj3D_.GetField06() && GetQueueHeadType_02046b24((QueueNode_02015438**)taskQueue) != 10) {
            ShowGrottoEntrance_0208f748(zone->grottoEntrance_2664_, 0);
        }
    }
    if (grotto->unknown_0[0] && packet->unknown_7_.unknown1_0_.unknown_0_2_ && (grotto->activeMapData.GetDiscoveryState() == 2 || grotto->activeMapData.GetDiscoveryState() == 3)) func_020113e0((Struct_020113e0*)gameState);
    if (func_0201b588(gameState->GetPartyMemberByIndex(0)->obj3D_.GetField06()) && packet->unknown_7_.unknown1_0_.unknown_0_2_) func_020113e0((Struct_020113e0*)gameState);
}
