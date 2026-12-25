#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_0202ae24 func_0202a9dc
#endif

extern "C" void* func_ov017_021b8478(void* arg0);
extern "C" void* func_0202ae24(void);
extern "C" void QueueOutgoingPacket_0205e330(void* packetQueue, void* packet, int flags);

struct Struct_ov017_021ca534_4 {
    unsigned char unknown_0_[4];
    unsigned short unknown_4_;
    unsigned short unknown_6_;
    unsigned short unknown_8_;
    unsigned short unknown_a_;
    unsigned char unknown_c_[0x22 - 0xc];
    unsigned short unknown_22_0_ : 2;
    unsigned short unknown_22_2_ : 4;
    unsigned short unknown_22_6_ : 3;
    unsigned short unknown_23_1_ : 3;
    unsigned short unknown_23_4_ : 2;
    unsigned short unknown_23_6_ : 2;
    unsigned char unknown_24_;
    unsigned char unknown_25_;
    unsigned char unknown_26_[0xa4 - 0x26];
};

struct Struct_ov017_021ca534_5 {
    unsigned char unknown_0_[8];
    unsigned short unknown_8_;
    unsigned char unknown_a_[0x158 - 0xa];
    Struct_ov017_021ca534_4 unknown_158_[8];
};

struct Struct_ov017_021ca534_6 {
    unsigned char unknown_0_[2];
    unsigned char unknown_2_[8];
    unsigned char unknown_a_0_ : 4;
    unsigned char unknown_a_4_ : 4;
    unsigned char unknown_b_[0x18 - 0xb];
};

struct Struct_ov017_021ca534 {
    unsigned char unknown_0_;
    unsigned char unknown_1_0_ : 4;
    unsigned char unknown_1_4_ : 2;
    unsigned char unknown_1_6_ : 2;
    unsigned char unknown_2_[2];
    Struct_ov017_021ca534_6 unknown_4_[4];
};

struct Struct_ov017_021ca534_2 {
    unsigned short fieldMonsterId_0_;
    unsigned short combatantIndex_2_;
    unsigned short poisonType_4_0_ : 2;
    unsigned short inactiveCause_4_2_ : 4;
    unsigned short dazzleType_4_6_ : 3;
    unsigned short fourceType_5_1_ : 3;
    unsigned short unknown_5_4_ : 2;
    unsigned short unknown_5_6_ : 2;
    unsigned char tensionStage_6_;
    unsigned char nameSuffixIndex_7_;
    unsigned short maxHP_8_;
    unsigned short maxMP_a_;
    unsigned short attack_c_;
    unsigned short defense_e_;
};

struct Struct_ov017_021ca534_3 {
    unsigned char unknown_0_;
    unsigned char unknown_1_[3];
    Struct_ov017_021ca534_2 unknown_4_;
};

// USA: func_ov017_021ca534
extern "C" ARM void func_ov017_021ca534(Struct_ov017_021ca534* arg0) {
#if defined(jpn)
 enum { Enum_ov017_021ca534_1816 = 0x508 };
#else
 enum { Enum_ov017_021ca534_1816 = 0x718 };
#endif
    GameState::GetInstance();
    unsigned char* var0 = (unsigned char*)GetGameResources();
    void* var1 = *(void**)(var0 + 0x3000 + Enum_ov017_021ca534_1816);
    Struct_ov017_021ca534_5* var2 = (Struct_ov017_021ca534_5*)func_ov017_021b8478(var1);
    void* var3 = func_0202ae24();

    for (int var4 = 0; var4 < arg0->unknown_1_4_; var4++) {
        Struct_ov017_021ca534_6* var5 = &arg0->unknown_4_[var4];
        Struct_ov017_021ca534_3 var6;
        for (int var7 = 0; var7 < var5->unknown_a_0_; var7++) {
            unsigned char var8 = var5->unknown_2_[var7];
            if (var8 >= 8) continue;
            Struct_ov017_021ca534_4* var9 = &var2->unknown_158_[var8];
            Struct_ov017_021ca534_2* var10 = &var6.unknown_4_;

            var6.unknown_0_ = 0x5d;
            var10->fieldMonsterId_0_ = var2->unknown_8_;
            var10->combatantIndex_2_ = var5->unknown_2_[var7] + 0xc0;
            var10->poisonType_4_0_ = (unsigned char)var9->unknown_22_0_;
            var10->inactiveCause_4_2_ = (unsigned char)var9->unknown_22_2_;
            var10->dazzleType_4_6_ = (unsigned char)var9->unknown_22_6_;
            var10->fourceType_5_1_ = (unsigned char)var9->unknown_23_1_;
            var10->unknown_5_4_ = (unsigned char)var9->unknown_23_4_;
            var10->tensionStage_6_ = var9->unknown_24_;
            var10->nameSuffixIndex_7_ = var9->unknown_25_;
            var10->maxHP_8_ = var9->unknown_4_;
            var10->maxMP_a_ = var9->unknown_6_;
            var10->attack_c_ = var9->unknown_8_;
            var10->defense_e_ = var9->unknown_a_;
            QueueOutgoingPacket_0205e330(var3, &var6, 0);
        }
    }
}
