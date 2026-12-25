#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct ItemTable_0201099c_10;
struct EquipmentBag_0207c484;
struct PartyMember_02052e14;
struct Struct_02052e2c;
struct Struct_020a06ec;
struct Struct_020a0258;

struct Struct_ov003_0215582c_8 {
    char unknown_0_[8];
    unsigned int category_8_0_ : 4;
    unsigned int unknown_8_4_ : 28;
    char unknown_c_[0x18 - 0xc];
    short itemId_18_;
    char unknown_1a_[0x20 - 0x1a];
};

struct Struct_ov003_0215582c_9 {
    unsigned int unknown_0_;
    unsigned int : 27;
    unsigned int isEquippableByMale_7_3_ : 1;
    unsigned int isEquippableByFemale_7_4_ : 1;
    unsigned int isGenderLockedWithAward_7_5_ : 1;
    unsigned int : 2;
};

struct Struct_ov003_0215582c_10 {
    struct Struct_ov003_0215582c_9* pEquipData_0_;
};

struct Struct_ov003_0215582c_11 {
    int unknown_0_[10];
    short itemId_28_;
    short unknown_2a_;
};

struct Struct_ov003_0215582c_12 {
    char unknown_0_[0x194];
    struct Struct_ov003_0215582c_8 equipment_194_[1];
    char unknown_1b4_[0x49c - 0x1b4];
    unsigned char gender_49c_0_ : 1;
    unsigned char : 7;
#if defined(jpn)
    char unknown_49d_[0x8b8 - 0x49d];
#else
    char unknown1_49d_[0x950 - 0x49d];
#endif
    int vocation_950_;
};

struct Struct_ov003_0215582c {
    char unknown_0_[0x2f4];
    struct Struct_ov003_0215582c_11 battleParams_2f4_[8];
    char unknown_454_[0x4a4 - 0x454];
    short vocationEquipment_4a4_[12][8];
};

struct Struct_ov003_0215582c_2 {
    char unknown_0_[4];
    unsigned short currHP_4_;
    unsigned short currMP_6_;
};

struct Struct_ov003_0215582c_3 {
    char unknown_0_[0x30];
    unsigned short maxHP_30_;
    unsigned short maxMP_32_;
};

struct Struct_ov003_0215582c_4 {
    char unknown_0_[4];
    short memberIndex_4_;
    char unknown_6_[0x130 - 6];
    struct Struct_ov003_0215582c_2* pStatus_130_;
    struct Struct_ov003_0215582c_3* pBaseStats_134_;
#if defined(jpn)
    char unknown_138_[0x144 - 0x138];
#else
    char unknown1_138_[0x150 - 0x138];
#endif
    struct Struct_ov003_0215582c_12* pPartyMemberData_150_;
};

struct Struct_ov003_0215582c_5 {
    char unknown_0_[0x90];
    char levelEntries_90_[0xcc - 0x90];
#if defined(jpn)
    char unknown_cc_[0x174 - 0xcc];
#else
    char unknown_cc_[0x178 - 0xcc];
#endif
    char itemTable_178_[0x1f7 - 0x178];
    signed char memberIndex_1f7_;
    char unknown_1f8_[0x1fc - 0x1f8];
    int menuFlags_1fc_;
    char unknown_200_[0x330 - 0x200];
    float hpRatio_330_;
    float mpRatio_334_;
};

struct Struct_ov003_0215582c_6 {
    int unknown_0_;
    int : 19;
    int titleId_6_3_ : 11;
    int : 2;
};

struct Struct_ov003_0215582c_7 {
    char unknown_0_[0x1d4];
    char equipmentBag_1d4_[1];
};

extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" struct Struct_ov003_0215582c* func_02053c6c(unsigned char* arg0);
extern "C" int GetVocationItemIds_ov003_02155e14(int itemIdTable, int vocation);
extern "C" short* GetEquippedItems_02052e14(struct PartyMember_02052e14* gameObject);
extern "C" int AddEquipmentToBag_0207c378(void* bag, int itemId, int count, int category);
extern "C" int GetSelectedVocation_ov003_02156034(void* abbey);
extern "C" void SetVocation_02083ca0(unsigned char* memberData, int vocation);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" int GetBattleRecords_020ac4c0(void* records);
extern "C" void func_020a06ec(struct Struct_020a06ec* arg0, unsigned int arg1);
extern "C" void func_020a0258(struct Struct_020a0258* arg0, unsigned int arg1);
extern "C" int SetBattleRecords_020ac494(void* records);
extern "C" int GetEquipmentBagItemCount_0207c7a0(void* bag, int itemId, int category);
extern "C" struct Struct_ov003_0215582c_10* FindItemData_020dedd0(struct ItemTable_0201099c_10* itemTable, int itemId);
extern "C" void SetEquippedItem_02052d7c(void* gameObject, int slot, int itemId);
extern "C" int RemoveEquipmentFromBag_0207c484(struct EquipmentBag_0207c484* bag, int itemId, int count, int category);
extern "C" short* GetAppearance_02052e2c(struct Struct_02052e2c* gameObject);
extern "C" void UnequipCategory_02083738(void* memberData, int category);
extern "C" void SetLevelStats_02083cbc(void* memberData, void* levelEntry, void* arg2);
extern "C" void LearnSpell_02083b60(unsigned char* memberData, int spellId);
extern "C" void* func_0202ae18(void);
extern "C" void QueuePartyMemberModelLoad_ov017_0218f5a4(void* gameResources, int memberIndex, int isForced, int useAlternateAnimationPackage, int isFullReload);

extern const unsigned char data_ov003_0217f2c4[];
extern const unsigned char data_ov003_0217f2b4[];
extern const unsigned char data_ov003_0217f2bc[];

static inline int inline_ov003_0215582c(unsigned int arg0) {
    return arg0 <= 7;
}

