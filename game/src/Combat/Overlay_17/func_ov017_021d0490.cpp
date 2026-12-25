#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "World/ZoneResourceTree.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);
extern "C" int GetStoryChapter_0201079c(char* gameState);
extern "C" int GetStoryStep_020107d0(char* gameState);
extern "C" int GetStorySubStep_02010804(char* gameState);
struct Struct_ov017_021d0490_4;
extern "C" Struct_ov017_021d0490_4* GetBattle_ov017_021b8470(void* battleManager);

struct Struct_ov017_0218e674;
extern "C" int IsEventTaskActive_ov017_021bd3a4(Struct_ov017_0218e674* eventTask);

struct Struct_ov017_021d0490_7 {
    unsigned char unknown_0_[0x12];
    unsigned char isSentToGuests_12_;
    unsigned char unknown_13_[0x16 - 0x13];
    unsigned short eventId_16_;
    unsigned short syncEventId_18_;
    unsigned short zoneId_1a_;
    unsigned short alternateZoneId_1c_;
    unsigned char unknown_1e_[0x52 - 0x1e];
    short doneFlagOffset_52_;
#if defined(jpn)
    unsigned char unknown1_54_[0x98 - 0x54];
#else
    unsigned char unknown_54_[0x9c - 0x54];
#endif

    unsigned char isZoneEntryEvent_9c_;
};

struct Struct_ov017_021d0490 {
    unsigned char unknown_0_[2];
    unsigned char isQueued_2_;
    unsigned char isRunning_3_;
};

struct Struct_ov017_021d0490_2 {
    unsigned char unknown_0_[2];
    unsigned short battleZoneId_2_;
    unsigned char unknown_4_[0xc - 4];
    int scriptedBattleId_c_;
};

struct Struct_ov017_021d0490_3 {
    unsigned char unknown_0_[0xc];
    int scriptedBattleId_c_;
};

struct Struct_ov017_021d0490_4 {
    unsigned char unknown_0_[0x8e14];
    signed char battleOutcome_8e14_;
    unsigned char unknown_8e15_[3];
    Struct_ov017_021d0490_3* pBattleSetup_8e18_;
};

struct Struct_ov017_021d0490_5 {
    unsigned char storyChapter_0_;
    unsigned char storyStep_1_;
    unsigned char storySubStep_2_;
    unsigned char recipientIndex_3_0_ : 2;
    unsigned char : 1;
    unsigned char hostSyncType_3_3_ : 2;
    unsigned char isSentToGuests_3_5_ : 1;
    unsigned short hostZoneId_4_;
    unsigned short alternateZoneId_6_;
    unsigned short eventOrBattleId_8_;
    unsigned short doneFlagOffsetOrBattleZoneId_a_;
    unsigned short eventZoneId_c_;
    unsigned short hostSyncEventId_e_;
};

struct Struct_ov017_021d0490_6 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    Struct_ov017_021d0490_5 body_4_;
};

static inline Struct_ov017_021d0490_7* inline_ov017_021d0490(GameResources* arg0) { return (Struct_ov017_021d0490_7*)arg0->unknown_ptr_array_371c[6]; }
static inline Struct_ov017_021d0490* inline_ov017_021d0490_2(GameResources* arg0) { return (Struct_ov017_021d0490*)arg0->unknown_ptr_3718; }
static inline Struct_ov017_021d0490* inline_ov017_021d0490_3(GameResources* arg0) { return (Struct_ov017_021d0490*)arg0->unknown_ptr_array_3afc[13]; }

// USA: SendHostSyncOrRequest_ov017_021d0490
extern "C" ARM void SendHostSyncOrRequest_ov017_021d0490(int recipientIndex) {
    GameState* gameState = GameState::GetInstance();
    void* wireless = func_0202ae18();
    unsigned short* zone = (unsigned short*)GetZone3D_02012fe4();
    GameResources* gameResources = GetGameResources();
    Struct_ov017_021d0490_7* eventTask = inline_ov017_021d0490(gameResources);
    Struct_ov017_021d0490* battleManager = inline_ov017_021d0490_2(gameResources);
    Struct_ov017_021d0490* joinTask = inline_ov017_021d0490_3(gameResources);
    void* packetQueue = func_0202ae24();
    Struct_ov017_021d0490_6 packet;
    packet.kind_0_ = 0x97;
    Struct_ov017_021d0490_5* body = &packet.body_4_;

    if (IsNotLocalWirelessGuest_0202c508(wireless) != 0) {
        body->recipientIndex_3_0_ = recipientIndex;
        body->storyChapter_0_ = GetStoryChapter_0201079c((char*)gameState);
        body->storyStep_1_ = GetStoryStep_020107d0((char*)gameState);
        body->storySubStep_2_ = GetStorySubStep_02010804((char*)gameState);
        body->hostZoneId_4_ = *zone;
        Struct_ov017_021d0490_4* battle = GetBattle_ov017_021b8470(battleManager);

        if (IsEventTaskActive_ov017_021bd3a4((Struct_ov017_0218e674*)eventTask) && eventTask->eventId_16_ != 0 && eventTask->isZoneEntryEvent_9c_ == 0) {
            body->hostSyncType_3_3_ = 1;
            body->eventOrBattleId_8_ = eventTask->eventId_16_;
            body->doneFlagOffsetOrBattleZoneId_a_ = eventTask->doneFlagOffset_52_;
            body->eventZoneId_c_ = eventTask->zoneId_1a_;
            body->hostSyncEventId_e_ = eventTask->syncEventId_18_;
            body->alternateZoneId_6_ = eventTask->alternateZoneId_1c_;
            body->isSentToGuests_3_5_ = eventTask->isSentToGuests_12_;
        } else if ((battleManager->isRunning_3_ != 0 || (joinTask->isRunning_3_ != 0 && battleManager->isQueued_2_ != 0)) && battle != NULL &&
                   battle->battleOutcome_8e14_ == 0) {
            Struct_ov017_021d0490_2* battleSetup = (Struct_ov017_021d0490_2*)func_ov017_021b8478(battleManager);
            body->hostSyncType_3_3_ = 0;
            body->eventOrBattleId_8_ = battleSetup->scriptedBattleId_c_;
            body->doneFlagOffsetOrBattleZoneId_a_ = battleSetup->battleZoneId_2_;
        } else if (battleManager->isRunning_3_ != 0 && battle->pBattleSetup_8e18_->scriptedBattleId_c_ == 0x13) {
            body->hostSyncType_3_3_ = 1;
            body->eventOrBattleId_8_ = 0x71e8;
            body->doneFlagOffsetOrBattleZoneId_a_ = 0xffff;
            body->eventZoneId_c_ = 0x199;
            body->hostSyncEventId_e_ = 0x71e8;
            body->isSentToGuests_3_5_ = 1;
        } else {
            body->hostSyncType_3_3_ = 2;
        }
    }
    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
