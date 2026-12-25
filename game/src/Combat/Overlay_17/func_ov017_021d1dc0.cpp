#include <globaldefs.h>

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
extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021d1dc0 {
	short starflightStop_0_;
	short zoneId_2_;
	short eventId_4_;
	short secondEventId_6_;
	short positionX_8_;
	short positionY_a_;
	short positionZ_c_;
};

struct Struct_ov017_021d1dc0_2 {
	unsigned char kind_0_;
	unsigned char unknown_1_[3];
	Struct_ov017_021d1dc0 body_4_;
	unsigned char unknown_12_[2];
};

// USA: SendStarflightDestination_ov017_021d1dc0
extern "C" ARM void SendStarflightDestination_ov017_021d1dc0(unsigned short starflightStop, int zoneId, int* position, int eventId, int secondEventId) {
	if (!IsLocalWirelessOn_0202b7d8(func_0202ae18())) return;
	if (GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)func_0202ae18()) != 0) return;
	void* packetQueue = func_0202ae24();

	struct Struct_ov017_021d1dc0_2 packet;
	packet.kind_0_ = 0xb5;
	packet.body_4_.starflightStop_0_ = starflightStop;
	packet.body_4_.zoneId_2_ = zoneId;
	packet.body_4_.eventId_4_ = eventId;
	packet.body_4_.secondEventId_6_ = (short)secondEventId;
	packet.body_4_.positionX_8_ = (short)(position[0] >> 7);
	packet.body_4_.positionY_a_ = (short)(position[1] >> 7);
	packet.body_4_.positionZ_c_ = (short)(position[2] >> 7);
	QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
