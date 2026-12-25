#include <globaldefs.h>
struct Struct_0205e3ec { unsigned int unknown_0_[4]; };
struct LocalWirelessPacket_0205e330_3 { unsigned char kind_0_; unsigned char sequenceNumber_1_; unsigned char unknown_2_[2]; struct Struct_0205e3ec payload_4_; };
// USA: CopyLocalWirelessPacket_0205e3ec
extern "C" ARM struct LocalWirelessPacket_0205e330_3* CopyLocalWirelessPacket_0205e3ec(struct LocalWirelessPacket_0205e330_3* destination, struct LocalWirelessPacket_0205e330_3* packet) {
    destination->kind_0_ = packet->kind_0_;
    destination->sequenceNumber_1_ = packet->sequenceNumber_1_;
    destination->payload_4_ = packet->payload_4_;
    return destination;
}
