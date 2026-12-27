#include <globaldefs.h>
#include "GameState/GameState.h"

struct PartyMember_02054000;
extern "C" void* GetEquippedWeaponItemData_02054000(struct PartyMember_02054000* gameObject);
extern "C" int CountListedEnemyGroups_ov000_0217538c(void* battleUI);

struct Struct_ov000_02184294_10 {
    int unknown_0_;
    int unknown_4_;
    void* pBattleUI_8_;
};
extern Struct_ov000_02184294_10 data_ov000_02184294;

// The same range codes as the spell and ability target tables.
extern "C" int PanelAttackRange(void* panel) {
    int index = *(int*)((char*)panel + 0x4c);
    auto* member = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), index);
    if (!member) return 0;
    auto* weapon = (char*)GetEquippedWeaponItemData_02054000((PartyMember_02054000*)member);
    if (!weapon || *(short*)(weapon + 0x18) <= 0) return 2;
    auto* data = *(unsigned char**)((char*)member + 0x150);
    return data[0x2f4] & 2 ? 3 : data[0x2f4] & 1 ? 4 : 2;
}

extern "C" int PanelAttackAuto(int range, int enemies, void* ui) {
    return range && (enemies == 1 || range == 3 ||
        (range == 4 && CountListedEnemyGroups_ov000_0217538c(ui) == 1));
}

// USA: func_ov000_0217c2a0
extern "C" ARM int func_ov000_0217c2a0(void* panel) {
    return PanelAttackAuto(PanelAttackRange(panel), data_ov000_02184294.unknown_0_, data_ov000_02184294.pBattleUI_8_);
}
