#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021ce014 {
	unsigned char kind_0_;
	unsigned char unknown_1_[3];
	unsigned short effectKind_4_;
	unsigned short effectValue_6_;
	unsigned short memberIndexOrBits_8_;
	unsigned char unknown_a_[10];
};

// USA: SendFieldActionEffect_ov017_021ce014
extern "C" ARM void SendFieldActionEffect_ov017_021ce014(int actorObjectIndex, unsigned short effectKind, unsigned short effectValue, unsigned short memberIndexOrBits) {
	Struct_ov017_021ce014 packet;
	void* packetQueue = func_0202ae24();
	packet.kind_0_ = 0x11;
	packet.effectKind_4_ = effectKind;
	packet.effectValue_6_ = effectValue;
	packet.memberIndexOrBits_8_ = memberIndexOrBits;
	QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
