#include "host.h"
#include "GameState/GameState.h"

extern "C" {
    unsigned char GetGameMode_0200fb9c(char*);
    int GetTitleState_0201201c(void*);
    unsigned char* func_0205ec34();
    int func_0206dfb0(int, unsigned char*, int);
    int func_ov002_02161920();
}
bool CanOpenFieldMenu(GameResources*);
void SetFieldTactic(unsigned char*, int);
void ToggleFieldPosition(unsigned char*);

// UpdateGameFrame suppresses the button handler on the title screen and during
// transitions. CanOpenFieldMenu also checks that the task queue is empty.
extern "C" int field_menu()
{
    if (gHost.overlays[2] != 17) return 0;
    auto* state = GameState::GetInstance();
    auto* resources = GetGameResources();
    if (!resources || !resources->unknown_ptr_array_36fc[0] || resources->unknown_3658_[0]
        || GetGameMode_0200fb9c((char*)state) == 6 || GetTitleState_0201201c(state) == 5
        || !CanOpenFieldMenu(resources)) return 0;
    auto* flags = func_0205ec34();
    int access = 1;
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
    int host_field_items(void* file, int capacity, int language, void* slots);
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
    Preview preview;
};
static Catalogue& items = *(Catalogue*)0x04020000;

static unsigned char* itemData(int id)
{
    if (!items.language || items.language != gInput.language) {
        int size = host_field_items(items.file, sizeof(items.file), gInput.language, items.slots);
        if (!size || !func_020de6c8(items.table, items.file, size)) return nullptr;
        items.table[5] = 1; // Sorted file, use FindItemData's binary search.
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

extern "C" Preview* field_preview(int member, int id)
{
    auto* actor = GameState::GetInstance()->GetPartyMemberByIndex(member);
    auto* item = itemData(id);
    if (!actor || !item || GetEquipRestrictions_020dd4c4(member, item)) return nullptr;
    auto& p = items.preview;
    struct {
        void* item;
        short *attack, *defense;
        float *absorption, *block, *evasion, *critical;
        short *deftness, *agility, *might, *mending, *hp, *mp;
        unsigned char includeShieldSkill;
    } out = { item, &p.attack, &p.defense, &p.absorption, &p.block, &p.evasion, &p.critical,
              &p.deftness, &p.agility, &p.might, &p.mending, &p.hp, &p.mp, 0 };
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
