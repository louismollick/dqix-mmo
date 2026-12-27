#include "host.h"
#include "GameState/GameState.h"

extern "C" {
    unsigned char GetGameMode_0200fb9c(char*);
    int GetTitleState_0201201c(void*);
    unsigned char* func_0205ec34();
    int func_0206dfb0(int, unsigned char*, int);
    int func_ov002_02161920();
    void SetCursorIndex_0205d7a0(void*, int);
    int GetCursorIndex_0205d794(void*);
}
bool CanOpenFieldMenu(GameResources*);
void SetFieldTactic(unsigned char*, int);
void ToggleFieldPosition(unsigned char*);

extern char* gFieldMenu_ov017_021d83ac;

// Only a fully loaded, ordinary X task at its first prompt accepts actions.
// A different page (including handover) belongs to the original game.
extern "C" int field_root()
{
    if (gHost.overlays[2] != 17 || gHost.overlays[0] != 2) return 0;
    char* menu = gFieldMenu_ov017_021d83ac;
    if (!menu) return 0;
    int page = *(int*)(menu + 0x1bb8);
    if (page == 0x2b) return -1; // normal exit, still drawing the menu
    if (menu[0x2485] || page > 1) return -2;
    if (page != 1 || *(int*)(menu + 0x1bc0) != 1 || !(*(int*)(menu + 0x247c) & 0x20)
        || !*(int*)(menu + 0x2444) || !*(int*)(menu + 0x243c)) return -1;
    return (int)menu;
}

// A handover can only move the cursor on the expected, live window.
// The game's own handler still runs on the next ordinary group frame.
extern "C" int field_pick(int page, int row)
{
    if (gHost.overlays[2] != 17 || gHost.overlays[0] != 2) return -1;
    char* menu = gFieldMenu_ov017_021d83ac;
    if (!menu || menu[0x2485] || *(int*)(menu + 0x1bb8) != page) return -1;
    if (*(int*)(menu + 0x1bc0) != 1) return 0;
    char* window = menu + 0xec8;
    if (!window[0x95] && !window[0x94]) return 0;
    int count = *(int*)(window + (window[0x95] ? 0x54 : 4));
    if (row < 0 || row >= count) return 0;
    if (GetCursorIndex_0205d794(window) == row) return 1;
    SetCursorIndex_0205d7a0(window, row);
    return 0;
}

// UpdateGameFrame suppresses the button handler on the title screen and during
// transitions. CanOpenFieldMenu also checks that the task queue is empty.
extern "C" int field_menu()
{
    if (gHost.overlays[2] != 17) return 0;
    auto* state = GameState::GetInstance();
    auto* resources = GetGameResources();
    bool open = field_root() > 0;
    if (!open && (!resources || !resources->unknown_ptr_array_36fc[0] || resources->unknown_3658_[0]
        || GetGameMode_0200fb9c((char*)state) == 6 || GetTitleState_0201201c(state) == 5
        || !CanOpenFieldMenu(resources))) return 0;
    auto* flags = func_0205ec34();
    int access = open ? 16 : 1;
    if (func_0206dfb0((int)flags, flags + 0x8c, 0x119a)) access |= 2;
    if (func_0206dfb0((int)flags, flags + 0x8c, 0x119c)) access |= 4;
    if (func_ov002_02161920() == 2) access |= 8;
    return access;
}

// The server validates the selection against the current seat's own menu.
extern "C" void field_tactics(int index, int tactic)
{
    auto* member = (unsigned char*)GameState::GetInstance()->GetPartyMemberByIndex(index);
    if (tactic == -1) ToggleFieldPosition(member);
    else SetFieldTactic(member, tactic);
}

