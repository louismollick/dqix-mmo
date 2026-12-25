#include <globaldefs.h>

struct Struct_0202c7bc_2;
extern "C" ARM void ResetPacketNodeList_0205e16c(struct Struct_0202c7bc_2* list);
extern "C" void ResetLocalWirelessPacketQueue_0205e22c(void* packetQueue);

struct Struct_0202c7bc {
    unsigned char unknown_0_[0x14];
    unsigned short protagonistObjectIndex_14_;
    unsigned short flags_16_;
    unsigned int pNext_18_;
};

// USA: ConstructLocalWirelessPacketQueue_0202c7bc
extern "C" ARM void* ConstructLocalWirelessPacketQueue_0202c7bc(void* packetQueue) {
    struct Struct_0202c7bc* node = (struct Struct_0202c7bc*)packetQueue;
    struct Struct_0202c7bc* nodesEnd = (struct Struct_0202c7bc*)((char*)packetQueue + 0x1500);
    do {
        node->protagonistObjectIndex_14_ = 0;
        node->flags_16_ = 0;
        node->pNext_18_ = 0;
        node++;
    } while (node < nodesEnd);
    ResetPacketNodeList_0205e16c((struct Struct_0202c7bc_2*)((char*)packetQueue + 0x1500));
    ResetPacketNodeList_0205e16c((struct Struct_0202c7bc_2*)((char*)packetQueue + 0x150c));
    ResetPacketNodeList_0205e16c((struct Struct_0202c7bc_2*)((char*)packetQueue + 0x1518));
    ResetLocalWirelessPacketQueue_0205e22c(packetQueue);
    return packetQueue;
}
