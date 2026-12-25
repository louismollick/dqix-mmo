#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct StopLadderActionPacket_ov017_021d440c {
	unsigned char kind_0_;
	unsigned char unknown_1_[3];
	unsigned char memberIndex_4_;
	unsigned char unknown_5_[15];
};

// USA: SendStopLadderAction_ov017_021d440c
extern "C" ARM void SendStopLadderAction_ov017_021d440c(int memberIndex) {
	StopLadderActionPacket_ov017_021d440c packet;
	void* packetQueue = func_0202ae24();
	packet.kind_0_ = 0x3c;
	packet.memberIndex_4_ = (unsigned char)memberIndex;
	QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
