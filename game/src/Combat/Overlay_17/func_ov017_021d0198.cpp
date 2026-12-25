#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021d0198 {
	unsigned char messageKind_0_;
	unsigned char giverMemberIndex_1_;
	unsigned char receiverMemberIndex_2_;
	unsigned char unknown_3_;
	unsigned short itemId_4_;
};

struct Struct_ov017_021d0198_2 {
	unsigned char kind_0_;
	unsigned char unknown_1_[3];
	Struct_ov017_021d0198 body_4_;
	unsigned char unknown_a_[10];
};

// USA: SendItemTransferMessage_ov017_021d0198
extern "C" ARM void SendItemTransferMessage_ov017_021d0198(int messageKind, int giverMemberIndex, int receiverMemberIndex, int itemId) {
	Struct_ov017_021d0198_2 packet;
	void* packetQueue = func_0202ae24();
	packet.kind_0_ = 0xaa;
	Struct_ov017_021d0198* body = &packet.body_4_;
	body->messageKind_0_ = (unsigned char)messageKind;
	body->giverMemberIndex_1_ = (unsigned char)giverMemberIndex;
	body->receiverMemberIndex_2_ = (unsigned char)receiverMemberIndex;
	body->itemId_4_ = (unsigned short)itemId;
	QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);
}
