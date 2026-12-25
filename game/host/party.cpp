#include "host.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"
#include "NitroSDK/Timing.h"

extern "C" {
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
    unsigned char items[0x1c8], equipment[0xbd0], sort[8], gold[8];
};
static GuestProgress progress;
static bool hasProgress;

template<unsigned int N>
static void copyField(bool returning, unsigned char (&field)[N], unsigned char* live)
{
    if (returning) __builtin_memcpy(live, field, N);
    else __builtin_memcpy(field, live, N);
}

static void transferProgress(bool returning)
{
    auto* state = GameState::GetInstance();
    auto* hero = func_02053c6c(state->GetProtagonist());
    auto* party = (unsigned char*)GetParty_02010828(state);
    copyField(returning, progress.stats, hero);
    copyField(returning, progress.vocations, hero + 0x138);
    copyField(returning, progress.itemsAndSkills, hero + 0x454);
    copyField(returning, progress.bonusesAndLevels, hero + 0x850);
    copyField(returning, progress.items, party + 0xc);
    copyField(returning, progress.equipment, party + 0x1d4);
    copyField(returning, progress.sort, party + 0x1d4 + 0xc28);
    copyField(returning, progress.gold, party + 0xf68);
    if (returning) RemoveItemFromBagsOrHeldItems_02086d88(party, 0x5612); // Watcher's Wings
}

extern "C" GuestProgress* party_progress() { return hasProgress ? &progress : nullptr; }
extern "C" int party_progress_size() { return sizeof(progress); }
extern "C" void party_return()
{
    transferProgress(true);
    __builtin_memset(&progress, 0, sizeof(progress));
}

// On DS these ran in the scanline callback that uploads textures.
extern "C" void func_0202b2f0(void*);
extern "C" void func_0205e57c(void*);
void UpdateParty()
{
    auto* wireless = func_0202ae18();
    if (*(int*)wireless == 5 || *(int*)wireless == 6) {
        // A disappearing guest keeps the last settled field state, never
        // a partial battle result, transaction, or join.
        if (*(int*)wireless == 6 && GameState::GetInstance()->protagonistObjectIndex_ > 0
            && IsQueueEmpty_02046b08(GetGameResources()->unknown_ptr_array_36fc[0])) {
            transferProgress(false);
            hasProgress = true;
        }
        func_0202b2f0(wireless);
        func_0205e57c(func_0202ae24());
    }
}

extern "C" int GetCurrentSubOverlay_020a1fa8();
extern "C" void* func_ov017_021b8468(void*);

void* PartyBattleScene()
{
    if (gHost.overlays[2] != 17 || GetCurrentSubOverlay_020a1fa8() != 3) return nullptr;
    auto* resources = GetGameResources();
    return resources && resources->unknown_ptr_3718 ? func_ov017_021b8468(resources->unknown_ptr_3718) : nullptr;
}
