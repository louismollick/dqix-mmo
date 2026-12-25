#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_ov000_0217c32c {
    unsigned int unknown_0_0_ : 7;
    unsigned int equipmentType_0_7_ : 4;
    unsigned int unknown_1_3_ : 21;
};

struct Struct_ov000_0217c32c_4 {
    struct Struct_ov000_0217c32c* pEquipData_0_;
};

struct Struct_ov000_0217c32c_5 {
    char unknown_0_[0x2b4];
    struct Struct_ov000_0217c32c_4 shieldItemData_2b4_;
#if defined(jpn)
    char unknown_2b8_[0x8b8 - 0x2b8];
#else
    char unknown1_2b8_[0x950 - 0x2b8];
#endif
    int vocation_950_;
};

struct PartyMember_02054000 {
#if defined(jpn)
    char unknown_0_[0x144];
#else
    char unknown1_0_[0x150];
#endif
    struct Struct_ov000_0217c32c_5* pPartyMemberData_150_;
};
extern "C" struct Struct_ov000_0217c32c_4* GetEquippedWeaponItemData_02054000(struct PartyMember_02054000* gameObject);

struct PartyMember_02052e14;
extern "C" short* GetEquippedItems_02052e14(struct PartyMember_02052e14* gameObject);
extern "C" void* func_02053c6c(unsigned char* arg0);

struct SkillTable_0200f3a4_8;
extern "C" void ClearSkillTable_0209a338(struct SkillTable_0200f3a4_8* table);
struct Struct_0209a348;
extern "C" void LoadSkillTable_0209a348(struct Struct_0209a348* table, void* entries);

struct Struct_0209a614_2 {
#if defined(jpn)
    unsigned short id_0_0_ : 12;
    unsigned short unknown_1_4_ : 4;
#else
    unsigned short id_0_0_ : 11;
    unsigned short unknown_1_3_ : 5;
#endif
    unsigned short actionId_2_;
    unsigned int skill_4_0_ : 5;
    unsigned int unknown_4_5_ : 27;
    int unknown_8_;
};
struct Struct_0209a614 {
    struct Struct_0209a614_2* pEntries_0_;
    int count_4_;
};
extern "C" struct Struct_0209a614_2* FindSkillEntryByActionId_0209a614(struct Struct_0209a614* table, int actionId);

struct Struct_ov000_0217c32c_2 {
    int unknown_0_;
    unsigned int id_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
};

struct Struct_ov000_0217c32c_3 {
    char unknown_0_[0x4c];
    int memberIndex_4c_;
#if defined(jpn)
    char unknown_50_[0xc8 - 0x50];
#else
    char unknown1_50_[0x88 - 0x50];
#endif
    unsigned char usableAbilityBits_88_[0x13];
    char unknown_9b_[0x1a4 - 0x9b];
    struct Struct_ov000_0217c32c_2* abilities_1a4_[0x93];
};

// USA: UpdatePanelUsableAbilities_ov000_0217c32c
extern "C" ARM void UpdatePanelUsableAbilities_ov000_0217c32c(struct Struct_ov000_0217c32c_3* panel) {
    struct PartyMember_02054000* partyMember = (struct PartyMember_02054000*)GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), panel->memberIndex_4c_);
    if (partyMember == NULL) {
        return;
    }
    struct Struct_ov000_0217c32c_4* weaponItemData = GetEquippedWeaponItemData_02054000(partyMember);
    struct Struct_ov000_0217c32c_4* shieldItemData = &partyMember->pPartyMemberData_150_->shieldItemData_2b4_;
    short* equippedItems = GetEquippedItems_02052e14((struct PartyMember_02052e14*)partyMember);
    if (equippedItems != NULL) {
        if (equippedItems[7] < 0) {
            weaponItemData = NULL;
        }
        if (equippedItems[8] < 0) {
            shieldItemData = NULL;
        }
    }
    if (func_02053c6c((unsigned char*)partyMember) == NULL) {
        return;
    }
    memset(panel->usableAbilityBits_88_, 0, sizeof(panel->usableAbilityBits_88_));
    struct Struct_0209a614 skillTable;
    struct Struct_0209a614_2 skillEntries[287];
    ClearSkillTable_0209a338((struct SkillTable_0200f3a4_8*)&skillTable);
    LoadSkillTable_0209a348((struct Struct_0209a348*)&skillTable, skillEntries);
    for (unsigned short i = 0; i < 0x93; i++) {
        struct Struct_ov000_0217c32c_2* ability = panel->abilities_1a4_[i];
        if (ability == NULL) {
            return;
        }
        struct Struct_0209a614_2* skillEntry = FindSkillEntryByActionId_0209a614(&skillTable, ability->id_4_0_);
        if (skillEntry == NULL) {
            continue;
        }
        int isUsable;
        if (partyMember->pPartyMemberData_150_->vocation_950_ == 0) {
            isUsable = 1;
        } else if (weaponItemData != NULL) {
            isUsable = weaponItemData->pEquipData_0_->equipmentType_0_7_ == skillEntry->skill_4_0_;
        } else {
            isUsable = skillEntry->skill_4_0_ == 0xe;
        }
        if (shieldItemData != NULL && shieldItemData->pEquipData_0_->equipmentType_0_7_ == skillEntry->skill_4_0_) {
            isUsable = 1;
        }
        if (skillEntry->skill_4_0_ > 0xe) {
            isUsable = 1;
        }
        if (skillEntry->id_0_0_ == 0x11e) {
            isUsable = 1;
        }
        if (isUsable) {
            panel->usableAbilityBits_88_[(unsigned char)(i >> 3)] |= 1 << (i & 7);
        }
    }
}
