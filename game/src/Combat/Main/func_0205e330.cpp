#include <globaldefs.h>

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


extern "C" void SaveAndDisableVCounterInterrupt_020d8654(void);
extern "C" void func_020d84e4(void);
extern "C" void func_020d84e8(void);
extern "C" void* func_0202ae18(void);
extern "C" void RestoreVCounterInterrupt_020d8694(void);
extern "C" void func_020c9be0(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);

struct Struct_0205e1e4_2 {
    char unknown_0_[0x18];
    struct Struct_0205e1e4_2* unknown_18_;
};
struct Struct_0205e1e4 {
    struct Struct_0205e1e4_2* unknown_0_;
    struct Struct_0205e1e4_2* unknown_4_;
    int unknown_8_;
};
extern "C" struct Struct_0205e1e4_2* PopPacketNode_0205e1e4(struct Struct_0205e1e4* list);

struct Struct_0205e18c_2 {
    char unknown_0_[0x18];
    struct Struct_0205e18c_2* unknown_18_;
};
struct Struct_0205e18c {
    struct Struct_0205e18c_2* pHead_0_;
    struct Struct_0205e18c_2* pTail_4_;
    int nodeCount_8_;
};
extern "C" void AppendPacketNode_0205e18c(struct Struct_0205e18c* list, struct Struct_0205e18c_2* node);

struct Struct_0205e3ec { unsigned int unknown_0_[4]; };
struct LocalWirelessPacket_0205e330_3 { unsigned char kind_0_; unsigned char sequenceNumber_1_; unsigned char unknown_2_[2]; struct Struct_0205e3ec payload_4_; };
extern "C" struct LocalWirelessPacket_0205e330_3* CopyLocalWirelessPacket_0205e3ec(struct LocalWirelessPacket_0205e330_3* destination, struct LocalWirelessPacket_0205e330_3* packet);

struct LocalWirelessPacketNode_0205e330 {
    char unknown_0_[0x16];
    short flags_16_;
};

struct Struct_0205e330_2 {
    char unknown_0_[0x508];
    volatile int freeCount_508_;
    char unknown_50c_[0x514 - 0x508 - 4];
    volatile int outgoingCount_514_;
    char unknown_518_[0x520 - 0x514 - 4];
    volatile int incomingCount_520_;
};

// USA: QueueOutgoingPacket_0205e330
extern "C" ARM void QueueOutgoingPacket_0205e330(unsigned char* packetQueue, struct LocalWirelessPacket_0205e330_3* packet, short flags) {
    struct Struct_0205e1e4_2* node;

    SaveAndDisableVCounterInterrupt_020d8654();
    func_020d84e4();

    if (IsLocalWirelessOn_0202b7d8((int*)func_0202ae18())) {
        node = PopPacketNode_0205e1e4((struct Struct_0205e1e4*)(packetQueue + 0x1500));
        if (node != NULL) {
            CopyLocalWirelessPacket_0205e3ec((struct LocalWirelessPacket_0205e330_3*)node, packet);
            ((struct LocalWirelessPacketNode_0205e330*)node)->flags_16_ = flags;
            AppendPacketNode_0205e18c((struct Struct_0205e18c*)(packetQueue + 0x150c), (struct Struct_0205e18c_2*)node);
        } else {
            for (int i = 0; i < ((struct Struct_0205e330_2*)(packetQueue + 0x1000))->freeCount_508_; i++);

            for (int i = 0; i < ((struct Struct_0205e330_2*)(packetQueue + 0x1000))->outgoingCount_514_; i++);

            for (int i = 0; i < ((struct Struct_0205e330_2*)(packetQueue + 0x1000))->incomingCount_520_; i++);

            func_020c9be0();
        }
    }

    func_020d84e8();
    RestoreVCounterInterrupt_020d8694();
}