extern "C" {
    __attribute__((import_module("env"), import_name("host_field_items")))
    int host_field_items(void* file, int capacity, int language, void* slots, void* spells, void* skills, unsigned* sizes);
    int func_020de6c8(void*, void*, int);
    unsigned char* FindItemData_020dedd0(void*, int);
    int GetEquipRestrictions_020dd4c4(int, void*);
    int GetEquipmentBagItemCount_0207c7a0(void*, int, int);
    int CanChangeMemberEquipment_ov005_02157ae8(void*, int);
    int GetEquippedItem_02052df8(GameObject*, int);
    unsigned char* func_02053c6c(GameObject*);
    void CalculatePartyMemberStats_02083e28(void*, void*);
    int QueuePartyMemberModelLoad_ov017_0218f5a4(GameResources*, int, int, int, int);
    void SendPartyMemberEquippedItems_ov017_021c3fb4(int, int);
    void SendPartyMemberBodyAppearance_ov017_021c4418(int, signed char);
}
void ChangeFieldEquipment(void*, int, int, int, int, const unsigned char*);
int RemoveIncompatibleGear(void*, int, const unsigned char*, bool);

struct Preview {
    short attack, defense, deftness, agility, might, mending, hp, mp;
    float absorption, block, evasion, critical;
};

// The game's GP2 loader frees shared background allocations. Keep these
// ROM-only tables beside DisplayPages, outside game memory and checkpoints.
struct Catalogue {
    unsigned language;
    unsigned char slots[8];
    unsigned table[6];
    unsigned char file[0x20000];
    struct ActionList {
        short bonus[9], count;
        int reachable;
        struct Row { unsigned short id; unsigned char cost, type; } rows[32];
    } actions;
    Preview preview;
    unsigned char spellScript[0x1000], skillScript[0x4000];
    unsigned char spells[0x550], skills[0xd74];
    unsigned sizes[2], tables[4];
};
static Catalogue& items = *(Catalogue*)0x04020000;

static unsigned char* itemData(int id)
{
    if (!items.language || items.language != gInput.language) {
        int size = host_field_items(items.file, sizeof(items.file), gInput.language, items.slots, items.spellScript, items.skillScript, items.sizes);
        if (!size || !func_020de6c8(items.table, items.file, size)) return nullptr;
        items.table[5] = 1; // Sorted file, use FindItemData's binary search.
        items.tables[0] = 0;
        items.language = gInput.language;
    }
    return FindItemData_020dedd0(items.table, id);
}

static unsigned char* bag()
{
    return (unsigned char*)GetParty_02010828(GameState::GetInstance()) + 0x1d4;
}

int CanReturnEquipment(int category, int item)
{
    auto* inventory = bag();
    int count = GetEquipmentBagItemCount_0207c7a0(inventory, item, category);
    if (count) return count < 99;
    auto* ids = ((short**)(inventory + 0xbd0))[category];
    int capacity = ((short*)(inventory + 0xc10))[category];
    for (int i = 0; i < capacity; i++) if (ids[i] < 0) return 1;
    return 0;
}

extern "C" int field_restrictions(int member, int id)
{
    auto* item = itemData(id);
    return GetEquipRestrictions_020dd4c4(member, item) | (item && (item[10] & 4) ? 0x400 : 0);
}

extern "C" Preview* field_preview(int member, int id, unsigned char includeShieldSkill)
{
    auto* actor = GameState::GetInstance()->GetPartyMemberByIndex(member);
    auto* item = id == -1 ? nullptr : itemData(id);
    if (!actor || (id != -1 && (!item || GetEquipRestrictions_020dd4c4(member, item)))) return nullptr;
    auto& p = items.preview;
    struct {
        void* item;
        short *attack, *defense;
        float *absorption, *block, *evasion, *critical;
        short *deftness, *agility, *might, *mending, *hp, *mp;
        unsigned char includeShieldSkill;
    } out = { item, &p.attack, &p.defense, &p.absorption, &p.block, &p.evasion, &p.critical,
              &p.deftness, &p.agility, &p.might, &p.mending, &p.hp, &p.mp, includeShieldSkill };
    CalculatePartyMemberStats_02083e28(func_02053c6c(actor), &out);
    return &p;
}

