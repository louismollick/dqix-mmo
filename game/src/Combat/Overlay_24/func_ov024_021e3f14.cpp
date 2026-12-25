#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct ActionResult_ov000_021584e8;
struct Struct_ov024_021e3f14_3 { int lowBits_0_; int highBits_4_; };

struct Struct_ov024_021e04e0;
struct Struct_ov024_021da670_6;
struct Struct_ov024_021dd028_5;
extern "C" int func_ov024_021e05e4(struct Struct_ov024_021e04e0* arg0);
extern "C" int HasTension_ov024_021da998(struct Struct_ov024_021da670_6* combatant);
extern "C" int HasSuperHighTension_ov024_021dd260(struct Struct_ov024_021dd028_5* combatant);
extern "C" void SetEnemyRageSubsided_020488cc(unsigned char* enemy, int hasRageSubsided);
extern "C" void ClearRage_02088e64(unsigned char* stats);
extern "C" void LowerTensionStage_02087704(void* stats);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void AppendTargetResult_ov000_0215ffc4(void* target, void* result, int listIndex);
extern "C" struct ActionResult_ov000_021584e8* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, struct Struct_ov024_021e3f14_3* flags, int flagIndex);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, struct ActionResult_ov000_021584e8* result, GameObject* combatant, int amount,
    struct Struct_ov024_021e3f14_3 flags, int isCriticalHit);

struct Struct_ov024_021e3f14 { char unknown_0_[0x24]; unsigned char unknown_24_; };
struct Struct_ov024_021e3f14_2 {
    char unknown_0_[0xc];
    void* unknown_c_;
    void* unknown_10_;
};

static inline int inline_ov024_021ddf5c(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

// USA: func_ov024_021e3f14
extern "C" ARM unsigned long long func_ov024_021e3f14(struct Struct_ov024_021e3f14_2* arg0, int arg1, int arg2, int arg3, int arg4) {
    if (arg4 <= 0) return 0;
    GameObject* var0 = GetCombatantByID((int)arg0->unknown_10_, arg2);
    if (!var0) return 0;
    struct ActionResult_ov000_021584e8* var1 = GetNextActionResult_ov000_0215e958(arg0->unknown_10_);
    if (!var1) return 0;
    int var2 = 0;
    if (func_ov024_021e05e4((struct Struct_ov024_021e04e0*)var0)) {
        if (!inline_ov024_021ddf5c(arg2)) SetEnemyRageSubsided_020488cc((unsigned char*)var0, 1);
        ClearRage_02088e64((unsigned char*)var0->currentStats_);
        AddActionResultMessage_ov000_0215a88c(arg0->unknown_10_, var1, 0x164);
        var2 = 1;
    }
    struct Struct_ov024_021e3f14_3 var3;
    var3.lowBits_0_ = 0;
    var3.highBits_4_ = 0;
    if (HasTension_ov024_021da998((struct Struct_ov024_021da670_6*)var0) || HasSuperHighTension_ov024_021dd260((struct Struct_ov024_021dd028_5*)var0)) {
        LowerTensionStage_02087704(var0->currentStats_);
        int var4 = 0;
        unsigned char var5 = ((struct Struct_ov024_021e3f14*)var0->currentStats_)->unknown_24_;
        switch (var5) {
        case 0: var4 = 0x17f; break;
        case 1: var4 = 0x180; break;
        case 2: var4 = 0x181; break;
        case 3: var4 = 0x259; break;
        }
        if (var5 == 3) SetActionResultFlag_ov000_02159eac(arg0->unknown_10_, &var3, 8);
        AddActionResultMessage_ov000_0215a88c(arg0->unknown_10_, var1, var4);
        var2 = 1;
    }
    if (var2) {
        SetActionResultFromCombatant_ov000_0215cd44(arg0->unknown_10_, var1, var0, 0, var3, 0);
        AppendTargetResult_ov000_0215ffc4(arg0->unknown_c_, var1, 1);
        ((unsigned char*)arg0->unknown_10_)[0x8e02]++;
    }
    return 0;
}
