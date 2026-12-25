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
extern "C" unsigned short* GetZone3D_02012fe4(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" void* func_0202ae24(void);

struct ActiveZone_020fdd44 {
    unsigned short zoneId_0_;
    unsigned short unknown_2_0_ : 4;
    unsigned short unknown_2_4_ : 12;
    unsigned short openDoorMask_4_;
};
extern "C" struct ActiveZone_020fdd44* GetActiveZones_02027ca4(void);
extern "C" struct ActiveZone_020fdd44* FindActiveZone_02028bd0(struct ActiveZone_020fdd44* zones, int zoneId);

struct Struct_ov017_0218e674;
extern "C" int IsEventTaskActive_ov017_021bd3a4(Struct_ov017_0218e674* eventTask);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" void* GetBattle_ov017_021b8470(void* battleManager);
extern "C" int func_ov017_021b8b94(void* arg0);

struct Struct_ov017_021c4fa0_6 {
    char unknown_0_[8];
    unsigned short eventId_8_;
    char unknown_a_[8];
    unsigned char isSentToGuests_12_;
    char unknown_13_[5];
    unsigned short syncEventId_18_;
    unsigned short zoneId_1a_;
    unsigned short alternateZoneId_1c_;
    char unknown_1e_[0x32];
    unsigned short flags_50_;
    short doneFlagOffset_52_;
#if defined(jpn)
    char unknown_54_[0xae];
#else
    char unknown1_54_[0xb2];
#endif
    unsigned char isScriptFinished_106_;
};

struct Struct_ov017_021c4fa0 {
    char unknown_0_[2];
    unsigned char isQueued_2_;
};

struct Struct_ov017_021c4fa0_2 {
    char unknown_0_[0xc];
    int scriptedBattleId_c_;
};

struct Struct_ov017_021c4fa0_3 {
    unsigned short zoneId_0_;
    unsigned short brokenPotOrBarrelMask_2_;
};

struct Struct_ov017_021c4fa0_4 {
    unsigned char recipientIndex_0_;
    unsigned char arrivalSyncType_1_;
    unsigned short eventOrBattleId_2_;
    short doneFlagOffsetOrBattleZoneId_4_;
    float dayTimer_8_;
    unsigned short brokenPotOrBarrelMask_c_;
    unsigned short openDoorMask_e_;
};

struct Struct_ov017_021c4fa0_5 {
    unsigned char kind_0_;
    struct Struct_ov017_021c4fa0_4 body_4_;
};

// USA: SendZoneEntryReply_ov017_021c4fa0
extern "C" ARM void SendZoneEntryReply_ov017_021c4fa0(int protagonistObjectIndex, int zoneId) {
    GameState* gameState;
    unsigned short* zone;
    void* packetQueue;
    char* battle;
    GameResources* gameResources;
    Struct_ov017_021c4fa0_4* body;
    Struct_ov017_021c4fa0_2* battleSetup;
    Struct_ov017_021c4fa0_6* eventTask;
    void* wireless;
    Struct_ov017_021c4fa0* battleManager;
    int isEventZone;
    ActiveZone_020fdd44* activeZone;
    Struct_ov017_021c4fa0_3* brokenMaskRecord;
    Struct_ov017_021c4fa0_5 packet;

    gameState = GameState::GetInstance();
    wireless = func_0202ae18();
    zone = GetZone3D_02012fe4();
    gameResources = GetGameResources();
    eventTask = (Struct_ov017_021c4fa0_6*)gameResources->unknown_ptr_array_371c[6];
    GetActiveZones_02027ca4();
    packetQueue = func_0202ae24();

    packet.kind_0_ = 0x8f;
    body = &packet.body_4_;
    memset(body, 0, sizeof(*body));
    body->arrivalSyncType_1_ = 0;
    body->recipientIndex_0_ = protagonistObjectIndex;
    body->dayTimer_8_ = -1.0f;

    battleManager = (Struct_ov017_021c4fa0*)gameResources->unknown_ptr_3718;
    battle = (char*)GetBattle_ov017_021b8470(battleManager);
    battleSetup = (Struct_ov017_021c4fa0_2*)func_ov017_021b8478(battleManager);

    if (IsNotLocalWirelessGuest_0202c508(wireless)) {
        isEventZone = 1;
        if (eventTask->zoneId_1a_ != zoneId || (eventTask->flags_50_ & 0x800)) {
            if (eventTask->alternateZoneId_1c_ != zoneId) {
                isEventZone = 0;
            }
        }
        if (IsEventTaskActive_ov017_021bd3a4((Struct_ov017_0218e674*)eventTask) && eventTask->isSentToGuests_12_ != 0 && eventTask->isScriptFinished_106_ == 0 && isEventZone) {
            body->arrivalSyncType_1_ = 1;
            if (eventTask->syncEventId_18_ == 0) {
                body->eventOrBattleId_2_ = eventTask->eventId_8_;
                body->doneFlagOffsetOrBattleZoneId_4_ = eventTask->doneFlagOffset_52_;
            } else {
                body->eventOrBattleId_2_ = eventTask->syncEventId_18_;
                body->doneFlagOffsetOrBattleZoneId_4_ = eventTask->doneFlagOffset_52_;
            }
        } else if (battleManager->isQueued_2_ != 0 && !(battle != NULL && battle[0x8e14] != 0) && battleSetup != NULL &&
                   !IsPartyMemberInBattle_020a35e0((unsigned char*)battleSetup, protagonistObjectIndex & 0xff) && !func_ov017_021b8b94(battleManager) && battleSetup->scriptedBattleId_c_ >= 0) {
            body->arrivalSyncType_1_ = 2;
            body->eventOrBattleId_2_ = battleSetup->scriptedBattleId_c_;
            body->doneFlagOffsetOrBattleZoneId_4_ = *zone;
        }

        body->dayTimer_8_ = gameState->GetDayTimer();
        activeZone = FindActiveZone_02028bd0(GetActiveZones_02027ca4(), zoneId);
        if (activeZone != NULL) {
            body->brokenPotOrBarrelMask_c_ = activeZone->unknown_2_4_;
            body->openDoorMask_e_ = activeZone->openDoorMask_4_;
        } else {
#if defined(jpn)
            brokenMaskRecord = (Struct_ov017_021c4fa0_3*)((char*)gameResources + 0x4204);
#else
            brokenMaskRecord = (Struct_ov017_021c4fa0_3*)((char*)gameResources + 0x44b4);
#endif
            if (brokenMaskRecord->zoneId_0_ == zoneId) {
                body->brokenPotOrBarrelMask_c_ = brokenMaskRecord->brokenPotOrBarrelMask_2_;
            } else {
                body->brokenPotOrBarrelMask_c_ = 0;
            }
            body->openDoorMask_e_ = 0;
        }
    }
    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
