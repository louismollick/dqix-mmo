#include <globaldefs.h>

extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void AppendTargetResult_ov000_0215ffc4(void* target, void* result, int listIndex);
extern "C" void SetActionResultFlag_ov000_02159eac(void* battle, void* flags, int flagIndex);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, unsigned long long flags, int isCriticalHit);

struct Struct_ov024_021ddc80_5 { char unknown_0_[0xc]; void* pTarget_c_; void* pBattle_10_; };

// USA: AddTensionLostResult_ov024_021e8cfc
extern "C" ARM void* AddTensionLostResult_ov024_021e8cfc(struct Struct_ov024_021ddc80_5* actionRunner, void* combatant, int flagIndex, int addRemovedMessage) {
    void* result = GetNextActionResult_ov000_0215e958(actionRunner->pBattle_10_);
    if (!result) return 0;
    if (addRemovedMessage) {
        AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, 0xf1);
    }
    AddActionResultMessage_ov000_0215a88c(actionRunner->pBattle_10_, result, 0x25c);
    AppendTargetResult_ov000_0215ffc4(actionRunner->pTarget_c_, result, 1);
    ((unsigned char*)actionRunner->pBattle_10_)[0x8e02] = ((unsigned char*)actionRunner->pBattle_10_)[0x8e02] + 1;
    union { struct { int unknown_0_; int unknown_4_; }; unsigned long long unknown1_0_; } resultFlags;
    resultFlags.unknown_0_ = 0;
    resultFlags.unknown_4_ = 0;
    SetActionResultFlag_ov000_02159eac(actionRunner->pBattle_10_, &resultFlags, (unsigned char)flagIndex);
    SetActionResultFromCombatant_ov000_0215cd44(actionRunner->pBattle_10_, result, combatant, 0, resultFlags.unknown1_0_, 0);
    return result;
}
