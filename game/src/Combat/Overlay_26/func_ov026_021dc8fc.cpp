#include "Resource/ActionDataTables.h"
#include <globaldefs.h>

#if defined(jpn)
enum Enum_02000c9c_F { Enum_02000c9c_F_336 = 0x144, Enum_02000c9c_F_2384 = 0x8b8, Enum_02000c9c_F_135 = 0xc7 };
#else
enum Enum_02000c9c_F { Enum_02000c9c_F_336 = 0x150, Enum_02000c9c_F_2384 = 0x950, Enum_02000c9c_F_135 = 0x87 };
#endif

#include "GameState/GameState.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_ov000_0217193c;
struct Struct_ov000_02171614;
struct Struct_ov000_02171b3c;
struct Struct_ov000_02171640;
struct Struct_ov000_02171968;
struct SpellTable_0209a9dc_2;
struct PartyMemberData_020839dc;
struct PartyMemberData_0207d300;
struct PartyMemberData_0206f81c;
struct Struct_ov026_021dc8fc_4;
struct Struct_ov026_021dc8fc_5 {
    char unknown_0_[8];
    unsigned int unknown_8_0_ : 4;
    unsigned int unknown_8_4_ : 5;
    unsigned int unknown_9_1_ : 1;
    unsigned int usableContexts_9_2_ : 2;
    unsigned int unknown_9_4_ : 20;
    char unknown_c_[8];
    unsigned short unknown_14_;
    char unknown_16_[2];
    unsigned int unknown_18_0_ : 12;
    unsigned int actionType_19_4_ : 4;
    unsigned int unknown_1a_0_ : 16;
};
struct ItemData_0201099c_9 {
    char unknown_0_[8];
    unsigned int category_8_0_ : 4;
    unsigned int unknown_8_4_ : 5;
    unsigned int unknown_9_1_ : 23;
    char unknown_c_[8];
    unsigned short unknown_14_;
    char unknown_16_[10];
};
struct ItemData_0206f81c_8 {
    char unknown_0_[8];
    unsigned int category_8_0_ : 4;
    unsigned int unknown_8_4_ : 28;
    char unknown_c_[0xc];
    short itemId_18_;
    char unknown_1a_[6];
};
struct ItemTable_0201099c_10 { char unknown_0_[0x18]; };
struct Struct_ov026_021d8ba0_4 { char unknown_0_[0xd0]; ItemTable_0201099c_10 itemTable_d0_; };
struct Struct_ov026_021db090_4 {
    char unknown_0_[0x10];
    unsigned char windowStack_10_[8];
    signed char windowStackTop_18_;
    char unknown_19_[Enum_02000c9c_F_135 - 0x19];
    unsigned char isInParty_87_;
};
struct Struct_ov026_021dc8fc {
    char unknown_0_[0x454];
    short heldItems_454_[8];
    char unknown_464_[0x488 - 0x464];
    short equippedItems_488_[9];
    char unknown_49a_[Enum_02000c9c_F_2384 - 0x49a];
    int vocation_950_;
};
struct Struct_ov017_021af66c_5 { char unknown_0_[Enum_02000c9c_F_336]; Struct_ov026_021dc8fc* unknown_150_; };
struct Struct_ov026_021dc8fc_2 { unsigned short unknown_0_, actionId_2_; char unknown_4_[6]; unsigned short listOrder_a_; };
struct SpellEntry_0209a9dc_3 { unsigned short spellId_0_, actionId_2_; };
struct Struct_0208ab34_3 { char unknown_0_[0xf78]; unsigned char memberObjectIndices_f78_[4]; unsigned char memberCount_f7c_; };
struct Struct_ov026_021dc8fc_3 {
    char unknown_0_[0x22];
    unsigned short unknown_22_0_ : 2;
    unsigned short inactiveCause_22_2_ : 4;
    unsigned short unknown_22_6_ : 10;
};

