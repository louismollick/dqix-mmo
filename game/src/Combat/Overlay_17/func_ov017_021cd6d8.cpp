#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_02061c04_10 {
	unsigned short zoneId_0_;
	unsigned short eventId_2_;
	unsigned short syncEventId_4_;
	short doneFlagOffset_6_;
	unsigned char unknown_8_;
	unsigned short alternateZoneId_a_;
	signed char targetPlayerIndex_c_;
	unsigned char unknown_d_;
	int dayTimer_10_;
};

// USA: func_ov017_021cd6d8
extern "C" ARM void func_ov017_021cd6d8(Struct_02061c04_10* arg0) {
	void* var0 = func_0202ae24();
	unsigned char var1[0x14];
	var1[0] = 0x8e;
	unsigned char* var2 = var1 + 4;
	*(unsigned short*)(var2 + 0) = arg0->zoneId_0_;
	*(unsigned short*)(var2 + 2) = arg0->eventId_2_;
	*(unsigned short*)(var2 + 4) = arg0->syncEventId_4_;
	var2[0xa] = arg0->unknown_8_;
	*(unsigned short*)(var2 + 6) = arg0->alternateZoneId_a_;
	*(short*)(var2 + 8) = arg0->doneFlagOffset_6_;
	*(int*)(var2 + 0xc) = arg0->dayTimer_10_;
	*(signed char*)(var2 + 0xb) = arg0->targetPlayerIndex_c_;
	QueueOutgoingPacket_0205e330(var0, var1, 0);
}
