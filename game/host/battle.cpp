#include "host.h"
#include "GameState/GameState.h"
#include "std_library_functions.h"

using Byte = unsigned char;
using Half = unsigned short;

extern short data_ov000_02183658[];
extern "C" {
    Byte* BattleCommandScene();
    int PanelAttackRange(void*);
    int PanelAttackAuto(int, int, void*);
    int BattleCoOpOptions(int, Half*);
    Byte* FindPartyMemberPanel_ov000_02161318(void*, int);
    Byte* FindPanelActionData_ov000_02170cf8(void*, int);
    Byte* func_02053c6c(GameObject*);
    void* CopyPartyCommandMenuOrder_ov000_02174da4(int, void*);
    Byte* GetEnemyByIndex_0200fea4(GameState*, int);
    int _ZNK8Object3D9GetHeightEv(Byte*);
    int func_0202ec84(void*, int*, int*, int*);
    void ExpandInflectionTags_020e4864(const char*, char*, int, int, int, int);
    void FinishPartyCommands(void*);
    void ChoosePartyCommand(void*, int, int, int);
    int ChoosePanelCommand(void*, int);
    bool PanelNeedsCommand(void*);
    int IsAnyPartyMemberCommandPending_ov000_0217fb98(void*);
    bool func_ov000_0217fd60(void*, int);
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
struct Enemy {
    int id, group, monster;
    char name[128];
    int x, y;
};
static_assert(sizeof(Enemy) == 148);
struct Offer {
    unsigned generation;
    Byte* ui;
    int panels;
    int enemies, order[4], count;
    Enemy targets[8];
    Row rows[4 * (3 + 66 + 147 + 16) + 5];
};
static_assert(__builtin_offsetof(Offer, targets) == 36);
static Offer offer;
// Four individual coups can lead to a separate choice after the game's
// intro. Keep that vote in the console so a checkpoint includes it.
static int vote = -1;
static Byte* votingMenu;

extern "C" int PlannedCoOp(void* menu, bool target) {
    if (vote < 0 || menu != votingMenu) return -1;
    const Row& row = offer.rows[vote >> 8];
    if (row.index >= votingMenu[0x1a] || half(votingMenu, 0x10 + 2 * row.index) != row.id ||
        (target && !row.mask)) {
        vote = -1;
        return -1;
    }
    int result = target ? vote & 255 : row.index;
    if (target || !row.mask) vote = -1;
    return result;
}

// A submitted Fight has no selected panel, so only Back can escape if
// the game still needs local input. Take that path after one second and
// leave the reopened window to the original controls. A Visit waiting
// for another console has no pending local panel.
static constexpr int retryTicks = 30; // The battle menu updates every other frame.
static int pendingTicks = -1;
static bool nativeWindow;

bool BattlePlanStalled(void* ui) {
    return pendingTicks >= 0 && IsAnyPartyMemberCommandPending_ov000_0217fb98(ui)
        && ++pendingTicks == retryTicks;
}

extern "C" void ResetBattleOffer() {
    nativeWindow = pendingTicks == retryTicks;
    pendingTicks = -1;
    offer.ui = nullptr;
    vote = -1;
}

static Byte* scene() {
    if (nativeWindow) return nullptr;
    auto* s = BattleCommandScene();
    if (!s) return nullptr;
    auto* ui = s + 0x3760;
    if (!func_ov000_0217fd60(ui, -1)) return nullptr;
    return ui[0x1d68] < 8 && ui[0x1d60 + ui[0x1d68]] == 1 ? s : nullptr;
}

// A replacement or reorder can leave the number of targets unchanged.
static bool sameTargets() {
    for (int i = 0; i < offer.enemies; ++i) {
        const Enemy& enemy = offer.targets[i];
        if (enemy.id != word(offer.ui, 0x1d3c + 4 * i) ||
            enemy.group != word(offer.ui, 0x1d1c + 4 * i)) return false;
        auto* actor = GetEnemyByIndex_0200fea4(GameState::GetInstance(), enemy.id);
        auto* data = actor ? pointer(actor, 0x144) : nullptr;
        if (!data || enemy.monster != half(data, 8)) return false;
    }
    return true;
}

// The party window can accept a key on the very tick that builds the first offer.
extern "C" bool battle_choosing() { return scene() != nullptr; }

extern "C" Offer* battle_prompt() {
    if (!offer.ui) return nullptr;
    Byte* s = scene();
    return s && s + 0x3760 == offer.ui && sameTargets() ? &offer : nullptr;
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
    if (offer.ui == menu && offer.panels == panels && offer.enemies == enemies && sameTargets()) return;
    vote = -1;
    offer.ui = (Byte*)menu;
    ++offer.generation;
    offer.panels = panels;
    offer.enemies = enemies;
    offer.count = 0;
    CopyPartyCommandMenuOrder_ov000_02174da4((int)menu, offer.order);
    auto* state = GameState::GetInstance();
    // German nouns in the actor and monster records still contain adjective tags.
    for (int i = 0; i < enemies; ++i) {
        Enemy& enemy = offer.targets[i];
        enemy.id = word(offer.ui, 0x1d3c + i * 4);
        enemy.group = word(offer.ui, 0x1d1c + i * 4);
        auto* actor = GetEnemyByIndex_0200fea4(state, enemy.id);
        auto* data = actor ? pointer(actor, 0x144) : nullptr;
        if (!data) {
            ResetBattleOffer();
            return;
        }
        enemy.monster = half(data, 8);
        // Same camera and head position as DrawEnemyTargetCursors. The
        // small bob and spacing between party arrows are presentation.
        int head[] = {word(actor, 0x44), word(actor, 0x48) + _ZNK8Object3D9GetHeightEv(actor), word(actor, 0x4c)};
        func_0202ec84(nullptr, head, &enemy.x, &enemy.y);
        ExpandInflectionTags_020e4864((char*)actor + 0x14c, enemy.name, 1, 0, 0, 0);
    }
    int seen = 0, charged = 0;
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
        attack.range = PanelAttackRange(panel);
        attack.window = PanelAttackAuto(attack.range, enemies, menu) ? 100 : 14;
        attack.range |= 0x10;
        targets(attack, panel, nullptr);
        add(2, 0, 3).window = 100;
        PanelAbilityMask(panel, s + 0xe98);
        for (int kind = 0; kind < 2; ++kind) {
            int count = half(panel, kind ? 0x84 : 0x82);
            if (count > (kind ? 147 : 66)) {
                ResetBattleOffer();
                return;
            }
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
            // The gear records live inside the member record. Held items
            // reference the common item table, including duplicate copies.
            if ((item[8] & 15) <= 7) row.cost = 1 + ((int)item - (int)data - 0x194) / 0x20;
            auto* action = FindPanelActionData_ov000_02170cf8(panel, half(item, 0x16));
            half(panel, 0x26) = 0;
            row.window = 14;
            row.range = 0x12;
            targets(row, panel, action);
            // Items restricted to the local party auto-target in a solo party.
            if (row.window == 19 && *((Byte*)GetParty_02010828(state) + 0xf7c) == 1) {
                row.window = 100;
                row.mask = 0;
                row.disabled = 0;
            }
        }
        Row& coup = add(5, 0, data_ov000_02183658[word(data, 0x950)]);
        if (!(pointer((Byte*)actor, 0x138)[0x3b] & 8)) coup.disabled = 5;
        else ++charged;
        half(panel, 0x26) = coup.id;
        targets(coup, panel, FindPanelActionData_ov000_02170cf8(panel, coup.id));
    }
    if (charged != 4) return;
    Half options[5] = {};
    int count = BattleCoOpOptions(word(offer.ui, 0x20), options);
    if (!count) return;
    auto* live = FindPartyMemberPanel_ov000_02161318(menu, offer.ui[0x70]);
    alignas(4) Byte panel[0x448];
    memcpy(panel, live, sizeof(panel));
    // The final option keeps the four individual moves.
    for (int i = 0; i <= count; ++i) {
        Row& row = offer.rows[offer.count++];
        row = {};
        row.command = 6;
        row.index = i;
        row.id = options[i];
        row.window = 100;
        if (!row.id) continue;
        targets(row, panel, FindPanelActionData_ov000_02170cf8(panel, row.id));
        if (row.window != 14) row.mask = 0;
    }
}

