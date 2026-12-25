#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov017_021ca6dc_14104 = 0x3508 };
#else
enum { Enum_ov017_021ca6dc_14104 = 0x3718 };
#endif
#include "GameState/GameState.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

extern "C" void* func_ov017_021b8478(void* arg0);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);

struct Struct_ov017_021ca6dc {
    unsigned short unknown_0_0_ : 2;
    unsigned short unknown_0_2_ : 4;
    unsigned short unknown_0_6_ : 3;
    unsigned short unknown_1_1_ : 3;
    unsigned short unknown_1_4_ : 2;
    unsigned short unknown_1_6_ : 2;
};

struct Struct_ov017_021ca6dc_2 {
    char unknown_0_[4];
    unsigned short unknown_4_;
    unsigned short unknown_6_;
    unsigned short unknown_8_;
    unsigned short unknown_a_;
    char unknown_c_[0x22 - 0xc];
    struct Struct_ov017_021ca6dc unknown_22_;
    unsigned char unknown_24_;
    unsigned char unknown_25_;
};

struct ModifiableCombatStats_020886dc_2;
extern "C" void SetFourceType_02088818(struct ModifiableCombatStats_020886dc_2* stats, unsigned short fourceType);

struct Struct_ov017_021ca6dc_3 {
    char unknown_0_[4];
    unsigned short fieldMonsterId_4_;
    unsigned short combatantIndex_6_;
    struct Struct_ov017_021ca6dc unknown_8_;
    unsigned char tensionStage_a_;
    unsigned char nameSuffixIndex_b_;
    unsigned short maxHP_c_;
    unsigned short maxMP_e_;
    unsigned short attack_10_;
    unsigned short defense_12_;
};

// USA: func_ov017_021ca6dc
extern "C" ARM void func_ov017_021ca6dc(void* arg0, struct Struct_ov017_021ca6dc_3* arg1, GameState* arg2, char* arg3) {
    void* var0 = func_ov017_021b8478(*(void**)(arg3 + Enum_ov017_021ca6dc_14104));
    if (!var0) {
        return;
    }
    int var1 = GetProtagonistObjectIndex_020100a8(arg2);
    if (*(signed char*)((char*)var0 + 0x2a) == var1) {
        return;
    }
    if (*(unsigned short*)((char*)var0 + 0x8) != arg1->fieldMonsterId_4_) {
        return;
    }
    int var2 = arg1->combatantIndex_6_ - 0xc0;
    if (var2 < 0) {
        return;
    }
    if (var2 >= 8) {
        return;
    }
    struct Struct_ov017_021ca6dc_2* var3 = (struct Struct_ov017_021ca6dc_2*)((char*)var0 + 0x158 + var2 * 0xa4);
    unsigned char var4 = arg1->unknown_8_.unknown_0_0_;
    var3->unknown_22_.unknown_0_0_ = var4;
    unsigned char var5 = arg1->unknown_8_.unknown_0_2_;
    var3->unknown_22_.unknown_0_2_ = var5;
    unsigned char var6 = arg1->unknown_8_.unknown_0_6_;
    var3->unknown_22_.unknown_0_6_ = var6;
    unsigned char var7 = arg1->unknown_8_.unknown_1_1_;
    SetFourceType_02088818((struct ModifiableCombatStats_020886dc_2*)var3, var7);
    unsigned char var8 = arg1->unknown_8_.unknown_1_4_;
    var3->unknown_22_.unknown_1_4_ = var8;
    var3->unknown_24_ = arg1->tensionStage_a_;
    var3->unknown_25_ = arg1->nameSuffixIndex_b_;
    var3->unknown_4_ = arg1->maxHP_c_;
    var3->unknown_6_ = arg1->maxMP_e_;
    var3->unknown_8_ = arg1->attack_10_;
    var3->unknown_a_ = arg1->defense_12_;
}