extern "C" int field_equip(int member, int slot, int category, int id)
{
    auto* actor = GameState::GetInstance()->GetPartyMemberByIndex(member);
    if (!actor || !CanChangeMemberEquipment_ov005_02157ae8(nullptr, member)) return 0;
    int old = GetEquippedItem_02052df8(actor, slot);
    auto* current = itemData(old);
    if (old == id || (old >= 0 && (!current || (current[10] & 4)))) return 0;
    int count = GetEquipmentBagItemCount_0207c7a0(bag(), id, category);
    if (id >= 0) {
        auto* next = itemData(id);
        if (!next || (next[8] & 15) != category || count <= 0 || GetEquipRestrictions_020dd4c4(member, next)) return 0;
    }
    // A single incoming piece frees its slot for the outgoing one.
    if (old >= 0 && !CanReturnEquipment(category, old)
        && (count != 1 || GetEquipmentBagItemCount_0207c7a0(bag(), old, category))) return -1;
    if (old == 0x4680 && RemoveIncompatibleGear(items.table, member, items.slots, true) < 0) return -1;
    ChangeFieldEquipment(items.table, member, slot, category, id, items.slots);
    if (func_ov002_02161920()) {
        SendPartyMemberEquippedItems_ov017_021c3fb4(member, 1);
        SendPartyMemberBodyAppearance_ov017_021c4418(member, -1);
    }
    QueuePartyMemberModelLoad_ov017_0218f5a4(GetGameResources(), member, 1, 0, 0);
    return 1;
}

extern "C" {
    void RemoveItemFromHolder_ov002_0215a7b4(char*, int, int, int, int);
    void SendPartyMemberHeldItems_ov017_021cff8c(int, int);
    int IsPartyMemberReachable_020dc920(int, int, int, int);
}
void OrganiseFieldItems(char*, int);
void TransferFieldItemToBag(char*, bool);
bool TransferFieldItemToMember(char*);

extern "C" int HasVocationSkillForEquipmentType_020dd19c(unsigned, int);

// DrawItemInfoPanelVocations shows only unlocked vocations. The low
// twelve bits select visible icons, the high twelve select bright icons.
extern "C" int field_vocations(int id)
{
    auto* entry = itemData(id);
    auto* gear = entry ? *(unsigned**)entry : nullptr;
    if (!gear) return 0;
    auto* flags = func_0205ec34();
    int type = (gear[0] >> 7) & 15;
    int mask = 0;
    for (int job = 1; job <= 12; ++job) {
        if (job > 6 && !func_0206dfb0((int)flags, flags + 0x8c, 0x113f + job)) continue;
        int bit = 1 << (job - 1);
        mask |= bit;
        if (type ? HasVocationSkillForEquipmentType_020dd19c(job, type) : (gear[1] & bit))
            mask |= bit << 12;
    }
    return mask;
}

extern "C" int field_item_flags(int id)
{
    auto* entry = itemData(id);
    return entry ? *(int*)(entry + 8) : 0;
}

// Only the selected holders, indices and item table are read by the
// confirmation handlers. The original task also remembers the last choices.
extern "C" int field_transfer(int from, int index, int item, int to, int target)
{
    alignas(4) char menu[0x2548] = {};
    auto* hero = func_02053c6c(GameState::GetInstance()->GetProtagonist());
    if (to == -2) {
        __builtin_memcpy(menu + 0x7ec, items.table, sizeof(items.table));
        *(int*)(menu + 0x1c38) = 1;
        *(int*)(menu + 0x1c3c) = from;
        OrganiseFieldItems(menu, from);
    } else {
        if (to >= 0 && to < 4 && !IsPartyMemberReachable_020dc920(to, 0, 0, 0)) return 0;
        menu[0x1c20] = from;
        menu[0x1c21] = to;
        *(short*)(menu + 0x1be8) = index;
        *(short*)(menu + 0x1bf4) = target;
        *(short*)(menu + 0x1c22) = item;
        if (to == -1) RemoveItemFromHolder_ov002_0215a7b4(menu, from, item, index, 0);
        else if (to == 4) TransferFieldItemToBag(menu, false);
        else if (!TransferFieldItemToMember(menu)) return 0;
        if (from == 4) *(short*)(hero + 0x958) = item;
        *(short*)(hero + 0x95c) = to == -1 ? 2 : 1;
        if (to >= 0) *(short*)(hero + 0x95e) = to;
    }
    *(short*)(hero + 0x95a) = 0;
    if (func_ov002_02161920()) {
        if (from != 4) SendPartyMemberHeldItems_ov017_021cff8c(from, 0);
        if (to >= 0 && to < 4 && to != from) SendPartyMemberHeldItems_ov017_021cff8c(to, 0);
    }
    return 1;
}