static void choose(const Row& row, int target) {
    Byte* p = FindPartyMemberPanel_ov000_02161318(offer.ui, row.member);
    auto* data = func_02053c6c(GameState::GetInstance()->GetPartyMemberByIndex(row.member));
    // Only the submitted spell or ability is remembered across rounds, not choices backed out of locally.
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

// Hand the selected branch to the same party window as a button press.
// The original drives its submenus until it offers a new party window.
extern "C" bool battle_open(unsigned generation, int command) {
    if (!battle_prompt() || generation != offer.generation || (command != 1 && command != 2)) return false;
    for (int i = 0; i < 4; ++i) {
        if (offer.order[i] != command) continue;
        ChoosePartyCommand(offer.ui, offer.panels, offer.enemies, i);
        offer.ui = nullptr;
        return true;
    }
    return false;
}

// All checks precede Fight, including the last member's target. The next
// ordinary game tick performs AI, wireless exchange, flee rolls and playback.
extern "C" bool battle_submit(unsigned generation, int flee, int a, int b, int c, int d, int joint) {
    if (!battle_prompt() || generation != offer.generation) return false;
    int root = -1;
    for (int i = 0; i < 4; ++i) if (offer.order[i] == (flee ? 3 : 0)) root = i;
    if (root < 0) return false;
    int picks[] = {a, b, c, d};
    if (!flee) {
        int needed = 0;
        for (int i = 0; i < offer.count; ++i) {
            if (offer.rows[i].command != 6) needed |= 1 << offer.rows[i].member;
        }
        for (int i = 0; i < 4; ++i) {
            if (picks[i] < 0) continue;
            int index = picks[i] >> 8, target = picks[i] & 255;
            if (index >= offer.count) return false;
            const Row& r = offer.rows[index];
            if (r.disabled || r.command == 6 || (joint >= 0 && r.command != 5) || r.member != i) return false;
            if (r.mask ? (target >= 8 || !(r.mask & (1 << target))) : target != 255) return false;
            needed &= ~(1 << i);
        }
        if (needed) return false;
        if (joint >= 0) {
            if ((joint >> 8) >= offer.count) return false;
            const Row& row = offer.rows[joint >> 8];
            int target = joint & 255;
            if (row.disabled || row.command != 6 || (row.mask ? target >= offer.enemies : target != 255)) return false;
        }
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
        FinishPartyCommands(offer.ui);
        pendingTicks = 0;
    }
    votingMenu = offer.ui;
    vote = flee ? -1 : joint;
    offer.ui = nullptr;
    return true;
}
