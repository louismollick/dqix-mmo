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
    int IsQueueEmpty_02046b08(void*);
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

// This spike assigns each console the matching Hero slot. A companion
// occupying it or another task running on the field blocks the invitation.
extern "C" bool party_ready(int joining)
{
    auto* state = GameState::GetInstance();
    auto* resources = GetGameResources();
    return resources && state->GetProtagonist() && !state->GetPartyMemberByIndex(joining)
        && IsQueueEmpty_02046b08(resources->unknown_ptr_array_36fc[0]);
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
