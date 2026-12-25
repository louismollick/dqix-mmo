#include <globaldefs.h>


extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

union Struct_ov017_021c9168 {
    struct { unsigned char unknown_0_0_ : 4; unsigned char unknown_0_4_ : 4; } unknown_0_;
    struct { char unknown_0_0_ : 4; char unknown_0_4_ : 4; } unknown1_0_;
};

struct Struct_ov017_021c9168_2 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[3];
    unsigned short unknown_4_;
    unsigned char unknown_6_[1];
    union Struct_ov017_021c9168 unknown_7_;
    unsigned short unknown_8_;
    unsigned short unknown_a_;
    unsigned int unknown_c_;
    unsigned int unknown_10_;
};

struct Vector3_ov017_021c9168 { int x, y, z; };

// USA: func_ov017_021c9168
extern "C" ARM void func_ov017_021c9168(int arg0, int arg1, int arg2, int arg3,
        struct Vector3_ov017_021c9168 position, struct Vector3_ov017_021c9168 rotation, int arg10) {
    void* var0 = func_0202ae24();

    struct Struct_ov017_021c9168_2 var1;
    var1.unknown_0_ = 0x84;
    var1.unknown_4_ = (unsigned short)arg0;
    var1.unknown_7_.unknown_0_.unknown_0_0_ = (unsigned char)arg1;
    var1.unknown_7_.unknown1_0_.unknown_0_4_ = (char)arg10;
    var1.unknown_c_ = position.x;
    var1.unknown_10_ = position.z;
    var1.unknown_a_ = (unsigned short)rotation.y;
    var1.unknown_8_ = (unsigned short)arg3;

    QueueOutgoingPacket_0205e330(var0, &var1, 0);
}
