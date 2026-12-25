#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

// USA: SendBattleCommandsRequest_ov017_021ca174
extern "C" ARM void SendBattleCommandsRequest_ov017_021ca174(unsigned short fieldMonsterId) {
	void* packetQueue = func_0202ae24();
	unsigned char packet[0x14];
	packet[0] = 0x59;
	*(unsigned short*)(packet + 4) = fieldMonsterId;
	QueueOutgoingPacket_0205e330(packetQueue, packet, 0);
}
