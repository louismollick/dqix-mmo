#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

// USA: SetStarflightStop_ov017_021d1c2c
extern "C" ARM void SetStarflightStop_ov017_021d1c2c(unsigned char starflightStop, unsigned short arg1) {
	func_0202ae18();
	if (!IsNotLocalWirelessGuest_0202c508()) return;
	unsigned char* zone = (unsigned char*)GetZone3D_02012fe4();
#if defined(jpn)
	*(unsigned short*)(zone + 0x27f4) = starflightStop;
	*(unsigned short*)(zone + 0x27f6) = arg1;
#else
	*(unsigned short*)(zone + 0x27b4) = starflightStop;
	*(unsigned short*)(zone + 0x27b6) = arg1;
#endif
	void* packetQueue = func_0202ae24();
	unsigned char packet[0x14];
	packet[0] = 0xb3;
	packet[4] = (unsigned char)starflightStop;
	packet[5] = (unsigned char)arg1;
	QueueOutgoingPacket_0205e330(packetQueue, packet, 0);
}
