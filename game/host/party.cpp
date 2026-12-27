#include "host.h"
#include "GameState/BattleRecordSnapshot.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "NitroSDK/Timing.h"

extern "C" {
    // Pavo and the Wings close their menu, then the server returns the
    // guest from its own snapshot. Keep the request across a restart.
    bool gLeaveVisit;

    unsigned char* func_0202ae18();
    void* func_0202ae24();
    void ResetLocalWireless_0202aec0(void*);
    void ResetLocalWirelessPacketQueue_0205e22c(void*);
    void SetLocalWirelessPlayerJoined_0202c1e8(void*, int);
    void func_0202c04c(void*);
    void* GetWirelessLockTable_020e2ff8();
    void func_020e3004(void*);
    void* GetJoinLock_020e3580();
    void func_020e358c(void*);
    void ClearJoinRecord_ov017_02195748(void*);
    void ResetPlayerJoinTask_ov017_021af59c(void*);
    void PrependToQueue_020469f8(void*, void*);
    void RebuildFieldPartyOrder_ov017_02191108(void*, int, int, int, int);
    void RebuildPartyOrders_ov017_02191234(void*);
    unsigned char IsControllable_02039820(void*);
    int IsQueueEmpty_02046b08(void*);
    unsigned char* func_02053c6c(GameObject*);
    unsigned char* func_0205ec34();
    unsigned char* GetQuestManager_02094d6c();
    int AddElapsedPlayTime_020ac4f8(int);
    int RemoveItemFromBagsOrHeldItems_02086d88(void*, int);
    void SetLocalWirelessPlayerName_0202c360(void*, void*);
}

struct Link {
    unsigned short slot, unused[4], mask;
    int pad, state;
};
extern Link gLocalWirelessLink_021015a0;

extern "C" unsigned char* party_record() { return func_0202ae18() + 0x7c0; }

void ExchangePartyRecords(unsigned char* wireless)
{
    int mask = host_party(wireless + 0xbc0);
    gLocalWirelessLink_021015a0.mask = mask;
    for (int i = 0; i < 4; i++) ((int*)(wireless + 0xfc4))[i] = (mask >> i) & 1;
    *(int*)(wireless + 0xfc0) = 0;
}

// A transition or uncommitted interaction must finish before changing seats.
extern "C" bool party_field_ready()
{
    if (gHost.overlays[2] != 17) return false;
    auto* state = GameState::GetInstance();
    auto* resources = GetGameResources();
    auto* leader = state->GetUnknownGameObject();
    if (!resources || !resources->unknown_ptr_array_3afc[13] || !state->GetProtagonist()) return false;
    auto* queue = resources->unknown_ptr_array_36fc[0];
    if (!queue || !IsQueueEmpty_02046b08(queue) || !leader || !IsControllable_02039820(leader)) return false;
    return true;
}

// Existing players need the matching Hero slot free. The incoming guest
// passes zero because StartPlayerJoin benches their companions first.
extern "C" bool party_ready(int joining)
{
    if (!party_field_ready()) return false;
    auto* state = GameState::GetInstance();
    if (!joining) return !*(int*)func_0202ae18();
    return !state->GetPartyMemberByIndex(joining);
}

void RememberHomeSuite();

