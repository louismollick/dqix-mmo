#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif
struct Struct_ov017_021cf730_2 {
    unsigned short unknown_0_; unsigned char unknown_2_;
    union {
        unsigned char unknown_0_;
        struct { unsigned char unknown_0_0_ : 1; unsigned char unknown_0_1_ : 1; unsigned char unknown_0_2_ : 1; signed char unknown_0_3_ : 5; } unknown1_0_;
    } unknown_3_;
    unsigned char unknown_4_; unsigned char unknown_5_; unsigned short unknown_6_;
    unsigned short unknown_8_; unsigned short unknown_a_; unsigned short unknown_c_; signed char unknown_e_;
    union { unsigned char unknown_0_; struct { unsigned char unknown_0_0_ : 4; unsigned char unknown_0_4_ : 4; } unknown1_0_; } unknown_f_;
};

struct Struct_ov017_021cf730 { char unknown_0_[0xc]; int entranceZoneId_c_; };
extern "C" int* func_0202ae18();
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" int IsLocalWirelessGuest_0202c540(int*);
extern "C" void* func_0202ae24();
extern "C" void QueueOutgoingPacket_0205e330(void*, void*, int);

// USA: SendGrottoInfo_ov017_021cf730
extern "C" ARM void SendGrottoInfo_ov017_021cf730(signed char recipientIndex, unsigned char areChestsMarkedOpened) {
    int* wireless = func_0202ae18();
    if (!IsLocalWirelessOn_0202b7d8(wireless) || IsLocalWirelessGuest_0202c540(wireless)) return;
    GameState* gameState = GameState::GetInstance();
    void* packetQueue = func_0202ae24();
    unsigned char packet[0x14];
    Struct_ov017_021cf730_2* body = (Struct_ov017_021cf730_2*)(packet + 4);
    GrottoStruct* grotto = gameState->GetGrottoStruct();
    packet[0] = 0xa0;
    body->unknown_0_ = ((Struct_ov017_021cf730*)grotto)->entranceZoneId_c_;
    body->unknown_2_ = grotto->activeMapData.DiscoveryStateAndMapTypeAndUnknown;
    body->unknown_3_.unknown1_0_.unknown_0_0_ = grotto->unknown_0[0] != 0;
    body->unknown_3_.unknown1_0_.unknown_0_2_ = areChestsMarkedOpened;
    body->unknown_8_ = grotto->entranceX >> 7;
    body->unknown_a_ = grotto->entranceY >> 7;
    body->unknown_c_ = grotto->entranceZ >> 7;
    body->unknown_4_ = grotto->activeMapData.QualityOrLegacyBossID;
    body->unknown_5_ = grotto->activeMapData.LegacyBossLevel;
    body->unknown_6_ = grotto->activeMapData.SeedOrMinTurns;
    body->unknown_f_.unknown1_0_.unknown_0_0_ = grotto->activeStartingMonsterRank;
    body->unknown_f_.unknown1_0_.unknown_0_4_ = grotto->activeEnviron;
    body->unknown_e_ = *((signed char*)grotto + 8);
    body->unknown_3_.unknown1_0_.unknown_0_3_ = recipientIndex;
    QueueOutgoingPacket_0205e330(packetQueue, packet, 0);
}
