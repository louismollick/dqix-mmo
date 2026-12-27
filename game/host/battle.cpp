#include "host.h"
#include "GameState/GameState.h"
#include "std_library_functions.h"

using Byte = unsigned char;
using Half = unsigned short;
extern void* PartyBattleScene(int);
extern short data_ov000_02183658[];
extern "C" {
    Byte* GetMessageWindow_020421a0();
    Byte* FindPartyMemberPanel_ov000_02161318(void*, int);
    Byte* FindPanelActionData_ov000_02170cf8(void*, int);
    Byte* func_02053c6c(GameObject*);
    void CopyPartyCommandMenuOrder_ov000_02174da4(void*, int*);
    void ChoosePartyCommand(void*, int, int, int);
    int ChoosePanelCommand(void*, int);
    bool PanelNeedsCommand(void*);
    int PanelSpellCost(void*, int);
    int PanelAbilityCost(void*, int, int*);
    void PanelAbilityMask(void*, void*);
    int PanelAllyAllowed(void*, int);
    int func_ov000_02171210(void*, void*);
    void func_ov000_02171c04(void*);
    int func_ov000_0217c4e8(void*, int);
    void func_ov000_0217edd4(void*, signed char*, signed char*);
    void func_ov000_0217ee7c(signed char*, signed char*, int, int);
    void ChoosePanelSpell_ov000_02171458(void*);
    void ChoosePanelAbility_ov000_021716d0(void*);
    void ChoosePanelItem_ov000_02171e60(void*);
    void func_ov000_021718a4(void*);
    int CountListedEnemyGroups_ov000_0217538c(void*);
    bool BattleAllowsEscape(void*);
}

static int word(Byte* p, int at) { return *(int*)(p + at); }
static Byte* pointer(Byte* p, int at) { return *(Byte**)(p + at); }
static Half& half(Byte* p, int at) { return *(Half*)(p + at); }

// Rows refer to the current panel's tables, never to arbitrary action ids.
// Mask bits are target list slots for enemies, member ids for allies.
struct Row {
    Half id;
    short cost;
    Byte member, command, index, range, window, mask, disabled, gold;
};
static_assert(sizeof(Row) == 12);
struct Offer {
    unsigned generation;
    Byte* ui;
    int panels, enemies, order[4], canEscape, count;
    Row rows[4 * (3 + 66 + 147 + 16)];
};
static Offer offer;
extern "C" void ResetBattleOffer() { offer.ui = nullptr; }

static Byte* scene() {
    auto* s = (Byte*)PartyBattleScene(3);
    if (!s || word(s, 0xea8) != 7 || word(s, 0xeac) != 4 || s[0xeb5] ||
        word(GetMessageWindow_020421a0(), 0x998) || s[0x7712] || s[0x7749] ||
        (half(s, 0x54d2) & 0x200) || pointer(s, 0x29c)[0x8e47]) return nullptr;
    auto* ui = s + 0x3760;
    return ui[0x1d68] < 8 && ui[0x1d60 + ui[0x1d68]] == 1 ? s : nullptr;
}

extern "C" Offer* battle_prompt() {
    if (!offer.ui) return nullptr;
    Byte* s = scene();
    return s && s + 0x3760 == offer.ui ? &offer : nullptr;
}

static void targets(Row& row, Byte* panel, Byte* action) {
    if (action) {
        row.range = ((action[9] & 3) << 4) | (action[0x17] >> 4);
        row.window = func_ov000_02171210(action, panel);
    }
    if (row.window == 14) {
        row.mask = (1 << offer.enemies) - 1;
    } else if (row.window >= 18 && row.window <= 20) {
        signed char ids[4], count;
        func_ov000_0217edd4(offer.ui, ids, &count);
        if (row.window != 18) func_ov000_0217ee7c(ids, &count, row.member, row.window - 18);
        for (int i = 0; i < count; ++i)
            if (PanelAllyAllowed(panel, ids[i])) row.mask |= 1 << ids[i];
    }
    if (!row.disabled && row.window != 100 && !row.mask) row.disabled = 4;
}

