#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void __clear(void* arg0, int arg1);
extern "C" void func_02042764(char* arg0, void* arg1, int arg2);
extern "C" void func_ov017_0219558c(unsigned char* arg0, int arg1);

struct LocalWireless_0202c1a4;
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);
extern "C" void func_ov017_021954c4(void* arg0, int arg1);
extern "C" void func_ov017_0219541c(void* arg0, int arg1, char* arg2);
extern "C" void func_ov017_021afae8(unsigned char* arg0, int arg1);
extern "C" void func_ov017_021afafc(unsigned char* arg0, int arg1);
extern "C" void func_ov017_021afb10(void* arg0);
extern "C" void func_ov017_021afb1c(void* arg0);
extern "C" void func_ov017_021afb28(void* arg0);
extern "C" void func_ov017_021afb34(void* arg0, int arg1);
extern "C" void func_ov017_021afb84(void* arg0, int arg1);

struct Struct_ov017_021d0bd4_2 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[3];
    unsigned short progressCode_4_;
    unsigned short joiningPlayerIndex_6_;
    char joiningPlayerName_8_[12];
};

struct Struct_ov017_021d0bd4 {
    unsigned char joiningPlayerIndex_0_;
    unsigned char memberCount_1_;
    char joiningPlayerName_2_[14];
};

// USA: HandleJoinLeaveProgressPacket_ov017_021d0bd4
extern "C" ARM void HandleJoinLeaveProgressPacket_ov017_021d0bd4(int senderIndex, Struct_ov017_021d0bd4_2* packet, int gameState, unsigned char* gameResources, struct LocalWireless_0202c1a4* wireless) {
#if defined(jpn)
 enum {Enum_ov017_021d0bd4_2864=0x910, Enum_ov017_021d0bd4_860=0x13c, Enum_ov017_021d0bd4_48=0xc};
#else
 enum {Enum_ov017_021d0bd4_2864=0xb30, Enum_ov017_021d0bd4_860=0x35c, Enum_ov017_021d0bd4_48=0x30};
#endif
    unsigned char* joinTask = *(unsigned char**)(gameResources + 0x3000 + Enum_ov017_021d0bd4_2864);
    switch (packet->progressCode_4_) {
    case 0: {
        func_ov017_021954c4(gameResources, packet->joiningPlayerIndex_6_);
        Struct_ov017_021d0bd4 joinRequest;
        joinRequest.joiningPlayerIndex_0_ = packet->joiningPlayerIndex_6_;
        joinRequest.memberCount_1_ = 1;
        strcpy(joinRequest.joiningPlayerName_2_, packet->joiningPlayerName_8_);
        func_ov017_0219541c(gameResources, packet->joiningPlayerIndex_6_, (char*)&joinRequest);
        unsigned char* storedName = gameResources + Enum_ov017_021d0bd4_860 + 0x4000 + packet->joiningPlayerIndex_6_ * Enum_ov017_021d0bd4_48;
        if (storedName == 0) break;
#if defined(jpn)
        strcpy((char*)storedName, packet->joiningPlayerName_8_);
#else
        char decodedName[Enum_ov017_021d0bd4_48];
        __clear(decodedName, Enum_ov017_021d0bd4_48);
        func_02042764(packet->joiningPlayerName_8_, decodedName, 1);
        strcpy((char*)storedName, decodedName);
#endif

        break;
    }
    case 1:
        if (GetOwnProtagonistObjectIndex_0202c1a4(wireless) == 0) {
            func_ov017_021afae8(joinTask, (unsigned char)senderIndex);
        }
        break;
    case 2:
        if (GetOwnProtagonistObjectIndex_0202c1a4(wireless) == 0) {
            func_ov017_021afafc(joinTask, (unsigned char)senderIndex);
        }
        break;
    case 3:
        if (joinTask[9] == 2) {
            func_ov017_021afb10(joinTask);
        }
        break;
    case 4:
        func_ov017_021afb1c(joinTask);
        break;
    case 5:
        func_ov017_021afb28(joinTask);
        break;
    case 6:
        func_ov017_021afb34(joinTask, (unsigned char)senderIndex);
        break;
    case 7:
        func_ov017_021afb84(joinTask, 2);
        break;
    case 8:
        func_ov017_021afb84(joinTask, 1);
        break;
    case 9:
        func_ov017_0219558c(gameResources, senderIndex);
        break;
    }
}
