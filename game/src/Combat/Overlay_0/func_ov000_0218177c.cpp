#include <globaldefs.h>

struct ActionActor_ov000_02160094 {
    char unknown_0_[0x20];
    short combatantIndex_20_;
};
struct BattleAction_ov000_0215440c_2;
extern "C" ActionActor_ov000_02160094* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2* action, int index);

struct ActionTarget_ov000_021600f8 {
    char unknown_0_[0xe];
    short unknown_e_;
};
struct BattleAction_ov000_0215440c;
extern "C" ActionTarget_ov000_021600f8* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c* action, int index);

extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" int CollectAllEnemyCombatantIndices_ov000_0215ec1c(void* battle, short* indices, int maxCount, int arg3);

static inline int inline_ov000_02156cc4_2(int arg0) {
    return arg0 >= 0 && arg0 <= 3;
}

static inline int inline_ov000_0218177c(int arg0) {
    return arg0 >= 0xc0 && arg0 <= 0xc7;
}

// USA: CollectActionSideCombatantIndices_ov000_0218177c
extern "C" ARM int CollectActionSideCombatantIndices_ov000_0218177c(void* battle, void* action, int isFromActor, int isSameSide, int* outIndices) {
    short indices[12];
    int combatantIndex;
    if (isFromActor) {
        ActionActor_ov000_02160094* actor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0);
        if (actor == 0) {
            return 0;
        }
        combatantIndex = actor->combatantIndex_20_;
    } else {
        ActionTarget_ov000_021600f8* target = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, 0);
        if (target == 0) {
            return 0;
        }
        combatantIndex = target->unknown_e_;
    }
    int count = 0;
    if (isSameSide) {
        if (inline_ov000_02156cc4_2(combatantIndex)) {
            count = CollectPartyCombatantIndices_ov000_0215e9fc(battle, indices, 12, 0);
        } else if (inline_ov000_0218177c(combatantIndex)) {
            count = CollectAllEnemyCombatantIndices_ov000_0215ec1c(battle, indices, 12, 0);
        }
    } else {
        if (inline_ov000_02156cc4_2(combatantIndex)) {
            count = CollectAllEnemyCombatantIndices_ov000_0215ec1c(battle, indices, 12, 0);
        } else if (inline_ov000_0218177c(combatantIndex)) {
            count = CollectPartyCombatantIndices_ov000_0215e9fc(battle, indices, 12, 0);
        }
    }
    for (int i = 0; i < count; i++) {
        outIndices[i] = indices[i];
    }
    return count;
}
