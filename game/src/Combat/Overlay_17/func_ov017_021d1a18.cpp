#if defined(jpn)
enum { Enum_ov017_021d1a18_10100 = 0x27b4, Enum_ov017_021d1a18_10112 = 0x27c0 };
#else
enum { Enum_ov017_021d1a18_10100 = 0x2774, Enum_ov017_021d1a18_10112 = 0x2780 };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct LocalWireless_0202c1a4 {
    char unknown_0_[0x1038];
    signed char protagonistObjectIndexByConsole_1038_[16];
};

extern "C" int* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);
extern "C" void* GetZoneEntry_0200fd0c(GameState* gameState);
extern "C" void* GetZone3D_02012fe4(void* arg0);
extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021d1a18 { int x_0_, y_4_, z_8_; };

struct Struct_ov017_021d1a18_2 {
    short shipFeatureId_0_0_ : 14;
    short isShipAtSea_1_6_ : 2;
};

struct Struct_ov017_021d1a18_3 {
    short shipZoneId_0_;
    struct Struct_ov017_021d1a18_2 shipFeatureId_2_;
    short x_4_;
    short y_6_;
    short z_8_;
    unsigned short shipRotation_a_;
    unsigned char unknown_c_;
};

struct Struct_ov017_021d1a18_4 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    Struct_ov017_021d1a18_3 body_4_;
};

// USA: QueueShipPositionPacket_ov017_021d1a18
extern "C" ARM void QueueShipPositionPacket_ov017_021d1a18(int shipZoneId, short shipFeatureId, short isShipAtSea, unsigned char arg3) {
    if (!IsLocalWirelessOn_0202b7d8(func_0202ae18())) return;
    if (GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)func_0202ae18()) != 0) return;

    ((int)GetGameResources());
    GameState* gameState = GameState::GetInstance();
    void* zone = GetZone3D_02012fe4(GetZoneEntry_0200fd0c(gameState));
    void* packetQueue = func_0202ae24();

    struct Struct_ov017_021d1a18_4 packet;
    packet.kind_0_ = 0xb2;
    packet.body_4_.shipZoneId_0_ = (shipZoneId == 0) ? 1 : shipZoneId;
    packet.body_4_.shipFeatureId_2_.shipFeatureId_0_0_ = shipFeatureId;
    packet.body_4_.shipFeatureId_2_.isShipAtSea_1_6_ = isShipAtSea;

    struct Struct_ov017_021d1a18 shipPosition = *(struct Struct_ov017_021d1a18*)((char*)zone + Enum_ov017_021d1a18_10100);
    packet.body_4_.x_4_ = (short)(shipPosition.x_0_ >> 7);
    packet.body_4_.y_6_ = (short)(shipPosition.y_4_ >> 7);
    packet.body_4_.z_8_ = (short)(shipPosition.z_8_ >> 7);

    packet.body_4_.shipRotation_a_ = *(int*)((char*)zone + Enum_ov017_021d1a18_10112);
    packet.body_4_.unknown_c_ = arg3;
    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