// Skip discovery and the inn. All consoles start the same accepted join
// with their own role. Overlay 17 still exchanges Heroes and world state.
extern "C" unsigned char* party_join(int slot, int mask, int joining)
{
    auto* resources = GetGameResources();
    auto* state = GameState::GetInstance();
    auto* wireless = func_0202ae18();
    auto& link = gLocalWirelessLink_021015a0;
    link.slot = slot;
    link.mask = mask;
    link.state = 5;
    if (!*(int*)wireless) {
        ResetLocalWireless_0202aec0(wireless);
        *(int*)wireless = slot ? 6 : 5;
        ResetLocalWirelessPacketQueue_0205e22c(func_0202ae24());
        func_020e3004(GetWirelessLockTable_020e2ff8());
        func_020e358c(GetJoinLock_020e3580());
        ClearJoinRecord_ov017_02195748(resources);
        SetLocalWirelessPlayerName_0202c360(wireless, state->GetProtagonist()->baseStats_);
        resources->flags_00 &= ~2;
        if (slot) {
            RememberHomeSuite();
            state->altTimestamp_ = GetCurrentTimestamp();
            resources->flags_00 |= 0x40; // hold position updates until the Hero moves slots
        } else {
            RebuildFieldPartyOrder_ov017_02191108(resources, 1, 1, 1, 1);
            RebuildPartyOrders_ov017_02191234(resources);
        }
    }
    for (int i = 1; i < 4; i++) {
        if (!(mask & (1 << i))) continue;
        wireless[0x1038 + i] = wireless[0x1048 + i] = i;
        SetLocalWirelessPlayerJoined_0202c1e8(wireless, i);
    }
    // Existing guests check the host record before the field updates again.
    if (!slot) *(unsigned short*)(party_record() + 4) = mask;
    func_0202c04c(wireless);
    auto* task = (unsigned char*)resources->unknown_ptr_array_3afc[13];
    ResetPlayerJoinTask_ov017_021af59c(task);
    task[9] = slot == joining ? 2 : slot ? 1 : 0;
    task[0xc] = joining;
    task[0xd] = 1;
    if (slot == joining) __builtin_memcpy(task + 0xe, wireless + 0x1014, 12);
    PrependToQueue_020469f8(resources->unknown_ptr_array_36fc[0], task);
    return task + 0xe;
}

// Keep only personal progress across the return to a suspended world.
// These are value fields from InitPartyMemberData and WriteSaveData. Leave
// bag pointers, object indexes, story flags and the save chip at home.
struct GuestProgress {
    unsigned char stats[0x94], vocations[0x5b], itemsAndSkills[0x112], bonusesAndLevels[0x106];
    unsigned char equipped[11][0x16], battleParams[0x160], namesAndParams[0x2e0];
    unsigned char items[0x1c8], equipment[0xbd0], sort[8], gold[8], medalsHandedIn[4];
    unsigned char obtained[148];
    unsigned char monsters[0x4d0], victoriesAndQuests[4], grottos[4], species[4];
    unsigned char completedQuests[0x1a], completionDates[0x330], alchemy[0x3b4], pals[0x2c4];
    unsigned char accolades[0x3c], personalCounts[4];
    unsigned char itemUses[4], actions[0x10], steals[3], stolen[3], escapes[3], escaped[3];
    unsigned char battles[3], wipes[3], killsAndMetalXp[8], recordFlags[0x1c];
    unsigned char recentActions[0x14], recentRevocationsAndDefeats[4], recentKills[3], recentMetalXp[3];
    unsigned char times[8], recentTimes[8];
};
static GuestProgress progress;
static bool hasProgress;

template<unsigned int N>
static void copyField(bool returning, unsigned char (&field)[N], unsigned char* live)
{
    if (returning) __builtin_memcpy(live, field, N);
    else __builtin_memcpy(field, live, N);
}

// RecordObtainedItem_0207cc18 sets one flag per discovery. Only count
// additions to the home collection, including temporary items.
static void transferCollection(bool returning, GuestProgress& progress, BattleRecords_02061c04* records)
{
    constexpr int base = 0xc76, wardrobe = 944, items = 232;
    auto* flags = func_0205ec34() + 0x8c + base / 8;
    if (!returning) {
        __builtin_memcpy(progress.obtained, flags, sizeof(progress.obtained));
        progress.obtained[0] &= 0x80; // first flag is 0xc77
        progress.obtained[sizeof(progress.obtained) - 1] &= 0x7f; // last is 0x110e
        return;
    }
    for (int n = 1; n <= wardrobe + items; n++) {
        int bit = base % 8 + n;
        unsigned char mask = 1 << (bit % 8);
        if (!(progress.obtained[bit / 8] & mask) || (flags[bit / 8] & mask)) continue;
        flags[bit / 8] |= mask;
        if (n <= wardrobe) records->wardrobeCount_16_2_++;
        else records->itemListCount_15_1_++;
    }
}

