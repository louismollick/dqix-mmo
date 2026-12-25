#include <globaldefs.h>
#include "Combat/ActorAction.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
struct LocalWireless_0202b2f0;
extern "C" int IsLocalWirelessPlayerDisconnected_0202c578(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" void* func_0202ae24(void);
extern "C" unsigned char GetOwnPartyLeaderObjectIndex_020100b0(GameState* gameState);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021d3f00 {
    unsigned char phase_0_;
    unsigned char isEnteredAtTop_1_;
    unsigned char climbDirection_2_0_ : 4;
    unsigned char unknown_2_4_ : 4;
    unsigned char leaderObjectIndex_3_;
    int animationTime_4_;
};

struct Struct_ov017_021d3f00_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    struct Struct_ov017_021d3f00 body_4_;
    unsigned char unknown_c_[8];
};

// USA: QueueLadderActionPacket_ov017_021d3f00
extern "C" ARM void QueueLadderActionPacket_ov017_021d3f00(LadderAction_02037d10* ladderAction, unsigned char climbDirection, unsigned char arg2) {
    if (!ladderAction) return;
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    if (IsLocalWirelessPlayerDisconnected_0202c578((struct LocalWireless_0202b2f0*)wireless, 0)) return;
    void* packetQueue = func_0202ae24();

    struct Struct_ov017_021d3f00_2 packet;
    struct Struct_ov017_021d3f00* body = &packet.body_4_;
    packet.kind_0_ = 0x3b;
    body->phase_0_ = ladderAction->phase_1_;
    body->isEnteredAtTop_1_ = ladderAction->isEnteredAtTop_3_;
    body->climbDirection_2_0_ = climbDirection;
    body->unknown_2_4_ = arg2;
    body->animationTime_4_ = ladderAction->pausedAnimationTime_48_;
    body->leaderObjectIndex_3_ = GetOwnPartyLeaderObjectIndex_020100b0(gameState);
    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
