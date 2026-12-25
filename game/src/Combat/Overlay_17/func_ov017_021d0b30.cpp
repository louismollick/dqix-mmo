#include <globaldefs.h>
#include "std_library_functions.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void func_02042764(char* arg0, void* arg1, int arg2);

struct Struct_ov017_021d0b30 {
    unsigned short progressCode_0_;
    unsigned short joiningPlayerIndex_2_;
    char joiningPlayerName_4_[12];
};
struct Struct_ov017_021d0b30_2 {
    unsigned char kind_0_;
    unsigned char unknown_1_[3];
    struct Struct_ov017_021d0b30 body_4_;
};

// USA: SendJoinLeaveProgress_ov017_021d0b30
extern "C" ARM void SendJoinLeaveProgress_ov017_021d0b30(unsigned short progressCode, unsigned short joiningPlayerIndex, char* joiningPlayerName) {
#if defined(jpn)
 enum {Enum_ov017_021d0b30_860=0x13c, Enum_ov017_021d0b30_48=0xc};
#else
 enum {Enum_ov017_021d0b30_860=0x35c, Enum_ov017_021d0b30_48=0x30};
#endif
    void* packetQueue = func_0202ae24();
    struct Struct_ov017_021d0b30_2 packet;
    struct Struct_ov017_021d0b30* body = &packet.body_4_;

    packet.kind_0_ = 0x2a;
    body->progressCode_0_ = progressCode;
    body->joiningPlayerIndex_2_ = joiningPlayerIndex;
    if (joiningPlayerName != 0) {
        strcpy(body->joiningPlayerName_4_, joiningPlayerName);
    }
    QueueOutgoingPacket_0205e330(packetQueue, &packet, 0);

    if (progressCode != 0) return;

    unsigned char* gameResources = (unsigned char*)GetGameResources();
    unsigned char* storedName = gameResources + Enum_ov017_021d0b30_860 + 0x4000 + joiningPlayerIndex * Enum_ov017_021d0b30_48;
    if (storedName == 0) return;

#if defined(jpn)
    strcpy((char*)storedName, joiningPlayerName);

#else
    char decodedName[Enum_ov017_021d0b30_48];
    __clear(decodedName, Enum_ov017_021d0b30_48);
    func_02042764(joiningPlayerName, decodedName, 1);
    strcpy((char*)storedName, decodedName);

#endif
}
