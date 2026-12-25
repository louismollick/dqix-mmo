#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"

struct Struct_ov024_021e4910_3 {
    unsigned char unknown_0_[0x8e02];
    unsigned char resultCount_8e02_;
};
struct Struct_ov024_021e4910 {
    unsigned char unknown_0_[0xc];
    void* pTarget_c_;
    Struct_ov024_021e4910_3* pBattle_10_;
};
struct Struct_ov024_021e4910_2 {
    unsigned char unknown_0_[0x32];
    short stages_32_;
};
struct Struct_02087860;
struct Struct_02087954;
extern "C" int CanChangeDefenseBuff_02087860(Struct_02087860*, unsigned char);
extern "C" int func_02087954(Struct_02087954*, int);
extern "C" int ChangeDefenseBuff_020878b4(ModifiableCombatStats*, int);
extern "C" int ChangeAgilityBuff_020879a8(ModifiableCombatStats*, int);
void UpdateCombatantDefense(int, int);
void UpdateCombatantAgility(int, int);
extern "C" void* GetNextActionResult_ov000_0215e958(void*);
extern "C" int func_ov024_021e95d4(Struct_ov024_021e4910*, int, Struct_ov024_021e4910_2*, unsigned char, signed char, unsigned char, unsigned char);
extern "C" int func_ov024_021e96e4(Struct_ov024_021e4910*, int, Struct_ov024_021e4910_2*, unsigned char, signed char, unsigned char, unsigned char);
extern "C" void AddActionResultMessage_ov000_0215a88c(void*, void*, int);
extern "C" void SetActionResultFlag_ov000_02159eac(void*, void*, int);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void*, void*, GameObject*, int, int, int, int);
extern "C" void AppendTargetResult_ov000_0215ffc4(void*, void*, int);

// USA: ApplyDefenseAndAgilityBuffStatus_ov024_021e4910
extern "C" ARM unsigned long long ApplyDefenseAndAgilityBuffStatus_ov024_021e4910(Struct_ov024_021e4910* actionRunner, int attackerIndex, short targetIndex, Struct_ov024_021e4910_2* action) {
    GameObject* target = GetCombatantByID((int)actionRunner->pBattle_10_, targetIndex);
    if (!target) return 0;
    int stages = action->stages_32_;
    if (stages < -2) stages = -2;
    if (stages > 2) stages = 2;
    int isLowering = 0;
    if (stages < 0) isLowering = 1;
    int isDefenseChanged = 0;
    int buff = 0;
    void* result = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
    if (!result) return 0;
    if (CanChangeDefenseBuff_02087860((Struct_02087860*)target->currentStats_, isLowering)) {
        buff = ChangeDefenseBuff_020878b4(target->currentStats_, (signed char)stages);
        UpdateCombatantDefense((int)actionRunner->pBattle_10_, targetIndex);
        isDefenseChanged = 1;
    }
    if (isDefenseChanged) {
        int defenseMessageId = func_ov024_021e95d4(actionRunner, targetIndex, action, (unsigned char)isLowering, (signed char)buff, 1, 1);
        AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, defenseMessageId);
    }
    int isAgilityChanged = 0;
    if (func_02087954((Struct_02087954*)target->currentStats_, isLowering & 0xff)) {
        buff = ChangeAgilityBuff_020879a8(target->currentStats_, (signed char)stages);
        UpdateCombatantAgility((int)actionRunner->pBattle_10_, targetIndex);
        isAgilityChanged = 1;
    }
    if (isAgilityChanged) {
        int agilityMessageId = func_ov024_021e96e4(actionRunner, targetIndex, action, (unsigned char)isLowering, (signed char)buff, 1, 1);
        AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, agilityMessageId);
    }
    union { struct { int unknown_0_; int unknown_4_; }; unsigned long long unknown1_0_; } resultFlags;
    resultFlags.unknown_0_ = 0;
    resultFlags.unknown_4_ = 0;
    if (isDefenseChanged || isAgilityChanged) {
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x1e);
        SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, 0x1f);
        SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, result, target, 0, 0, 0, 0);
        AppendTargetResult_ov000_0215ffc4(actionRunner->pTarget_c_, result, 1);
        actionRunner->pBattle_10_->resultCount_8e02_++;
    }
    return resultFlags.unknown1_0_;
}
