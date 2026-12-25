#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void func_0202ae18(void);
extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

// USA: SendFlagManagerChange_ov017_021d0924
extern "C" ARM void SendFlagManagerChange_ov017_021d0924(unsigned char changeType, unsigned char slot, unsigned short index, unsigned short value) {
	void* packetQueue = func_0202ae24();
	func_0202ae18();
	unsigned char packet[0x14];
	unsigned char* body = packet + 4;
	packet[0] = 0x9b;
	body[0] = changeType;
	body[1] = slot;
	*(unsigned short*)(body + 2) = index;
	*(unsigned short*)(body + 4) = value;
	QueueOutgoingPacket_0205e330(packetQueue, packet, 0);
}