extern "C" int func_02053c6c(unsigned char*);
extern "C" Struct_ov026_021db090_4* FindPartyMemberPanel_ov026_021dae60(Struct_ov026_021d8ba0_4*, int);
extern "C" void func_ov000_0217193c(Struct_ov000_0217193c*);
extern "C" void func_ov000_02171614(Struct_ov000_02171614*);
extern "C" ItemData_0201099c_9* FindItemData_020dedd0(ItemTable_0201099c_10*, int);
extern "C" void LearnSkillEntry_02083acc(unsigned char*, int);
extern "C" void ClearLearnedSkillEntry_02083b28(unsigned char*, int);
extern "C" int HasLearnedSkillEntry_02083b00(unsigned char*, int);
extern "C" int CollectLearnedSpellIds_020839dc(PartyMemberData_020839dc*, unsigned char*, int);
extern "C" SpellEntry_0209a9dc_3* FindSpellEntry_0209a9dc(SpellTable_0209a9dc_2*, int);
extern "C" Struct_ov026_021dc8fc_5* FindActionData_02079e2c(char*, int);
extern "C" void func_ov000_02171640(Struct_ov000_02171640*, int, int);
extern "C" void SetPanelAbility_ov000_02171968(Struct_ov000_02171968*, int, int);
extern "C" int CountHeldItems_02083960(PartyMemberData_0207d300*);
extern "C" void func_ov000_02171b3c(Struct_ov000_02171b3c*);
extern "C" void SetPanelItem_ov000_02171b68(void*, int, void*);
extern "C" ItemData_0206f81c_8* FindEquippedItem_02083554(PartyMemberData_0206f81c*, int);
extern "C" int IsAsleep_020882f8(unsigned char*);
extern "C" int func_ov026_021dce1c(Struct_ov026_021dc8fc_4*);
extern "C" Struct_ov026_021dc8fc_2* FindSkillEntry_0209a594(void*, int);
extern "C" int CollectVocationSpellIds_0209ab7c(SpellTable_0209a9dc_2*, GameObject*, unsigned char*);

