#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

// USA: SendJoinLockCommand_ov017_021ced48
extern "C" ARM void SendJoinLockCommand_ov017_021ced48(unsigned char command, unsigned char playerIndex) {
    void* packetQueue = func_0202ae24();
    unsigned char packet[0x14];
    unsigned char* body = packet + 4;
    packet[0] = 0x35;
    body[0] = command;
    body[1] = playerIndex;
    QueueOutgoingPacket_0205e330(packetQueue, packet, 0);
}