extern "C" {
    void BuildSkillTable_0209a470(void*, void*, void*, int);
    void BuildSpellTable_0209a8b4(void*, void*, void*, int);
    void BuildMemberActionList_ov002_02157174(char*, int);
    unsigned GetSkillAdjustedMPCost_020dd290(GameObject*, unsigned);
    void* GetActionTables_020797dc();
    unsigned char* FindActionData_02079e2c(void*, int);
    void UpdateHealAll_ov002_021665b0(char*);
    void* GetWirelessLockTable_020e2ff8();
    void QueueWirelessLockRequest_020e3368(void*, int);
    int PollWirelessLock_ov002_0215b7d0(char*);
    void ReleaseWirelessLock_020e3428(void*, int);
    int GetSkillStrengthBonus_02085fb4(unsigned char*);
    int GetSkillAgilityBonus_02086020(unsigned char*);
    int GetSkillResilienceBonus_0208608c(unsigned char*);
    int GetSkillDeftnessBonus_020860f8(unsigned char*);
    int GetSkillCharmBonus_02086164(unsigned char*);
    int GetSkillMagicalMendingBonus_020861d0(unsigned char*);
    int GetSkillMagicalMightBonus_0208623c(unsigned char*);
    int GetSkillMaxHPBonus_020862a8(unsigned char*);
    int GetSkillMaxMPBonus_02086314(unsigned char*);
}
int UseSelectedFieldItem(void*);
int UseSelectedFieldAction(void*);

// BuildMemberActionList writes the cursor's list. Give it its own output,
// using the very same spell and skill scripts for the pre-open snapshot.
extern "C" Catalogue::ActionList* field_actions(int member)
{
    auto* actor = GameState::GetInstance()->GetPartyMemberByIndex(member);
    if (!actor) return nullptr;
    auto* data = func_02053c6c(actor);
    alignas(4) char menu[0x2550] = {};
    if (field_root() > 0) {
        __builtin_memcpy(menu + 0x243c, gFieldMenu_ov017_021d83ac + 0x243c, 16);
    } else {
        if (!items.language || items.language != gInput.language) itemData(-1);
        if (!items.language) return nullptr;
        if (!items.tables[0]) {
            items.tables[0] = (unsigned)items.skills;
            items.tables[1] = 0;
            items.tables[2] = (unsigned)items.spells;
            BuildSkillTable_0209a470(items.tables, nullptr, items.skillScript, items.sizes[1]);
            BuildSpellTable_0209a8b4(items.tables + 2, nullptr, items.spellScript, items.sizes[0]);
        }
        __builtin_memcpy(menu + 0x243c, items.tables, 16);
    }
    BuildMemberActionList_ov002_02157174(menu, member);
    auto& out = items.actions;
    out.reachable = IsPartyMemberReachable_020dc920(member, 1, 1, 0);
    out.count = menu[0x2520];
    for (int i = 0; i < out.count; i++) {
        auto* action = ((unsigned char**)(menu + 0x24a0))[i];
        auto& row = out.rows[i];
        row.id = *(unsigned*)(action + 4) & 0xfff;
        row.cost = GetSkillAdjustedMPCost_020dd290(actor, action[8]);
        row.type = action[25] >> 4;
    }
    out.bonus[0] = GetSkillStrengthBonus_02085fb4(data);
    out.bonus[1] = GetSkillAgilityBonus_02086020(data);
    out.bonus[2] = GetSkillResilienceBonus_0208608c(data);
    out.bonus[3] = GetSkillDeftnessBonus_020860f8(data);
    out.bonus[4] = GetSkillCharmBonus_02086164(data);
    out.bonus[5] = GetSkillMagicalMendingBonus_020861d0(data);
    out.bonus[6] = GetSkillMagicalMightBonus_0208623c(data);
    out.bonus[7] = GetSkillMaxHPBonus_020862a8(data);
    out.bonus[8] = GetSkillMaxMPBonus_02086314(data);
    return &out;
}

