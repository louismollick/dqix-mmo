#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" GameObject* GetGameObjectByIndex_0200ff94(GameState*, int);

struct Struct_ov000_021710ac {
    char unknown_0_[0x8];
    unsigned short maxHP_8_;
    unsigned short maxMP_a_;
    unsigned short currHP_c_;
    unsigned short currMP_e_;
    char unknown_10_[0x24 - 0x10];
    unsigned char flags_24_;
    char unknown_25_[0x4c - 0x25];
    int memberIndex_4c_;
};

// USA: SetPartyMemberPanelMember_ov000_021710ac
extern "C" ARM void SetPartyMemberPanelMember_ov000_021710ac(struct Struct_ov000_021710ac* panel, int memberIndex, int isProtagonist) {
    panel->memberIndex_4c_ = memberIndex;
    panel->flags_24_ = isProtagonist ? (panel->flags_24_ | 0x2) : (panel->flags_24_ & ~0x2);
    int isPartyMemberIndex = (memberIndex >= 0) && (memberIndex <= 3);
    if (!isPartyMemberIndex) {
        return;
    }
    GameObject* member = GetGameObjectByIndex_0200ff94(GameState::GetInstance(), memberIndex);
    if (member == 0) {
        return;
    }
    panel->maxHP_8_ = member->baseStats_->primaryStats.maxHP;
    panel->maxMP_a_ = member->baseStats_->primaryStats.maxMP;
    panel->currHP_c_ = *(unsigned short*)(*(char**)((char*)member + 0x130) + 4);
    panel->currMP_e_ = *(unsigned short*)(*(char**)((char*)member + 0x130) + 6);
}
