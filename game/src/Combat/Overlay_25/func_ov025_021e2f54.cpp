#include "Resource/ActionDataTables.h"
#include <globaldefs.h>

struct Struct_ov025_021e2f54_3 {
    char unknown_0_[0x1c4];
    unsigned int flags_1c4_;
    char unknown_1c8_[0x22c - 0x1c8];
    char resultDisplays_22c_[4];
};

struct Struct_ov025_021ef988_5 {
#if defined(jpn)
    char unknown_0_[4];
#else
    char unknown1_0_[0xc];
#endif
    struct Struct_ov025_021e2f54_3* pBACTState_c_;
};

struct Struct_ov025_021e2f54 {
    char unknown_0_[0x14];
    unsigned int : 28;
    unsigned int targetScope_17_4_ : 4;
};

struct Struct_ov025_021e2f54_2 {
    char unknown_0_[0x26];
    unsigned short displayFlags_26_;
};

struct BattleAction_ov000_0215440c;

extern struct Struct_ov025_021ef988_5 data_ov025_021ef988;

extern "C" struct Struct_ov025_021e2f54* FindActionData_02079e2c(char* actionTables, int actionId);
extern "C" void* GetActionTarget_ov000_021600f8(struct BattleAction_ov000_0215440c* action, int index);
extern "C" short GetLatestTargetCombatantIndex_ov000_0215ffa0(void* entry);
extern "C" void func_ov025_021ecc54(void* arg0, struct Struct_ov025_021e2f54_2* arg1);
extern "C" int GetUnwinnableBattleKind_ov000_0215fc60(char* battle);

static inline int inline_ov025_021e2f54(void* arg0) {
    return GetLatestTargetCombatantIndex_ov000_0215ffa0(arg0) >= 0xc0 && GetLatestTargetCombatantIndex_ov000_0215ffa0(arg0) <= 0xc7;
}

// USA: QueueResultDisplays_ov025_021e2f54
extern "C" ARM void QueueResultDisplays_ov025_021e2f54(struct Struct_ov025_021e2f54_2* settings, short* action, char* battle) {
    struct Struct_ov025_021e2f54_3* state = data_ov025_021ef988.pBACTState_c_;
    struct Struct_ov025_021e2f54* actionData = FindActionData_02079e2c((char*)GetActionTables_020797dc(), *action);
    void* target = GetActionTarget_ov000_021600f8((struct BattleAction_ov000_0215440c*)action, 0);
    if (actionData != 0 && target != 0) {
        if (inline_ov025_021e2f54(target) && actionData->targetScope_17_4_ == 4) {
            settings->displayFlags_26_ |= 8;
            func_ov025_021ecc54(state->resultDisplays_22c_, settings);
            settings->displayFlags_26_ = 7;
            func_ov025_021ecc54(state->resultDisplays_22c_, settings);
        } else {
            func_ov025_021ecc54(state->resultDisplays_22c_, settings);
        }
    } else {
        func_ov025_021ecc54(state->resultDisplays_22c_, settings);
    }
    if (GetUnwinnableBattleKind_ov000_0215fc60(battle) != 0) {
        data_ov025_021ef988.pBACTState_c_->flags_1c4_ |= 0x10;
    }
}
