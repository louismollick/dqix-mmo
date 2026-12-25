#include <globaldefs.h>
#include "GameState/GameState.h"

struct Struct_ov000_02169b04;

struct BattleAction_ov000_0215440c {
    char unknown_0_[9];
    unsigned char targetCount_9_;
};

struct ActionTarget_ov000_021600f8 {
    char unknown_0_[0x18];
    unsigned char unknown_18_;
};

struct Struct_ov025_021e9b2c {
    char unknown_0_[8];
    void* pFirstMessage_8_;
};

struct Struct_ov025_021e9778_3 {
    struct Struct_ov000_02169b04* pBACTEntry_0_;
    char unknown_4_[0x1c4 - 0x4];
    unsigned int flags_1c4_;
    char unknown_1c8_[0x53c - 0x1c8];
    unsigned char isResultDisplayFinished_53c_;
    char unknown_53d_[0x5c8 - 0x53d];
    unsigned short sideMessageCombatantIndex_5c8_;
};

extern unsigned int data_ov025_021ef9a4;

extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" BattleAction_ov000_0215440c* GetCurrentBattleAction_ov000_02160f20(void* battleScene);
extern "C" void func_ov025_021df9b0(void* arg0);
struct BattleScene_ov000_02163a7c;
extern "C" void SetCombatantsOpaque_ov000_02163a7c(BattleScene_ov000_02163a7c*);
extern "C" void* func_ov000_02169b04(struct Struct_ov000_02169b04* arg0, int arg1);
extern "C" ActionTarget_ov000_021600f8* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c* action, int index);
extern "C" Struct_ov025_021e9b2c* GetTargetResult_ov000_0215fff4(void* target, int index, int listIndex);
extern "C" short GetLatestTargetCombatantIndex_ov000_0215ffa0(void* entry);
extern "C" void func_ov025_021eb6fc(Struct_ov025_021e9778_3* arg0, int arg1);
extern "C" void QueueActionOpeningMessage_ov025_021ea474(Struct_ov025_021e9778_3* bactResources);
extern "C" void func_ov025_021eb7fc(Struct_ov025_021e9778_3* arg0);
extern "C" void func_ov025_021e9d14(Struct_ov025_021e9778_3* arg0);
extern "C" void func_ov025_021ea958(Struct_ov025_021e9778_3* arg0, bool arg1, int arg2, int arg3);

// USA: UpdateBACTActionMessages_ov025_021e9b2c
extern "C" ARM void UpdateBACTActionMessages_ov025_021e9b2c(Struct_ov025_021e9778_3* bactResources) {
#if defined(jpn)
 enum { Enum_ov025_021e9b2c_23216 = 0x5ca0 };
#else
 enum { Enum_ov025_021e9b2c_23216 = 0x5ab0 };
#endif
    GameState::GetInstance();
    void* battleScene = GetBattleScene_ov000_02160130();
    BattleAction_ov000_0215440c* action = GetCurrentBattleAction_ov000_02160f20(battleScene);
    if (data_ov025_021ef9a4 & 8) {
        func_ov025_021eb6fc(bactResources, 0);
        QueueActionOpeningMessage_ov025_021ea474(bactResources);
        func_ov025_021eb7fc(bactResources);
        func_ov025_021df9b0((char*)battleScene + Enum_ov025_021e9b2c_23216);
        SetCombatantsOpaque_ov000_02163a7c((BattleScene_ov000_02163a7c*)battleScene);
    }
    if (bactResources->flags_1c4_ & 0x10) {
        bactResources->flags_1c4_ &= ~0x10;
        if (!(data_ov025_021ef9a4 & 0x20)) {
            data_ov025_021ef9a4 |= 0x20;
            if (!((bactResources->pBACTEntry_0_ != NULL && func_ov000_02169b04(bactResources->pBACTEntry_0_, 0x69) != NULL) ||
                  func_ov000_02169b04(bactResources->pBACTEntry_0_, 0x89) != NULL)) {
                func_ov025_021e9d14(bactResources);
            }
            int hasNoResultMessage = 1;
            for (int i = 0; i < action->targetCount_9_; i++) {
                ActionTarget_ov000_021600f8* target = GetActionTarget_ov000_021600f8(action, i);
                if (target == NULL) {
                    continue;
                }
                for (int j = 0; j < target->unknown_18_; j++) {
                    Struct_ov025_021e9b2c* result = GetTargetResult_ov000_0215fff4(target, j, 0);
                    if (result != NULL && result->pFirstMessage_8_ != NULL) {
                        hasNoResultMessage = 0;
                        break;
                    }
                }
            }
            if (hasNoResultMessage) {
                bool isPartyTarget = true;
                ActionTarget_ov000_021600f8* firstTarget = GetActionTarget_ov000_021600f8(action, 0);
                if (firstTarget != NULL) {
                    int targetIndex = GetLatestTargetCombatantIndex_ov000_0215ffa0(firstTarget);
                    isPartyTarget = (targetIndex >= 0 && targetIndex <= 3) ? 1 : 0;
                }
                func_ov025_021ea958(bactResources, isPartyTarget, 1, -1);
            } else {
                bactResources->isResultDisplayFinished_53c_ = 0;
            }
        }
    }
    if (bactResources->sideMessageCombatantIndex_5c8_ >= 0xff) {
        return;
    }
    if (bactResources->isResultDisplayFinished_53c_ == 0) {
        return;
    }
    func_ov025_021ea958(bactResources, (bactResources->sideMessageCombatantIndex_5c8_ <= 3) ? 1 : 0, 1, -1);
}
