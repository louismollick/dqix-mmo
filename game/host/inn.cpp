#include "host.h"
#include "GameState/GameState.h"

extern "C" {
    bool party_ready(int);
    void* GetQuestManager_02094d6c();
    unsigned char GetQuestIdByNumber_020965ac(void*, unsigned char);
    unsigned char* func_0205ec34();
    int IsQuestUnlocked_0206e2dc(void*, int);
    void UnlockQuest_0206e2a0(void*, int);
    void SetFlag_0206df6c(void*, unsigned char*, int, int);
    unsigned short* GetZone3D_02012fe4();
    int IsQuestersRestZone_020981e4(int, int);
    void BuildGuestRecord(void*);
    void ReceiveGuestRecord_ov003_02171fe8(void*, int, void*, unsigned, unsigned);
    void func_ov003_0216fb6c(char*);
    int func_02098630(void*, void*, int, int);
    void AddCanvassedGuestCount_020a03f8(void*, unsigned);
}

// The ROM maps quest numbers to internal IDs. Only grant the download
// bit, leaving the original scripts to decide when each quest is offered.
void UnlockExtras()
{
    auto* quests = GetQuestManager_02094d6c();
    auto* flags = func_0205ec34();
    for (int number = 121; number <= 184; ++number) {
        int id = GetQuestIdByNumber_020965ac(quests, number);
        if (id >= 0xcc || IsQuestUnlocked_0206e2dc(flags, id)) continue;
        UnlockQuest_0206e2a0(flags, id);
        SetFlag_0206df6c(flags, flags + 0x8c, 0x797, 1);
    }

    // Mirror ov023_021f5ad8. Never re-arm events for returning guests.
    auto* inn = (unsigned char*)GetZone3D_02012fe4() + 0x840;
    auto& present = *(unsigned*)(inn + 0x1b48);
    unsigned arrivals = ((1u << 24) - 2) & ~present; // suite guests 1..23
    if (arrivals) {
        present |= arrivals;
        *(unsigned*)(inn + 0x1b4c) |= arrivals;
        inn[0x1b61] = 1;
    }
}

extern "C" char* inn_book()
{
    if (gHost.overlays[0] != 3 || !party_ready(0)) return nullptr;
    auto* zone = GetZone3D_02012fe4();
    auto* book = (char*)zone + 0x840;
    return IsQuestersRestZone_020981e4((int)book, *zone) ? book : nullptr;
}

// Scratch on a disposable game only. A 224-byte outgoing card becomes
// a 232-byte guest after the receiver normalizes the map and profile.
alignas(4) static unsigned char tag[0x73c];

extern "C" unsigned char* inn_card(bool outgoing)
{
    auto* card = tag + 0x1c0;
    if (!outgoing) return card;
    BuildGuestRecord(tag);
    // A card can persist in someone else's download. Use ResetGuestRecord's
    // defaults for birth date, age and home region even if the UI hides them.
    auto* profile = (unsigned*)(card + 0x14);
    profile[0] = (profile[0] & 0x6fe00000u) | 2000 | (1 << 12) | (1 << 16);
    profile[1] = (profile[1] & 0xfff80000u) | 511 | (300 << 9);
    // The editor can leave a previous, longer greeting after the terminator.
    auto* greeting = card + 0x1c;
    int length = 0;
    while (length < 57 && greeting[length]) ++length;
    __builtin_memset(greeting + length, 0, 116 - length);
    return card;
}

extern "C" bool inn_receive()
{
    auto* book = inn_book();
    if (!book) return false;
    // The slot chooser checks the low two bits, but the count is
    // rebuilt from guest numbers. Neither can be trusted on its own.
    unsigned occupied = 0;
    for (int i = 0; i < 30; ++i) {
        unsigned entry = *(unsigned*)(book + i * 0xe8 + 0x10);
        if (bool(entry & 3) != bool(entry >> 2)) return false;
        if (entry) ++occupied;
    }
    if (occupied >= 30 || occupied != *(unsigned*)(book + 0x1b38)) return false;
    ReceiveGuestRecord_ov003_02171fe8(tag, 0, tag + 0x1c0, 0xe0, 0);
    if (tag[0x718] != 1) return false;
    // Keep the normal batch insertion order and defer expansion until entry.
    func_ov003_0216fb6c(book);
    int added = func_02098630(book, tag + 0x460, 1, 0);
    func_ov003_0216fb6c(book);
    return added == 1;
}

extern "C" void inn_credit()
{
    AddCanvassedGuestCount_020a03f8((char*)GameState::GetInstance() + 0x7540, 1);
}
