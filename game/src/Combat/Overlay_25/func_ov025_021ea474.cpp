#include "Resource/ActionDataTables.h"
#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void* GetBattleScene_ov000_02160130();
extern "C" void* GetCurrentBattleAction_ov000_02160f20(void* battleScene);
struct BattleAction_ov000_0215440c_2;
extern "C" void* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2*, int);
struct BattleAction_ov000_0215440c;
extern "C" void* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c*, int);
extern "C" int QueueBattleMessage_ov025_021ed380(char* messageQueue, unsigned short messageId, short targetIndex, int messageKind, int result, short actorIndex, unsigned short waitTime);
extern "C" void func_ov025_021ed350(char* arg0, int arg1, unsigned short arg2);
extern "C" void* FindActionData_02079e2c(char*, int);

struct Struct_ov025_021ea474 {
    unsigned short actionId_0_;
    char unknown_2_[0x16];
    unsigned short messageId_18_;
    char unknown_1a_[8];
    unsigned short criticalMessageId_22_;
};

struct Struct_ov025_021ea474_2 {
    char unknown_0_[0xe];
    short combatantIndex_e_;
    char unknown_10_[0x10];
    unsigned short combatantIndex_20_;
};

struct Struct_ov025_021ea474_3 {
    char unknown_0_[0x138];
    char* pCurrentStats_138_;
};

struct Struct_ov025_021ea474_4 {
    char unknown_0_[0x18];
    unsigned int unknown_18_;
};

// USA: QueueActionOpeningMessage_ov025_021ea474
extern "C" ARM void QueueActionOpeningMessage_ov025_021ea474(char* bactResources) {
    if (*(int*)(bactResources + 0x1c4) & 1) return;
    void* gameState = GameState::GetInstance();
    Struct_ov025_021ea474* action = (Struct_ov025_021ea474*)GetCurrentBattleAction_ov000_02160f20(GetBattleScene_ov000_02160130());
    if (action != 0) {
        Struct_ov025_021ea474_2* actor = (Struct_ov025_021ea474_2*)GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0);
        int targetIndex = 0;
        Struct_ov025_021ea474_2* target = (Struct_ov025_021ea474_2*)GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, targetIndex);
        if (target != 0) targetIndex = target->combatantIndex_e_;
        if (action->actionId_0_ == 0x92 || action->actionId_0_ == 0x3a1) {
            Struct_ov025_021ea474_3* actorCombatant = (Struct_ov025_021ea474_3*)((GameState*)gameState)->GetCombatantByIndex(actor->combatantIndex_20_);
            if (actorCombatant != 0) targetIndex = *(short*)(actorCombatant->pCurrentStats_138_ + 0x2a);
        }
        QueueBattleMessage_ov025_021ed380(bactResources + 0x5e8, action->messageId_18_, targetIndex, 0, 0, -1, 0);
        if (action->messageId_18_ == 0xfa) {
            func_ov025_021ed350(bactResources + 0x5e8, (unsigned short)(*(unsigned char*)(bactResources + 0x738) - 1), 0x1130);
            QueueBattleMessage_ov025_021ed380(bactResources + 0x5e8, 0x1e0, targetIndex, 0, 0, -1, 100);
        }
        Struct_ov025_021ea474_4* actionData = (Struct_ov025_021ea474_4*)FindActionData_02079e2c((char*)GetActionTables_020797dc(), (short)action->actionId_0_);
        if ((actionData != 0 && ((actionData->unknown_18_ << 16) >> 28) == 2) || action->actionId_0_ == 0x5c || action->actionId_0_ == 0x67 ||
            action->actionId_0_ == 0xa0 || action->actionId_0_ == 0xbf) {
            QueueBattleMessage_ov025_021ed380(bactResources + 0x5e8, action->criticalMessageId_22_, targetIndex, 0, 0, -1, 0);
            action->criticalMessageId_22_ = 0;
        }
    }
    *(int*)(bactResources + 0x1c4) |= 1;
}
