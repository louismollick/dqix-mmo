#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

#if defined(jpn)
enum { Enum_ov017_021ca9bc_1816 = 0x508 };
#else
enum { Enum_ov017_021ca9bc_1816 = 0x718 };
#endif

extern "C" void* func_ov017_021b8478(void* arg0);
extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021ca9bc_5 {
    char unknown_0_[2];
    unsigned char unknown_2_[8];
    unsigned char unknown_a_0_ : 4;
    unsigned char unknown_a_4_ : 4;
    char unknown_b_[0x18 - 0xb];
};

struct Struct_ov017_021ca9bc_6 {
    unsigned char unknown_0_;
    unsigned char unknown_1_0_ : 4;
    unsigned char unknown_1_4_ : 2;
    unsigned char unknown_1_6_ : 2;
    char unknown_2_[2];
    struct Struct_ov017_021ca9bc_5 unknown_4_[1];
};

struct Struct_ov017_021ca9bc_7 {
    unsigned char unknown_0_0_ : 1;
    unsigned char unknown_0_1_ : 1;
    unsigned char unknown_0_2_ : 1;
    unsigned char unknown_0_3_ : 1;
    unsigned char unknown_0_4_ : 4;
};

struct Struct_ov017_021ca9bc_8 {
    bool unknown_0_0_ : 1;
    bool unknown_0_1_ : 1;
    bool unknown_0_2_ : 1;
    bool unknown_0_3_ : 1;
    bool unknown_0_4_ : 1;
    bool unknown_0_5_ : 1;
    bool unknown_0_6_ : 1;
};

struct Struct_ov017_021ca9bc {
    char unknown_0_[0xc];
    unsigned short unknown_c_;
    char unknown_e_[0x30 - 0xe];
    unsigned short unknown_30_;
    short unknown_32_;
    short unknown_34_;
    char unknown_36_[0x38 - 0x36];
    unsigned char unknown_38_;
    char unknown_39_;
    char unknown_3a_;
    struct Struct_ov017_021ca9bc_7 unknown_3b_;
    struct Struct_ov017_021ca9bc_8 unknown_3c_;
    unsigned char unknown_3d_;
    char unknown_3e_[0xa4 - 0x3e];
};

struct Struct_ov017_021ca9bc_2 {
    unsigned short fieldMonsterId_0_;
    unsigned short combatantIndex_2_;
    short latestPartyActorIndex_4_;
    short previousPartyActorIndex_6_;
    unsigned short agility_8_;
    unsigned short unknown_a_;
    unsigned char unknown_c_;
    struct Struct_ov017_021ca9bc_7 unknown_d_;
    unsigned char unknown_e_;
    struct Struct_ov017_021ca9bc_8 unknown_f_;
};

struct Struct_ov017_021ca9bc_3 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[3];
    struct Struct_ov017_021ca9bc_2 unknown_4_;
};

struct Struct_ov017_021ca9bc_4 {
    char unknown_0_[8];
    unsigned short unknown_8_;
    char unknown_a_[0x158 - 0xa];
    struct Struct_ov017_021ca9bc unknown_158_[8];
};

// USA: func_ov017_021ca9bc
extern "C" ARM void func_ov017_021ca9bc(struct Struct_ov017_021ca9bc_6* arg0) {
    GameState::GetInstance();
    unsigned char* var0 = *(unsigned char**)((char*)GetGameResources() + 0x3000 + Enum_ov017_021ca9bc_1816);
    struct Struct_ov017_021ca9bc_4* var1 = (struct Struct_ov017_021ca9bc_4*)func_ov017_021b8478(var0);
    void* var2 = func_0202ae24();

    for (int var3 = 0; var3 < arg0->unknown_1_4_; var3++) {
        struct Struct_ov017_021ca9bc_5* var4 = &arg0->unknown_4_[var3];
        struct Struct_ov017_021ca9bc_3 var5;
        for (int var6 = 0; var6 < var4->unknown_a_0_; var6++) {
            unsigned char var7 = var4->unknown_2_[var6];
            if (var7 >= 8) {
                continue;
            }
            struct Struct_ov017_021ca9bc* var8 = &var1->unknown_158_[var7];
            struct Struct_ov017_021ca9bc_2* var9 = &var5.unknown_4_;
            var5.unknown_0_ = 0x5f;
            var9->fieldMonsterId_0_ = var1->unknown_8_;
            var9->combatantIndex_2_ = (unsigned short)(var4->unknown_2_[var6] + 0xc0);
            var9->latestPartyActorIndex_4_ = var8->unknown_32_;
            var9->previousPartyActorIndex_6_ = var8->unknown_34_;
            var9->agility_8_ = var8->unknown_c_;
            var9->unknown_a_ = var8->unknown_30_;
            var9->unknown_c_ = var8->unknown_38_;
            var9->unknown_d_.unknown_0_0_ = var8->unknown_3b_.unknown_0_0_ & 0xff;
            var9->unknown_d_.unknown_0_1_ = var8->unknown_3b_.unknown_0_1_ & 0xff;
            var9->unknown_d_.unknown_0_2_ = var8->unknown_3b_.unknown_0_2_ & 0xff;
            var9->unknown_d_.unknown_0_3_ = var8->unknown_3b_.unknown_0_3_ & 0xff;
            var9->unknown_d_.unknown_0_4_ = var8->unknown_3b_.unknown_0_4_ & 0xff;
            var9->unknown_f_.unknown_0_0_ = var8->unknown_3c_.unknown_0_0_ != 0;
            var9->unknown_f_.unknown_0_1_ = var8->unknown_3c_.unknown_0_1_ != 0;
            var9->unknown_f_.unknown_0_2_ = var8->unknown_3c_.unknown_0_2_ != 0;
            var9->unknown_f_.unknown_0_3_ = var8->unknown_3c_.unknown_0_3_ != 0;
            var9->unknown_f_.unknown_0_4_ = var8->unknown_3c_.unknown_0_4_ != 0;
            var9->unknown_f_.unknown_0_5_ = var8->unknown_3c_.unknown_0_5_ != 0;
            var9->unknown_f_.unknown_0_6_ = var8->unknown_3c_.unknown_0_6_ != 0;
            var9->unknown_e_ = var8->unknown_3d_;
            QueueOutgoingPacket_0205e330(var2, &var5, 0);
        }
    }
}