static void transferProgress(bool returning, GuestProgress& progress)
{
    auto* state = GameState::GetInstance();
    auto* hero = func_02053c6c(state->GetProtagonist());
    auto* party = (unsigned char*)GetParty_02010828(state);
    copyField(returning, progress.stats, hero);
    copyField(returning, progress.vocations, hero + 0x138);
    // SetEquipment_0208358c keeps each slot's first two pointers bound
    // to this Hero's parameter and name buffers. Transfer only their values.
    for (int i = 0; i < 11; i++)
        copyField(returning, progress.equipped[i], hero + 0x194 + i * 0x20 + 8);
    copyField(returning, progress.battleParams, hero + 0x2f4);
    copyField(returning, progress.itemsAndSkills, hero + 0x454);
    copyField(returning, progress.namesAndParams, hero + 0x570);
    copyField(returning, progress.bonusesAndLevels, hero + 0x850);
    copyField(returning, progress.items, party + 0xc);
    copyField(returning, progress.equipment, party + 0x1d4);
    copyField(returning, progress.sort, party + 0x1d4 + 0xc28);
    copyField(returning, progress.gold, party + 0xf68);
    copyField(returning, progress.medalsHandedIn, party + 0xf74);

    // The guest's own battle results include a second set of counters at
    // +0x68. Some share words with unrelated records.
    auto* records = (unsigned char*)state + 0x7540; // GetBattleRecords_020ac4c0
    auto packed = [&](unsigned char (&field)[4], unsigned offset, unsigned mask) {
        unsigned word;
        __builtin_memcpy(&word, records + offset, 4);
        if (returning) {
            unsigned saved;
            __builtin_memcpy(&saved, field, 4);
            word = (word & ~mask) | saved;
            __builtin_memcpy(records + offset, &word, 4);
        } else {
            word &= mask;
            __builtin_memcpy(field, &word, 4);
        }
    };
    copyField(returning, progress.monsters, (unsigned char*)state + 0x75f0);
    // First completions belong to this Hero. Active quests and their story
    // flags stay home, as in the original partial restore after wireless play.
    auto* quests = GetQuestManager_02094d6c();
    copyField(returning, progress.completedQuests, quests + 0x84);
    copyField(returning, progress.completionDates, quests + 0x178);
    copyField(returning, progress.victoriesAndQuests, records + 8);
    copyField(returning, progress.alchemy, (unsigned char*)state + 0x7ac0);
    copyField(returning, progress.pals, (unsigned char*)state + 0x71fc);
    packed(progress.grottos, 0xc, 0x0fffffff); // highest regular and legacy levels, clears
    copyField(returning, progress.accolades, (unsigned char*)state + 0x7504);
    packed(progress.personalCounts, 0x10, 0xff8001ff); // accolades and recipes, excluding canvassing
    packed(progress.species, 0x14, 0x1ff);
    transferCollection(returning, progress, (BattleRecords_02061c04*)records);
    packed(progress.itemUses, 0x18, 0xfe00);
    // Coups, enrages, wireless successes, record views, defeats, kills,
    // co-op coups, gestures and revocations. Steals through wipes use 24 bits.
    copyField(returning, progress.actions, records + 0x1c);
    copyField(returning, progress.steals, records + 0x2c);
    copyField(returning, progress.stolen, records + 0x30);
    copyField(returning, progress.escapes, records + 0x34);
    copyField(returning, progress.escaped, records + 0x38);
    copyField(returning, progress.battles, records + 0x3c);
    copyField(returning, progress.wipes, records + 0x40);
    copyField(returning, progress.killsAndMetalXp, records + 0x44);
    copyField(returning, progress.recordFlags, records + 0x4c);
    copyField(returning, progress.recentActions, records + 0x70);
    packed(progress.recentRevocationsAndDefeats, 0x84, 0x3ffffff);
    copyField(returning, progress.recentKills, records + 0x88);
    copyField(returning, progress.recentMetalXp, records + 0x8c);
    copyField(returning, progress.times, records);
    copyField(returning, progress.recentTimes, records + 0x68);
    if (returning) RemoveItemFromBagsOrHeldItems_02086d88(party, 0x5612); // Watcher's Wings
}

