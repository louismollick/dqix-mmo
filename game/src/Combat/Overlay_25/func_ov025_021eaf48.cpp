#include <globaldefs.h>

struct ActionActor_ov000_02160094 {
    char unknown_0_[0x1c];
    short drainedCombatantIndex_1c_;
    char unknown_1e_[2];
    unsigned short combatantIndex_20_;
};
struct BattleAction_ov000_0215440c_2;

struct Struct_ov025_021eaf48 {
    unsigned short messageId_0_;
    char unknown_2_[2];
    struct Struct_ov025_021eaf48* pNext_4_;
};

struct Struct_ov025_021eaf48_2 {
    char unknown_0_[8];
    struct Struct_ov025_021eaf48* pFirstMessage_8_;
    short amount_c_;
};

extern "C" void* GetBattleScene_ov000_02160130(void);
extern "C" void* GetCurrentBattleAction_ov000_02160f20(void* battleScene);
extern "C" struct ActionActor_ov000_02160094* GetActionActor_ov000_02160094(struct BattleAction_ov000_0215440c_2* action, int index);
extern "C" int QueueBattleMessage_ov025_021ed380(char* messageQueue, int messageId, int targetIndex, int messageKind, int result, short actorIndex, unsigned short waitTime);
extern "C" void func_ov025_021ed5f0(char* arg0, int arg1, int arg2, int arg3);

// USA: QueueResultMessages_ov025_021eaf48
extern "C" ARM void QueueResultMessages_ov025_021eaf48(char* bactResources, int entryIndex, int listOrder, struct Struct_ov025_021eaf48_2* result) {
    struct ActionActor_ov000_02160094* actor = GetActionActor_ov000_02160094((struct BattleAction_ov000_0215440c_2*)GetCurrentBattleAction_ov000_02160f20(GetBattleScene_ov000_02160130()), entryIndex);
    if (actor == 0) {
        return;
    }
    int actorIndex = actor->combatantIndex_20_;
    if (result == 0) {
        return;
    }
    short targetIndex = actorIndex;
    if (listOrder == 3) {
        targetIndex = actor->drainedCombatantIndex_1c_;
    }
    struct Struct_ov025_021eaf48* message = result->pFirstMessage_8_;
    while (message != 0) {
        int serial = QueueBattleMessage_ov025_021ed380(bactResources + 0x1e8 + 0x400, message->messageId_0_, targetIndex, 3, (int)result, actorIndex, 0);
        if (message->messageId_0_ == 0x172) {
            func_ov025_021ed5f0(bactResources + 0x1e8 + 0x400, result->amount_c_, 4, serial);
        }
        message = message->pNext_4_;
    }
}