extern "C" int field_effect(int id)
{
    auto* item = itemData(id);
    if (!item || ((*(unsigned*)(item + 8) >> 4) & 31) == 31) return 0;
    int action = *(short*)(item + 20);
    auto* data = FindActionData_02079e2c(GetActionTables_020797dc(), action);
    if (!data || !(data[9] & 4)) return 0;
    unsigned effect = *(unsigned*)(data + 24) & 0xfff;
    switch (effect >> 5) {
        case 2: case 7: case 79: case 80: case 18: case 26:
            return effect | ((data[23] >> 4) << 12);
        default: return 0;
    }
}

extern "C" int field_lock(int command)
{
    if (!command) return PollWirelessLock_ov002_0215b7d0(nullptr);
    auto* table = GetWirelessLockTable_020e2ff8();
    if (command > 0) QueueWirelessLockRequest_020e3368(table, 1);
    else ReleaseWirelessLock_020e3428(table, 1);
    return 0;
}

// Only the menu's transient selection and message state are private.
// The live party, RNG and loaded effect tables belong to this seat.
extern "C" int field_use(int holder, int target, int id, int index)
{
    if (field_root() <= 0) return 0;
    alignas(4) char menu[0x2550];
    __builtin_memcpy(menu, gFieldMenu_ov017_021d83ac, sizeof(menu));
    auto& page = *(int*)(menu + 0x1bb8);
    if (index == -2) {
        // Step 5 waits for the summary to be dismissed. Stop before it.
        for (int i = 0; i < 8192; i++) {
            page = 0x17;
            UpdateHealAll_ov002_021665b0(menu);
            if (menu[0x1cae] == 5) return menu[0x1cb1] ? 1 : 0;
        }
        return -1;
    }
    menu[0x1c20] = holder;
    menu[0x1c21] = target;
    page = 7;
    if (index >= 0) {
        *(short*)(menu + 0x1be8) = index;
        *(short*)(menu + 0x1c22) = id;
        menu[0x1c85] = 1;
        int result = UseSelectedFieldItem(menu);
        auto* hero = func_02053c6c(GameState::GetInstance()->GetProtagonist());
        if (holder == 4) *(short*)(hero + 0x958) = id;
        *(short*)(hero + 0x95a) = 0;
        *(short*)(hero + 0x95c) = 0;
        if ((field_effect(id) >> 12) == 2) *(short*)(hero + 0x95e) = target;
        if (holder != 4 && func_ov002_02161920()) SendPartyMemberHeldItems_ov017_021cff8c(holder, 0);
        return result;
    }
    *(short*)(menu + 0x1c26) = id;
    if (id == 0xd1) {
        for (int i = 0; i < 8; i++) {
            int old = GetEquippedItem_02052df8(GameState::GetInstance()->GetPartyMemberByIndex(target), items.slots[i]);
            auto* item = itemData(old);
            if (item && (item[10] & 4) && !CanReturnEquipment(item[8] & 15, old)) return -2;
        }
    }
    if (id == 0x22 || id == 0x310 || id == 0xa2 || id == 0xa4) page = 0x11;
    return UseSelectedFieldAction(menu);
}
