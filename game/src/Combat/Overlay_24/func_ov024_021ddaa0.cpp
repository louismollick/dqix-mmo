#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

struct Struct_02087e18;
struct Struct_02087e6c;

extern "C" int func_02087e18(Struct_02087e18*, unsigned char);
extern "C" int ChangeBreathResistanceBuff_02087e6c(struct Struct_02087e6c* stats, int stages);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void ClearMessageOfAvoidedEffect_ov024_021e8bf0(void* actionRunner, void* target, unsigned short* messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021ddaa0_2 {
    unsigned int firstMessageId_0_0_ : 10;
    unsigned int secondMessageId_1_2_ : 10;
    unsigned int thirdMessageId_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};

struct Struct_ov024_021ddaa0_3 {
    unsigned char unknown_0_0_ : 7;
    unsigned char unknown_0_7_ : 1;
};

struct Struct_ov024_021ddaa0_4 {
    char unknown_0_[0xc];
    void* unknown_c_;
    void* unknown_10_;
};

struct Struct_ov024_021ddaa0 {
    char unknown_0_[0x20];
    struct Struct_ov024_021ddaa0_2 messageIds_20_;
    struct Struct_ov024_021ddaa0_2 resultMessageIds_24_;
    char unknown_28_[0x30 - 0x28];
    short stages_30_;
};

// USA: ApplyBreathResistanceBuffEffect_ov024_021ddaa0
extern "C" ARM void* ApplyBreathResistanceBuffEffect_ov024_021ddaa0(struct Struct_ov024_021ddaa0_4* arg0, int arg1, int arg2, struct Struct_ov024_021ddaa0* arg3, int arg4, int arg5, unsigned char arg6) {
    GameObject* var0 = GetCombatantByID((int)arg0->unknown_10_, arg2);
    if (!var0) return 0;
    int var1 = 0;
    int var2 = 0;
    if (arg6) {
        int var3 = arg3->stages_30_;
        if (var3 < -2) var3 = -2;
        if (var3 > 2) var3 = 2;
        int var4 = 0;
        if (var3 < 0) var4 = 1;
        if (func_02087e18((struct Struct_02087e18*)var0->currentStats_, var4)) {
            var2 = ChangeBreathResistanceBuff_02087e6c((struct Struct_02087e6c*)var0->currentStats_, (signed char)var3);
            var1 = 1;
        }
    }
    unsigned short var5 = 0;
    if (var1) {
        if (arg3->stages_30_ > 0) {
            switch (var2) {
                case 2: var5 = 0x1b0; break;
                case 0: var5 = 0x1af; break;
                default: var5 = 0x1b1; break;
            }
        } else {
            switch (var2) {
                case 0: var5 = 0x1af; break;
                default: var5 = 0x1ae; break;
            }
        }
    } else {
        var5 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->resultMessageIds_24_.secondMessageId_1_2_, arg3->resultMessageIds_24_.thirdMessageId_2_4_);
    }
    int var6 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->messageIds_20_.thirdMessageId_2_4_, arg3->resultMessageIds_24_.firstMessageId_0_0_);
    void* var7 = GetNextActionResult_ov000_0215e958(arg0->unknown_10_);
    if (!var7) return 0;
    if (var6) {
        AddActionResultMessage_ov000_0215a88c(arg0->unknown_10_, var7, var6);
    }
    ClearMessageOfAvoidedEffect_ov024_021e8bf0(arg0, arg0->unknown_c_, &var5);
    AddActionResultMessage_ov000_0215a88c(arg0->unknown_10_, var7, var5);
    struct Struct_ov024_021ddaa0_3* var8 = (struct Struct_ov024_021ddaa0_3*)((char*)arg0->unknown_c_ + 0x1c);
    SetActionResultFromCombatant_ov000_0215cd44(arg0->unknown_10_, var7, var0, 0, 0, 0, var8->unknown_0_7_ != 0);
    return var7;
}