extern "C" GuestProgress* party_progress(bool leaving)
{
    if (!hasProgress) return nullptr;
    if (leaving) {
        // Settle both clocks only at departure, even when the last safe
        // snapshot predates an offline conversation.
        AddElapsedPlayTime_020ac4f8(1);
        auto* records = (unsigned char*)GameState::GetInstance() + 0x7540;
        copyField(false, progress.times, records);
        copyField(false, progress.recentTimes, records + 0x68);
    }
    return &progress;
}

// A disconnected guest can leave a conversation without answering it.
// Only discard the dialogue when every personal field still matches the
// last complete snapshot that would go home with this guest.
extern "C" bool party_progress_current()
{
    if (!hasProgress || gHost.overlays[2] != 17 || *(int*)func_0202ae18() != 6
        || !GameState::GetInstance()->GetProtagonist()) return false;
    GuestProgress current;
    transferProgress(false, current);
    for (unsigned i = 0; i < sizeof(current); i++) {
        if (((unsigned char*)&current)[i] != ((unsigned char*)&progress)[i]) return false;
    }
    return true;
}

extern "C" int party_progress_size() { return sizeof(progress); }
extern "C" void party_return()
{
    transferProgress(true, progress);
    // Restoring home also rewinds its clock. The totals already include time before joining.
    GameState::GetInstance()->mainTimestamp_ = GetCurrentTimestamp();
    __builtin_memset(&progress, 0, sizeof(progress));
}

// The server can return a guest home as soon as the field is controllable.
// Capture the finished frame before yielding, including its battle rewards.
void CaptureGuestProgress()
{
    if (*(int*)func_0202ae18() == 6 && GameState::GetInstance()->protagonistObjectIndex_ > 0
        && IsQueueEmpty_02046b08(GetGameResources()->unknown_ptr_array_36fc[0])) {
        transferProgress(false, progress);
        hasProgress = true;
    }
}

// On DS these ran in the scanline callback that uploads textures.
extern "C" void func_0202b2f0(void*);
extern "C" void func_0205e57c(void*);
void UpdateParty()
{
    auto* wireless = func_0202ae18();
    if (*(int*)wireless == 5 || *(int*)wireless == 6) {
        func_0202b2f0(wireless);
        func_0205e57c(func_0202ae24());
    }
}

extern "C" int GetCurrentSubOverlay_020a1fa8();
extern "C" void* func_ov017_021b8468(void*);

void* PartyBattleScene(int subOverlay)
{
    if (gHost.overlays[2] != 17 || GetCurrentSubOverlay_020a1fa8() != subOverlay) return nullptr;
    auto* resources = GetGameResources();
    return resources && resources->unknown_ptr_3718 ? func_ov017_021b8468(resources->unknown_ptr_3718) : nullptr;
}

// Revival after a wipeout ends with a notice outside the battle scene.
// Only UpdateChurchBlessing's final message, never a service or save prompt.
bool PartyRevivalMessage()
{
    if (gHost.overlays[2] != 17 || *(int*)func_0202ae18() != 6) return false;
    auto* resources = GetGameResources();
    if (!resources) return false;
    auto** queue = (void**)resources->unknown_ptr_array_36fc[0];
    auto* task = (unsigned char*)resources->unknown_ptr_array_371c[4];
    if (!queue || !task || *queue != task || task[0x22] != 1) return false;
    auto* church = *(unsigned char**)(task + 0x1c);
    return church && church[0x587] == 2 && church[0x588] == 10 && church[0x580] == 2;
}