// Build once inside the original command update. Reading the result between
// ticks is side-effect free, including on replay and while waiting for guests.
void OfferBattleCommands(void* menu, int panels, int enemies) {
    Byte* s = scene();
    if (!s || s + 0x3760 != menu || enemies < 1 || enemies > 8 || panels < 1 || panels > 4) return;
    if (offer.ui == menu && offer.panels == panels && offer.enemies == enemies) return;
    offer.ui = (Byte*)menu;
    ++offer.generation;
    offer.panels = panels;
    offer.enemies = enemies;
    offer.count = 0;
    CopyPartyCommandMenuOrder_ov000_02174da4(menu, offer.order);
    offer.canEscape = BattleAllowsEscape(pointer(s, 0x29c));
    auto* state = GameState::GetInstance();
    int seen = 0;
    for (int i = 0; i < 4; ++i) {
        Byte member = offer.ui[0x70 + i];
        if (member >= 4 || (seen & (1 << member))) continue;
        seen |= 1 << member;
        Byte* live = FindPartyMemberPanel_ov000_02161318(menu, member);
        if (!PanelNeedsCommand(live)) continue;
        auto* actor = state->GetPartyMemberByIndex(member);
        if (!actor) continue;
        Byte* data = func_02053c6c(actor);
        if (!data) continue;
        // The game's range and inventory helpers write into their panel.
        alignas(4) Byte panel[0x448];
        memcpy(panel, live, sizeof(panel));
        auto add = [&](int command, int index, int id) -> Row& {
            Row& row = offer.rows[offer.count++];
            row = {};
            row.member = member;
            row.command = command;
            row.index = index;
            row.id = id;
            return row;
        };
        Row& attack = add(0, 0, 1);
        int weapon = data[0x2f4];
        attack.range = weapon & 2 ? 3 : weapon & 1 ? 4 : 2;
        attack.window = enemies == 1 || attack.range == 3 ||
            (attack.range == 4 && CountListedEnemyGroups_ov000_0217538c(menu) == 1) ? 100 : 14;
        attack.range |= 0x10;
        targets(attack, panel, nullptr);
        add(2, 0, 3).window = 100;
        PanelAbilityMask(panel, s + 0xe98);
        for (int kind = 0; kind < 2; ++kind) {
            int count = half(panel, kind ? 0x84 : 0x82);
            if (count > (kind ? 147 : 66)) { ResetBattleOffer(); return; }
            for (int j = 0; j < count; ++j) {
                auto* action = pointer(panel, (kind ? 0x1a4 : 0x9c) + j * 4);
                if (!action) continue;
                Row& row = add(kind ? 3 : 1, j, half(action, 4) & 4095);
                int balance = half(panel, 0xe);
                row.cost = kind ? PanelAbilityCost(panel, j, &balance) : PanelSpellCost(panel, j);
                row.gold = kind && ((action[0x2d] >> 2) & 15) == 6;
                if (kind && !func_ov000_0217c4e8(panel, j)) row.disabled = 1;
                else if (balance < row.cost) row.disabled = row.gold ? 3 : 2;
                half(panel, 0x26) = row.id;
                targets(row, panel, action);
            }
        }
        func_ov000_02171c04(panel);
        for (int j = 0; j < 16; ++j) {
            Byte* item = pointer(panel, 0x3f0 + 4 * j);
            if (!item || (short)half(item, 0x18) <= 0) continue;
            Row& row = add(4, j, half(item, 0x18));
            auto* action = FindPanelActionData_ov000_02170cf8(panel, half(item, 0x16));
            half(panel, 0x26) = 0;
            row.window = 14;
            row.range = 0x12;
            targets(row, panel, action);
            // Items restricted to the local party auto-target in a solo party.
            if (row.window == 19 && *((Byte*)GetParty_02010828(state) + 0xf7c) == 1) {
                row.window = 100;
                row.mask = 0;
            }
        }
        Row& coup = add(5, 0, data_ov000_02183658[word(data, 0x950)]);
        if (!(pointer((Byte*)actor, 0x138)[0x3b] & 8)) coup.disabled = 5;
        half(panel, 0x26) = coup.id;
        targets(coup, panel, FindPanelActionData_ov000_02170cf8(panel, coup.id));
    }
}

static void choose(const Row& row, int target) {
    Byte* p = FindPartyMemberPanel_ov000_02161318(offer.ui, row.member);
    auto* data = func_02053c6c(GameState::GetInstance()->GetPartyMemberByIndex(row.member));
    ChoosePanelCommand(p, row.command);
    switch (row.command) {
    case 1:
        p[0x20] = row.index;
        ChoosePanelSpell_ov000_02171458(p);
        half(data, 0x960) = half(p, 0x26);
        break;
    case 3:
        half(p, 0x1e) = row.index;
        ChoosePanelAbility_ov000_021716d0(p);
        half(data, 0x962) = half(p, 0x26);
        break;
    case 4:
        p[0x22] = row.index;
        half(p, 0x2c) = row.id;
        ChoosePanelItem_ov000_02171e60(p);
        break;
    case 5:
        p[0x1d] = 0;
        half(p, 0x26) = row.id;
        func_ov000_021718a4(p);
        break;
    }
    if (row.window == 14) p[0x1d] = target;
    else if (row.mask) p[0x2e] = target;
    if (row.mask) p[0x10 + ++p[0x18]] = 100;
}

// All checks precede Fight, including the last member's target. The next
// ordinary game tick performs AI, wireless exchange, flee rolls and playback.
extern "C" bool battle_submit(unsigned generation, int flee, int a, int b, int c, int d) {
    if (!battle_prompt() || generation != offer.generation) return false;
    int root = -1;
    for (int i = 0; i < 4; ++i) if (offer.order[i] == (flee ? 3 : 0)) root = i;
    if (root < 0) return false;
    int picks[] = {a, b, c, d};
    if (!flee) {
        int needed = 0;
        for (int i = 0; i < offer.count; ++i) needed |= 1 << offer.rows[i].member;
        for (int i = 0; i < 4; ++i) {
            if (picks[i] < 0) continue;
            int index = picks[i] >> 8, target = picks[i] & 255;
            if (index >= offer.count) return false;
            const Row& r = offer.rows[index];
            if (r.disabled || r.member != i || (r.mask ? (target >= 8 || !(r.mask & (1 << target))) : target != 255)) return false;
            needed &= ~(1 << i);
        }
        if (needed) return false;
    }
    ChoosePartyCommand(offer.ui, offer.panels, offer.enemies, root);
    if (!flee) {
        for (int i = 0; i < 4; ++i) {
            int member = offer.ui[0x70 + i];
            if (member < 4 && picks[member] >= 0) {
                choose(offer.rows[picks[member] >> 8], picks[member] & 255);
                picks[member] = -1;
            }
        }
    }
    ResetBattleOffer();
    return true;
}