// USA: FillPartyMemberPanel_ov026_021dc8fc
extern "C" ARM void FillPartyMemberPanel_ov026_021dc8fc(void*, void*, void*, Struct_ov026_021d8ba0_4* battleUI,
                                        void* skillTable, SpellTable_0209a9dc_2* spellTable, int memberIndex) {
    GameState* gameState = GameState::GetInstance();
    GameObject* member = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (!member) return;
    Struct_ov026_021dc8fc* memberData = (Struct_ov026_021dc8fc*)func_02053c6c((unsigned char*)member);
    if (!memberData) return;
    Struct_ov026_021db090_4* panel = FindPartyMemberPanel_ov026_021dae60(battleUI, memberIndex);
    if (!panel) return;
    func_ov000_0217193c((Struct_ov000_0217193c*)panel);
    func_ov000_02171614((Struct_ov000_02171614*)panel);
    short actionIds[0x11f];
    unsigned char spellIds[0x42];
    Struct_ov026_021dc8fc_5* actions[0xd5];
    int heldItemIds[8];
    int actionCount = 0;
    memset(actionIds, -1, sizeof(actionIds));
    for (int itemId = 0x56f9; itemId <= 0x5712; ++itemId) {
        short* heldItems = ((Struct_ov017_021af66c_5*)member)->unknown_150_->heldItems_454_;
        int isHeld = 0;
        for (int i = 0; i < 8; ++i) {
            if (itemId == heldItems[i]) { isHeld = 1; break; }
        }
        ItemData_0201099c_9* skillItem = FindItemData_020dedd0(&battleUI->itemTable_d0_, (short)itemId);
        if (skillItem && skillItem->unknown_8_4_ == 0x1f) {
            if (isHeld) LearnSkillEntry_02083acc((unsigned char*)memberData, skillItem->unknown_14_);
            else ClearLearnedSkillEntry_02083b28((unsigned char*)memberData, skillItem->unknown_14_);
        }
    }
    for (unsigned short i = 0; i < 0x11f; ++i) {
        if (HasLearnedSkillEntry_02083b00((unsigned char*)memberData, i)) {
            Struct_ov026_021dc8fc_2* skillEntry = FindSkillEntry_0209a594(skillTable, i);
            if (skillEntry && skillEntry->actionId_2_) {
                actionIds[skillEntry->listOrder_a_] = skillEntry->actionId_2_;
                ++actionCount;
            }
        }
    }
    for (int i = 0; i < 0x11e; ++i) {
        if (actionIds[i] < 0) {
            for (int j = i + 1; j < 0x11f; ++j) {
                if (actionIds[j] >= 0) {
                    actionIds[i] = actionIds[j];
                    actionIds[j] = -1;
                    break;
                }
            }
        }
    }
    int spellCount;
    if (((Struct_ov017_021af66c_5*)member)->unknown_150_->vocation_950_ == 0)
        spellCount = CollectLearnedSpellIds_020839dc((PartyMemberData_020839dc*)memberData, spellIds, 0x80);
    else spellCount = CollectVocationSpellIds_0209ab7c(spellTable, member, spellIds);
    for (int i = 0; i < spellCount; ++i) {
        SpellEntry_0209a9dc_3* spellEntry = FindSpellEntry_0209a9dc(spellTable, spellIds[i]);
        if (spellEntry && spellEntry->actionId_2_) actionIds[actionCount++] = spellEntry->actionId_2_;
    }
    ActionTables_02108e10* actionTables = GetActionTables_020797dc();
    for (int i = 0; i < actionCount; ++i) actions[i] = FindActionData_02079e2c((char*)actionTables, actionIds[i]);
    int spellIndex = 0;
    int actionIndex;
    int abilityIndex = 0;
    for (actionIndex = 0; actionIndex < actionCount; ++actionIndex) {
        Struct_ov026_021dc8fc_5* action = actions[actionIndex];
        if (action && (action->usableContexts_9_2_ & 2)) {
            if (action->actionType_19_4_ == 2) {
                func_ov000_02171640((Struct_ov000_02171640*)panel, spellIndex, (int)action);
                ++spellIndex;
            } else if (action->actionType_19_4_ == 1) {
                SetPanelAbility_ov000_02171968((Struct_ov000_02171968*)panel, abilityIndex, (int)action);
                ++abilityIndex;
            }
        }
    }
    int heldItemCount = CountHeldItems_02083960((PartyMemberData_0207d300*)memberData);
    for (int i = 0; i < 8; ++i) heldItemIds[i] = memberData->heldItems_454_[i];
    short* equippedItems = memberData->equippedItems_488_;
    int itemIndex;
    unsigned char equipmentOrder[8] = {7, 8, 0, 1, 6, 4, 5, 0xff};
    int sourceSlot;
    itemIndex = 0;
    func_ov000_02171b3c((Struct_ov000_02171b3c*)panel);
    for (sourceSlot = 0; sourceSlot < 16; ++sourceSlot) {
        if (sourceSlot < 8) {
            if (sourceSlot < heldItemCount) {
                ItemData_0201099c_9* heldItem = FindItemData_020dedd0(&battleUI->itemTable_d0_, (short)heldItemIds[sourceSlot]);
                if (heldItem) {
                    SetPanelItem_ov000_02171b68(panel, itemIndex, heldItem);
                    ++itemIndex;
                }
            }
        } else {
            if (sourceSlot == 8) {
                if (itemIndex > 4) itemIndex = 8;
                else if (itemIndex > 0) itemIndex = 4;
            }
            unsigned char equipmentSlot = equipmentOrder[sourceSlot - 8];
            if (equipmentSlot == 0xff) continue;
            ItemData_0206f81c_8* equippedItem = FindEquippedItem_02083554((PartyMemberData_0206f81c*)memberData, equippedItems[equipmentSlot]);
            if (equippedItem && equippedItem->itemId_18_ > 0) {
                int isEquipment = equippedItem->category_8_0_ <= 7 ? 1 : 0;
                if (isEquipment) {
                    SetPanelItem_ov000_02171b68(panel, itemIndex, equippedItem);
                    ++itemIndex;
                }
            }
        }
    }
    int isInParty = 0;
    panel->isInParty_87_ = 0;
    Struct_0208ab34_3* party = (Struct_0208ab34_3*)GetParty_02010828(gameState);
    for (int i = 0; i < party->memberCount_f7c_; ++i) {
        if (memberIndex == party->memberObjectIndices_f78_[i]) { isInParty = 1; break; }
    }
    GameObject* combatant = gameState->GetCombatantByIndex(memberIndex);
    if (combatant) {
        if (IsAsleep_020882f8((unsigned char*)combatant->currentStats_) ||
            ((Struct_ov026_021dc8fc_3*)combatant->currentStats_)->inactiveCause_22_2_ ||
            func_ov026_021dce1c((Struct_ov026_021dc8fc_4*)combatant)) {
            panel->isInParty_87_ = 0;
            panel->windowStack_10_[panel->windowStackTop_18_] = 100;
        } else if (isInParty) panel->isInParty_87_ = 1;
    }
}
