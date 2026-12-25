#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

// USA: SendGuestGrottoExit_ov017_021cfabc
extern "C" ARM void SendGuestGrottoExit_ov017_021cfabc(void) {
    void* wireless = func_0202ae18();
    if (IsLocalWirelessOn_0202b7d8((int*)wireless) != 0 && IsLocalWirelessGuest_0202c540(wireless) == 0) {
        GameState::GetInstance();
        void* packetQueue = func_0202ae24();
        unsigned char packet[0x14];
        packet[0] = 0xa1;
        QueueOutgoingPacket_0205e330(packetQueue, packet, 0);
    }
}
