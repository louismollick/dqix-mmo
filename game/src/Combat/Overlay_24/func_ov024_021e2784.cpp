#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct ActionResult_ov000_021584e8;
struct Struct_ov024_021e2784_4 { int lowBits_0_; int highBits_4_; };

struct Struct_ov024_021da670_7;
extern "C" int IsParalysed_ov024_021da9b0(struct Struct_ov024_021da670_7* combatant);
extern "C" void ClearParalysis_020882dc(void* stats);
struct Struct_020885b4;
extern "C" int IsPoisoned_020885b4(struct Struct_020885b4* stats);
struct Struct_02088514;
extern "C" int IsEnvenomated_02088514(struct Struct_02088514* stats);
struct Struct_02088644;
extern "C" void ClearPoison_02088644(struct Struct_02088644* stats);
extern "C" short HealCombatant_ov000_0215a16c(void* battle, int combatantIndex, int amount, short* healedAmount);
extern "C" struct ActionResult_ov000_021584e8* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, struct Struct_ov024_021e2784_4* flags, int flagIndex);
extern "C" void SetActionResult_ov000_0215ccbc(
    int battle, struct ActionResult_ov000_021584e8* result, GameObject* combatant, short amount, short currHP, short currMP,
    struct Struct_ov024_021e2784_4 flags, unsigned char isCriticalHit);

struct Struct_ov024_021e2784 { char unknown_0_[0x1c]; unsigned char unknown_1c_0_ : 7; unsigned char unknown_1c_7_ : 1; };
struct Struct_ov024_021e2784_2 {
    char unknown_0_[0xc];
    struct Struct_ov024_021e2784* unknown_c_;
    void* unknown_10_;
    int unknown_14_;
};
struct Struct_ov024_021e2784_3 { unsigned char unknown_0_0_ : 1; unsigned char unknown_0_1_ : 7; };

static inline unsigned short inline_ov024_021dc700(GameObject* arg0) { return arg0->currentStats_->primaryStats.maxHP; }

// USA: func_ov024_021e2784
extern "C" ARM struct ActionResult_ov000_021584e8* func_ov024_021e2784(struct Struct_ov024_021e2784_2* arg0, int arg1, int arg2, int arg3, int arg4) {
    GameObject* var0 = GetCombatantByID((int)arg0->unknown_10_, arg2);
    if (!var0) return 0;
    struct ActionResult_ov000_021584e8* var1 = GetNextActionResult_ov000_0215e958(arg0->unknown_10_);
    if (!var1) return 0;
    struct Struct_ov024_021e2784_4 var2;
    var2.lowBits_0_ = 0;
    var2.highBits_4_ = 0;
    short var3 = var0->currentStats_->primaryStats.currHP;
    short var4 = 0;
    unsigned short var5 = inline_ov024_021dc700(var0);
    if (var0->currentStats_->primaryStats.currHP < var5) {
        var3 = HealCombatant_ov000_0215a16c(arg0->unknown_10_, arg2, arg4, &var4);
        SetActionResultFlag_ov000_02159eac(arg0->unknown_10_, &var2, 0x25);
        AddActionResultMessage_ov000_0215a88c(arg0->unknown_10_, var1, 0x16);
        arg0->unknown_14_++;
    }
    if (IsParalysed_ov024_021da9b0((struct Struct_ov024_021da670_7*)var0)) {
        ClearParalysis_020882dc(var0->currentStats_);
        ((struct Struct_ov024_021e2784_3*)((char*)var0->currentStats_ + 0x3b))->unknown_0_0_ = 1;
        SetActionResultFlag_ov000_02159eac(arg0->unknown_10_, &var2, 0x1a);
        AddActionResultMessage_ov000_0215a88c(arg0->unknown_10_, var1, 0x1f9);
        arg0->unknown_14_++;
    }
    if (IsPoisoned_020885b4((struct Struct_020885b4*)var0->currentStats_) || IsEnvenomated_02088514((struct Struct_02088514*)var0->currentStats_)) {
        ClearPoison_02088644((struct Struct_02088644*)var0->currentStats_);
        SetActionResultFlag_ov000_02159eac(arg0->unknown_10_, &var2, 0x11);
        AddActionResultMessage_ov000_0215a88c(arg0->unknown_10_, var1, 0x54);
        arg0->unknown_14_++;
    }
    unsigned short var6 = var0->currentStats_->primaryStats.currMP;
    unsigned char var7;
    if (arg0->unknown_c_->unknown_1c_7_) var7 = 1; else var7 = 0;
    SetActionResult_ov000_0215ccbc((int)arg0->unknown_10_, var1, var0, -var4,
        var3, var6, var2, var7);
    return var1;
}