// USA: ApplyVocationChange_ov003_0215582c
extern "C" ARM void ApplyVocationChange_ov003_0215582c(struct Struct_ov003_0215582c_5* abbey) {
    GameState* gameState = GameState::GetInstance();
    struct Struct_ov003_0215582c_7* party = (struct Struct_ov003_0215582c_7*)GetParty_02010828(gameState);
    struct Struct_ov003_0215582c_4* partyMember = (struct Struct_ov003_0215582c_4*)gameState->GetPartyMemberByIndex(abbey->memberIndex_1f7_);
    if (partyMember == NULL) {
        return;
    }
    struct Struct_ov003_0215582c* memberData = func_02053c6c((unsigned char*)partyMember);
    if (memberData == NULL) {
        return;
    }

    short (*vocationEquipment)[8] = memberData->vocationEquipment_4a4_;
    int var5;
    if (abbey->menuFlags_1fc_ & 1) {
        var5 = partyMember->pBaseStats_134_->maxHP_30_;
        int currHP = partyMember->pStatus_130_->currHP_4_;
        abbey->hpRatio_330_ = (float)currHP / (float)var5;
        var5 = partyMember->pBaseStats_134_->maxMP_32_;
        int currMP = partyMember->pStatus_130_->currMP_6_;
        abbey->mpRatio_334_ = (float)currMP / (float)var5;
    }

    short* savedEquipment = (short*)GetVocationItemIds_ov003_02155e14((int)vocationEquipment, partyMember->pPartyMemberData_150_->vocation_950_);
    short* equippedItems = GetEquippedItems_02052e14((struct PartyMember_02052e14*)partyMember);
    if (savedEquipment != NULL && equippedItems != NULL) {
        savedEquipment[0] = equippedItems[7];
        savedEquipment[1] = equippedItems[0];
        savedEquipment[2] = equippedItems[8];
        savedEquipment[3] = equippedItems[6];
        savedEquipment[4] = equippedItems[4];
        savedEquipment[5] = equippedItems[1];
        savedEquipment[6] = equippedItems[5];
        savedEquipment[7] = equippedItems[9];
    }

    for (unsigned short i = 0; data_ov003_0217f2c4[i] != 0xff; i++) {
        struct Struct_ov003_0215582c_8* equippedItem = &partyMember->pPartyMemberData_150_->equipment_194_[data_ov003_0217f2c4[i]];
        if (equippedItem != NULL && inline_ov003_0215582c(equippedItem->category_8_0_)) {
            AddEquipmentToBag_0207c378(party->equipmentBag_1d4_, equippedItem->itemId_18_, 1, equippedItem->category_8_0_);
        }
    }

    SetVocation_02083ca0((unsigned char*)memberData, GetSelectedVocation_ov003_02156034(abbey));

    var5 = GetProtagonistObjectIndex_020100a8(gameState);
    if (var5 == partyMember->memberIndex_4_) {
        GameState* protagonistGameState = GameState::GetInstance();
#if defined(jpn)
        struct Struct_ov003_0215582c_6* profile = (struct Struct_ov003_0215582c_6*)((char*)protagonistGameState + 0x3c + 0x5400);
#else
        struct Struct_ov003_0215582c_6* profile = (struct Struct_ov003_0215582c_6*)((char*)protagonistGameState + 0x29c + 0x5400);
#endif
        short titleId = profile->titleId_6_3_;
        if (titleId >= 700 && titleId < 800) {
            struct Struct_ov003_0215582c_4* protagonist = (struct Struct_ov003_0215582c_4*)protagonistGameState->GetProtagonist();
            int vocation = protagonist->pPartyMemberData_150_->vocation_950_;
#if defined(jpn)
            profile->titleId_6_3_ = vocation + 700;
#else
            int titleStringBase = 20700;
            if (protagonist->pPartyMemberData_150_->gender_49c_0_ == 1) {
                titleStringBase += 50;
            }
            profile->titleId_6_3_ = titleStringBase - 20000 + vocation;
#endif
        }
        int battleRecords[0x2c];
        GetBattleRecords_020ac4c0(battleRecords);
        func_020a06ec((struct Struct_020a06ec*)battleRecords, 1);
        func_020a0258((struct Struct_020a0258*)(battleRecords + 0x1a), 1);
        SetBattleRecords_020ac494(battleRecords);
    }

    int isEquipmentUnchanged = 0;
    savedEquipment = (short*)GetVocationItemIds_ov003_02155e14((int)vocationEquipment, GetSelectedVocation_ov003_02156034(abbey));
    if (savedEquipment != NULL) {
        if (savedEquipment[0] == equippedItems[7] && savedEquipment[1] == equippedItems[0] && savedEquipment[2] == equippedItems[8] && savedEquipment[3] == equippedItems[6] &&
            savedEquipment[4] == equippedItems[4] && savedEquipment[5] == equippedItems[1] && savedEquipment[6] == equippedItems[5] && savedEquipment[7] == equippedItems[9]) {
            isEquipmentUnchanged = 1;
        }
    }

    if (savedEquipment[7] == 0x4680 && GetEquipmentBagItemCount_0207c7a0(party->equipmentBag_1d4_, 0x4680, 7) == 0) {
        bool isAllowedByGender[2];
        for (int i = 0; i < 7; i++) {
            struct Struct_ov003_0215582c_10* item = FindItemData_020dedd0((struct ItemTable_0201099c_10*)abbey->itemTable_178_, savedEquipment[i]);
            struct Struct_ov003_0215582c_9* equipData;
            if (item != NULL && (equipData = item->pEquipData_0_) != NULL) {
                isAllowedByGender[0] = equipData->isEquippableByMale_7_3_;
                isAllowedByGender[1] = equipData->isEquippableByFemale_7_4_;
                if (isAllowedByGender[partyMember->pPartyMemberData_150_->gender_49c_0_] == 0) {
                    if (equipData->isGenderLockedWithAward_7_5_ == 0) {
                        savedEquipment[i] = -1;
                    }
                }
            }
        }
    }

    for (unsigned char i = 0; i < 8; i++) {
        int isEquipped = 0;
        int itemId = savedEquipment[i];
        int category = data_ov003_0217f2b4[i];
        if (itemId > 0 && GetEquipmentBagItemCount_0207c7a0(party->equipmentBag_1d4_, itemId, category) >= 1) {
            if (data_ov003_0217f2bc[i] != 0xff) {
                SetEquippedItem_02052d7c(partyMember, data_ov003_0217f2bc[i], itemId);
            }
            RemoveEquipmentFromBag_0207c484((struct EquipmentBag_0207c484*)party->equipmentBag_1d4_, itemId, 1, category);
            isEquipped = 1;
            if (data_ov003_0217f2bc[i] == 4) {
                short* appearance = GetAppearance_02052e2c((struct Struct_02052e2c*)partyMember);
                appearance[0xb] = -1;
                if (equippedItems[0] > 0) {
                    appearance[0xb] = equippedItems[0] % 1000 + 14000;
                }
            }
        }
        if (isEquipped == 0) {
            if (data_ov003_0217f2bc[i] != 0xff) {
                if (data_ov003_0217f2bc[i] == 0) {
                    GetAppearance_02052e2c((struct Struct_02052e2c*)partyMember)[0xb] = -1;
                }
                if (data_ov003_0217f2bc[i] == 4) {
                    short* appearance = GetAppearance_02052e2c((struct Struct_02052e2c*)partyMember);
                    appearance[0xb] = -1;
                    if (equippedItems[0] > 0) {
                        appearance[0xb] = equippedItems[0] % 1000 + 14000;
                    }
                }
                if (equippedItems[data_ov003_0217f2bc[i]] != -1) {
                    struct Struct_ov003_0215582c* unequippedMemberData = func_02053c6c((unsigned char*)partyMember);
                    UnequipCategory_02083738(unequippedMemberData, category);
                    unequippedMemberData->battleParams_2f4_[i].unknown_0_[0] = 0;
                    unequippedMemberData->battleParams_2f4_[i].unknown_0_[1] = 0;
                    unequippedMemberData->battleParams_2f4_[i].unknown_0_[2] = 0;
                    unequippedMemberData->battleParams_2f4_[i].unknown_0_[3] = 0;
                    unequippedMemberData->battleParams_2f4_[i].unknown_0_[4] = 0;
                    unequippedMemberData->battleParams_2f4_[i].unknown_0_[5] = 0;
                    unequippedMemberData->battleParams_2f4_[i].unknown_0_[6] = 0;
                    unequippedMemberData->battleParams_2f4_[i].unknown_0_[7] = 0;
                    unequippedMemberData->battleParams_2f4_[i].unknown_0_[8] = 0;
                    unequippedMemberData->battleParams_2f4_[i].unknown_0_[9] = 0;
                    unequippedMemberData->battleParams_2f4_[i].itemId_28_ = -1;
                }
                SetEquippedItem_02052d7c(partyMember, data_ov003_0217f2bc[i], -1);
            }
        }
    }

    SetLevelStats_02083cbc(memberData, abbey->levelEntries_90_, abbey->unknown_cc_);
    switch (GetSelectedVocation_ov003_02156034(abbey)) {
    case 2:
        LearnSpell_02083b60((unsigned char*)memberData, 0x1a);
        break;
    case 3:
        LearnSpell_02083b60((unsigned char*)memberData, 0);
        break;
    }

    if (isEquipmentUnchanged == 0) {
        GameResources* gameResources = GetGameResources();
        func_0202ae18();
        QueuePartyMemberModelLoad_ov017_0218f5a4(gameResources, abbey->memberIndex_1f7_, 1, 0, 0);
    }
}
